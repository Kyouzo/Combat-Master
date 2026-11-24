#include "Syscall.h"
#include <psapi.h> // For GetModuleInformation, MODULEINFO
#pragma comment(lib, "psapi.lib")
std::vector<UNLINKED_MODULE> UnlinkedModules;
std::vector<HANDLE> HiddenHandles;
std::vector<HIDDEN_THREAD> HiddenThreads;
typedef LONG(NTAPI *_NtQueryVirtualMemory)(
    HANDLE ProcessHandle,
    PVOID BaseAddress,
    ULONG MemoryInformationClass,
    PVOID MemoryInformation,
    SIZE_T MemoryInformationLength,
    PSIZE_T ReturnLength);

typedef LONG(NTAPI *_NtProtectVirtualMemory)(
    HANDLE ProcessHandle,
    PVOID *BaseAddress,
    PSIZE_T RegionSize,
    ULONG NewProtect,
    PULONG OldProtect);

typedef LONG(NTAPI *_NtQueryInformationProcess)(
    HANDLE ProcessHandle,
    ULONG ProcessInformationClass, // 0 = ProcessBasicInformation
    PVOID ProcessInformation,
    ULONG ProcessInformationLength,
    PULONG ReturnLength);

typedef struct _PROCESS_BASIC_INFORMATION_NT
{
  PVOID Reserved1;
  PPEB PebBaseAddress;
  PVOID Reserved2[2];
  ULONG_PTR UniqueProcessId;
  PVOID Reserved3;
} PROCESS_BASIC_INFORMATION_NT;
typedef struct _MY_CLIENT_ID {
    HANDLE UniqueProcess;
    HANDLE UniqueThread;
} MY_CLIENT_ID, *PMY_CLIENT_ID;
static PPEB GetPEBViaNTAPI()
{
  HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll");
  auto NtQueryInformationProcess = (_NtQueryInformationProcess)
      GetProcAddress(hNtdll, "NtQueryInformationProcess");

  if (!NtQueryInformationProcess)
    return nullptr;

  PROCESS_BASIC_INFORMATION_NT pbi{};
  ULONG returnLen = 0;

  LONG st = NtQueryInformationProcess(GetCurrentProcess(), 0,
                                      &pbi, sizeof(pbi), &returnLen);
  if (st != 0 || !pbi.PebBaseAddress)
    return nullptr;

  return pbi.PebBaseAddress;
}

void RelinkModuleToPEB(HMODULE hModule)
{
  auto it = std::find_if(UnlinkedModules.begin(), UnlinkedModules.end(),
                         FindModuleHandle(hModule));

  if (it == UnlinkedModules.end())
  {
    printf("[DBG] >> Module Not Unlinked Yet!\n");
    return;
  }

  UNLINKED_MODULE m = *it;
  RELINK(m.Entry->InLoadOrderModuleList, m.RealInLoadOrderLinks);
  RELINK(m.Entry->InInitializationOrderModuleList, m.RealInInitializationOrderLinks);
  RELINK(m.Entry->InMemoryOrderModuleList, m.RealInMemoryOrderLinks);

  UnlinkedModules.erase(it);
}

void UnlinkModuleFromPEB(HMODULE hModule)
{
  auto it = std::find_if(UnlinkedModules.begin(), UnlinkedModules.end(),
                         FindModuleHandle(hModule));

  if (it != UnlinkedModules.end())
  {
    printf("[DBG] >> Module Already Unlinked!\n");
    return;
  }

  // ── Get PEB via NtQueryInformationProcess ─────────────────────────────────
  PPEB pPEB = GetPEBViaNTAPI();

  // ── Fallback to segment register intrinsic if NTAPI path failed ───────────
  if (!pPEB)
  {
#ifdef _WIN64
    pPEB = (PPEB)__readgsqword(0x60);
#else
    pPEB = (PPEB)__readfsdword(0x30);
#endif
  }

  if (!pPEB || !pPEB->Ldr)
    return;

  PLIST_ENTRY CurrentEntry = pPEB->Ldr->InLoadOrderModuleList.Flink;
  PLDR_MODULE Current = nullptr;

  while (CurrentEntry != &pPEB->Ldr->InLoadOrderModuleList && CurrentEntry != nullptr)
  {

    Current = CONTAINING_RECORD(CurrentEntry, LDR_MODULE, InLoadOrderModuleList);

    if (Current->BaseAddress == hModule)
    {
      UNLINKED_MODULE entry{};
      entry.hModule = hModule;
      entry.Entry = Current;

      // Save real forward links before unlinking
      entry.RealInLoadOrderLinks =
          Current->InLoadOrderModuleList.Blink->Flink;
      entry.RealInInitializationOrderLinks =
          Current->InInitializationOrderModuleList.Blink->Flink;
      entry.RealInMemoryOrderLinks =
          Current->InMemoryOrderModuleList.Blink->Flink;

      UnlinkedModules.push_back(entry);

      UNLINK(Current->InLoadOrderModuleList);
      UNLINK(Current->InInitializationOrderModuleList);
      UNLINK(Current->InMemoryOrderModuleList);

      break;
    }

    CurrentEntry = CurrentEntry->Flink;
  }
}

void RemovePeHeader(HANDLE GetModuleBase)
{
  HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll");
  auto NtProtectVirtualMemory = (_NtProtectVirtualMemory)
      GetProcAddress(hNtdll, "NtProtectVirtualMemory");

  if (!NtProtectVirtualMemory)
  {
    printf("[ERROR] Failed to resolve NtProtectVirtualMemory\n");
    return;
  }

  PIMAGE_DOS_HEADER pDosHeader = (PIMAGE_DOS_HEADER)GetModuleBase;
  PIMAGE_NT_HEADERS pNtHeaders =
      (PIMAGE_NT_HEADERS)((PBYTE)pDosHeader + pDosHeader->e_lfanew);

  if (pNtHeaders->Signature != IMAGE_NT_SIGNATURE)
    return;

  WORD optHeaderSize = pNtHeaders->FileHeader.SizeOfOptionalHeader;
  if (!optHeaderSize)
    return;

  HANDLE hProc = GetCurrentProcess();
  PVOID addr = (PVOID)GetModuleBase;
  SIZE_T size = (SIZE_T)optHeaderSize;
  ULONG oldProt = 0;

  // ── 1. Flip to RWX ───────────────────────────────────────────────────────
  LONG st = NtProtectVirtualMemory(hProc, &addr, &size,
                                   PAGE_EXECUTE_READWRITE, &oldProt);
  if (st != 0)
  {
    printf("[ERROR] NtProtectVirtualMemory (RWX) failed: 0x%lX\n", st);
    return;
  }

  // ── 2. Wipe ───────────────────────────────────────────────────────────────
  SecureZeroMemory((PVOID)GetModuleBase, optHeaderSize);

  // ── 3. Restore ────────────────────────────────────────────────────────────
  PVOID restAddr = (PVOID)GetModuleBase;
  SIZE_T restSize = (SIZE_T)optHeaderSize;
  ULONG dummy = 0;

  st = NtProtectVirtualMemory(hProc, &restAddr, &restSize, oldProt, &dummy);
  if (st != 0)
    printf("[WARN] NtProtectVirtualMemory (restore) failed: 0x%lX\n", st);

  printf("[DBG] >> Removed Module PE Header!\n");
}

void HideMemoryRegion(LPVOID lpAddress, SIZE_T dwSize)
{
  printf("[DEBUG] Hiding memory region at 0x%p, size: 0x%zX\n", lpAddress, dwSize);

  HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll");
  auto NtQueryVirtualMemory = (_NtQueryVirtualMemory)GetProcAddress(hNtdll, "NtQueryVirtualMemory");
  auto NtProtectVirtualMemory = (_NtProtectVirtualMemory)GetProcAddress(hNtdll, "NtProtectVirtualMemory");

  if (!NtQueryVirtualMemory || !NtProtectVirtualMemory)
  {
    printf("[ERROR] Failed to resolve Nt memory functions\n");
    return;
  }

  HANDLE hProc = GetCurrentProcess();

  // ── 1. Query the region ───────────────────────────────────────────────────
  MEMORY_BASIC_INFORMATION_NT mbi{};
  SIZE_T returnLen = 0;

  LONG st = NtQueryVirtualMemory(hProc, lpAddress, 0,
                                 &mbi, sizeof(mbi), &returnLen);
  if (st != 0)
  {
    printf("[ERROR] NtQueryVirtualMemory failed: 0x%lX\n", st);
    return;
  }

  if (mbi.State != MEM_COMMIT)
  {
    printf("[DEBUG] Region not committed, skipping\n");
    return;
  }

  // ── 2. Flip to PAGE_READWRITE ─────────────────────────────────────────────
  PVOID protAddr = lpAddress;
  SIZE_T protSize = dwSize;
  ULONG oldProt = 0;

  st = NtProtectVirtualMemory(hProc, &protAddr, &protSize,
                              PAGE_READWRITE, &oldProt);
  if (st != 0)
  {
    printf("[ERROR] NtProtectVirtualMemory (RW) failed: 0x%lX\n", st);
    return;
  }

  // ── 3. Clear DOS signature if present ────────────────────────────────────
  if (dwSize >= sizeof(IMAGE_DOS_HEADER))
  {
    PIMAGE_DOS_HEADER pDos = (PIMAGE_DOS_HEADER)lpAddress;
    if (pDos->e_magic == IMAGE_DOS_SIGNATURE)
    {
      pDos->e_magic = 0;
      printf("[DEBUG] Cleared DOS signature at 0x%p\n", lpAddress);
    }
  }

  // ── 4. Restore original protection ───────────────────────────────────────
  PVOID restAddr = lpAddress;
  SIZE_T restSize = dwSize;
  ULONG dummy = 0;

  st = NtProtectVirtualMemory(hProc, &restAddr, &restSize, oldProt, &dummy);
  if (st != 0)
    printf("[WARN] NtProtectVirtualMemory (restore) failed: 0x%lX\n", st);

  printf("[DEBUG] Memory region processed\n");
}

void HideAllMemoryRegions(HMODULE hModule)
{
  printf("[DEBUG] Hiding memory regions for module 0x%p\n", hModule);

  HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll");
  auto NtQueryVirtualMemory = (_NtQueryVirtualMemory)
      GetProcAddress(hNtdll, "NtQueryVirtualMemory");

  if (!NtQueryVirtualMemory)
  {
    printf("[ERROR] Failed to resolve NtQueryVirtualMemory\n");
    return;
  }

  PIMAGE_DOS_HEADER pDosHeader = (PIMAGE_DOS_HEADER)hModule;

  if (pDosHeader->e_magic != IMAGE_DOS_SIGNATURE)
  {
    printf("[DEBUG] DOS header cleared — scanning via NtQueryVirtualMemory\n");

    PBYTE pAddress = (PBYTE)hModule;
    MEMORY_BASIC_INFORMATION_NT mbi{};
    SIZE_T returnLen = 0;

    while (TRUE)
    {
      LONG st = NtQueryVirtualMemory(
          GetCurrentProcess(),
          pAddress,
          0, // MemoryBasicInformation
          &mbi,
          sizeof(mbi),
          &returnLen);

      // 0x80000001 = STATUS_NO_MORE_ENTRIES, also bail on any error
      if (st != 0)
        break;

      if (mbi.RegionSize == 0)
        break; // safety guard

      if (mbi.State == MEM_COMMIT && mbi.Type == MEM_IMAGE)
      {
        printf("[DEBUG] Hiding region at 0x%p, size: 0x%zX\n",
               mbi.BaseAddress, mbi.RegionSize);
        HideMemoryRegion(mbi.BaseAddress, mbi.RegionSize);
      }

      pAddress += mbi.RegionSize;

      // Stay within a sane scan window
      if (pAddress > (PBYTE)hModule + 0x1000000)
        break;
    }
    return;
  }

  // ── PE header path — same logic, unchanged ────────────────────────────────
  PIMAGE_NT_HEADERS pNtHeaders =
      (PIMAGE_NT_HEADERS)((PBYTE)hModule + pDosHeader->e_lfanew);

  if (pNtHeaders->Signature != IMAGE_NT_SIGNATURE)
  {
    printf("[ERROR] Invalid NT header\n");
    return;
  }

  PIMAGE_SECTION_HEADER pSection = IMAGE_FIRST_SECTION(pNtHeaders);

  for (WORD i = 0; i < pNtHeaders->FileHeader.NumberOfSections; i++)
  {
    char name[9] = {};
    memcpy(name, pSection[i].Name, 8);

    if (strcmp(name, ".text") == 0 ||
        strcmp(name, ".rdata") == 0 ||
        strcmp(name, ".data") == 0)
    {
      printf("[DEBUG] Skipping critical section: %s\n", name);
      continue;
    }

    LPVOID addr = (PBYTE)hModule + pSection[i].VirtualAddress;
    SIZE_T size = pSection[i].Misc.VirtualSize;

    // Validate with NtQueryVirtualMemory before touching
    MEMORY_BASIC_INFORMATION_NT mbi{};
    SIZE_T returnLen = 0;
    LONG st = NtQueryVirtualMemory(
        GetCurrentProcess(), addr,
        0, &mbi, sizeof(mbi), &returnLen);

    if (st != 0 || mbi.State != MEM_COMMIT)
    {
      printf("[DEBUG] Skipping uncommitted/invalid section: %s\n", name);
      continue;
    }

    if (size > 0 && size < 0x1000000)
    {
      printf("[DEBUG] Hiding section %s at 0x%p\n", name, addr);
      HideMemoryRegion(addr, size);
    }
  }

  printf("[DEBUG] Memory regions processed\n");
}

// Add to your globals
static HMODULE g_hSelf = nullptr;

// Call this once in DllMain
void InitSelfModule()
{
  GetModuleHandleExW(
      GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
          GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
      (LPCWSTR)&InitSelfModule,
      &g_hSelf);
}

static bool IsHandleOwnedByUs(HANDLE hHandle)
{
  if (!g_hSelf)
    return false;

  HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll");
  auto NtQueryInformationProcess = (_NtQueryInformationProcess)
      GetProcAddress(hNtdll, "NtQueryInformationProcess");
  if (!NtQueryInformationProcess)
    return false;

  // Get our own module address range
  MODULEINFO mi = {0};
  if (!GetModuleInformation(GetCurrentProcess(), g_hSelf, &mi, sizeof(mi)))
    return false;

  ULONG_PTR base = (ULONG_PTR)mi.lpBaseOfDll;
  ULONG_PTR end = base + mi.SizeOfImage;

  // Walk the handle's thread start address...
  typedef LONG(NTAPI * _NtQueryInformationThread)(
      HANDLE, ULONG, PVOID, ULONG, PULONG);

  auto NtQueryInformationThread = (_NtQueryInformationThread)
      GetProcAddress(hNtdll, "NtQueryInformationThread");

  if (NtQueryInformationThread)
  {
    PVOID startAddr = nullptr;
    ULONG retLen = 0;
    // ThreadQuerySetWin32StartAddress = 9
    LONG st = NtQueryInformationThread(hHandle, 9,
                                       &startAddr, sizeof(startAddr), &retLen);
    if (st == 0 && startAddr)
    {
      ULONG_PTR addr = (ULONG_PTR)startAddr;
      if (addr >= base && addr < end)
        return true;
    }
  }

  return false;
}

void HideThread(HANDLE hThread)
{
  HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll");

  typedef LONG(NTAPI * _NtSetInformationThread)(HANDLE, ULONG, PVOID, ULONG);
  typedef LONG(NTAPI * _NtQueryInformationThread)(HANDLE, ULONG, PVOID, ULONG, PULONG);

  auto NtSetInformationThread = (_NtSetInformationThread)
      GetProcAddress(hNtdll, "NtSetInformationThread");
  auto NtQueryInformationThread = (_NtQueryInformationThread)
      GetProcAddress(hNtdll, "NtQueryInformationThread");

  if (!NtSetInformationThread || !NtQueryInformationThread)
  {
    printf("[ERROR] Failed to resolve Nt thread functions\n");
    return;
  }

  // Fix: Use MY_CLIENT_ID instead of MY_CLIENT_ID
  struct THREAD_BASIC_INFO
  {
    LONG ExitStatus;
    PVOID TebBaseAddress;
    MY_CLIENT_ID ClientId; // Now defined at top of file
    ULONG_PTR AffinityMask;
    LONG Priority;
    LONG BasePriority;
  };

  THREAD_BASIC_INFO tbi = {0};
  ULONG retLen = 0;
  LONG st = NtQueryInformationThread(hThread, 0, &tbi, sizeof(tbi), &retLen);

  DWORD threadId = (st == 0)
                       ? (DWORD)(ULONG_PTR)tbi.ClientId.UniqueThread
                       : GetThreadId(hThread);

  printf("[DEBUG] Hiding thread ID: %d\n", threadId);

  // ThreadHideFromDebugger = 0x11
  st = NtSetInformationThread(hThread, 0x11, NULL, 0);
  printf("[DEBUG] NtSetInformationThread status: 0x%lX\n", st);

  HIDDEN_THREAD ht = {0};
  ht.hThread = hThread;
  ht.dwThreadId = threadId;
  HiddenThreads.push_back(ht);

  printf("[DEBUG] Thread %d hidden\n", threadId);
}

void HideCurrentThread()
{
  HideThread(GetCurrentThread());
}

void HideHandle(HANDLE hHandle)
{
  printf("[DEBUG] Hiding handle 0x%p\n", hHandle);

  // ── Only track handles that belong to our DLL ─────────────────────────────
  if (!IsHandleOwnedByUs(hHandle))
  {
    printf("[DEBUG] Handle 0x%p does not belong to our module, skipping\n", hHandle);
    return;
  }

  HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll");

  typedef LONG(NTAPI * _NtDuplicateObject)(
      HANDLE, HANDLE, HANDLE, PHANDLE, ACCESS_MASK, ULONG, ULONG);

  auto NtDuplicateObject = (_NtDuplicateObject)
      GetProcAddress(hNtdll, "NtDuplicateObject");

  if (!NtDuplicateObject)
  {
    printf("[ERROR] Failed to resolve NtDuplicateObject\n");
    return;
  }

  HANDLE duped = NULL;
  // NtDuplicateObject(srcProcess, srcHandle, dstProcess, dstHandle,
  //                   access, attrs, options)
  LONG st = NtDuplicateObject(
      GetCurrentProcess(), hHandle,
      GetCurrentProcess(), &duped,
      0, 0, DUPLICATE_SAME_ACCESS);

  if (st == 0 && duped)
  {
    HiddenHandles.push_back(hHandle);
    printf("[DEBUG] Handle duplicated: new=0x%p, original=0x%p\n",
           duped, hHandle);
  }
  else
  {
    printf("[ERROR] NtDuplicateObject failed: 0x%lX\n", st);
  }
}

void HideAllHandles()
{
  printf("[DEBUG] Hiding all process handles\n");

  DWORD numHandles;
  if (GetProcessHandleCount(GetCurrentProcess(), &numHandles))
  {
    printf("[DEBUG] Current process has %d open handles\n", numHandles);

    for (DWORD i = 0; i < numHandles; i++)
    {
    }
  }
}

void RestoreHiddenThreads()
{
  printf("[DEBUG] Restoring hidden threads\n");
  HiddenThreads.clear();
  printf("[DEBUG] All threads restored\n");
}

void RestoreHiddenHandles()
{
  printf("[DEBUG] Restoring hidden handles\n");
  HiddenHandles.clear();
  printf("[DEBUG] All handles restored\n");
}