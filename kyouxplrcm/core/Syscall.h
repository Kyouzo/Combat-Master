
#pragma once

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#ifndef NTSTATUS
typedef LONG NTSTATUS;
#endif

#include "hidemodule.h"

typedef unsigned char byte;

typedef struct _PEB
{
    BYTE Reserved1[2];
    BYTE BeingDebugged;
    BYTE Reserved2[1];
    PVOID Reserved3[2];
    PPEB_LDR_DATA Ldr;
    PVOID ProcessParameters;
    PVOID Reserved4[3];
    PVOID AtlThunkSListPtr;
    PVOID Reserved5;
    ULONG Reserved6;
    PVOID Reserved7;
    ULONG Reserved8;
    ULONG AtlThunkSListPtr32;
    PVOID Reserved9[45];
    BYTE Reserved10[96];
    PVOID PostProcessInitRoutine;
    BYTE Reserved11[128];
    PVOID Reserved12[1];
    ULONG SessionId;
    ULONG NtGlobalFlag;
    PVOID ProcessHeap;
} PEB, *PPEB;

typedef struct _TEB
{
    PVOID Reserved1[12];
    PPEB ProcessEnvironmentBlock;
    PVOID Reserved2[399];
    BYTE Reserved3[1952];
    PVOID TlsSlots[64];
    BYTE Reserved4[8];
    PVOID Reserved5[26];
    PVOID ReservedForOle;
    PVOID Reserved6[4];
    PVOID TlsExpansionSlots;
} TEB, *PTEB;

typedef NTSTATUS(NTAPI *pNtAllocateVirtualMemory)(
    HANDLE ProcessHandle, PVOID *BaseAddress, ULONG_PTR ZeroBits,
    PSIZE_T RegionSize, ULONG AllocationType, ULONG Protect);

typedef NTSTATUS(NTAPI *pNtProtectVirtualMemory)(HANDLE ProcessHandle,
                                                 PVOID *BaseAddress,
                                                 PSIZE_T RegionSize,
                                                 ULONG NewProtect,
                                                 PULONG OldProtect);

typedef NTSTATUS(NTAPI *pNtQueryInformationProcess)(
    HANDLE ProcessHandle, DWORD ProcessInformationClass,
    PVOID ProcessInformation, ULONG ProcessInformationLength,
    PULONG ReturnLength);

typedef NTSTATUS(NTAPI *pNtReadVirtualMemory)(HANDLE ProcessHandle,
                                              PVOID BaseAddress, PVOID Buffer,
                                              SIZE_T NumberOfBytesToRead,
                                              PSIZE_T NumberOfBytesRead);

typedef NTSTATUS(NTAPI *pNtWriteVirtualMemory)(HANDLE ProcessHandle,
                                               PVOID BaseAddress, PVOID Buffer,
                                               SIZE_T NumberOfBytesToWrite,
                                               PSIZE_T NumberOfBytesWritten);

typedef NTSTATUS(NTAPI *pNtClose)(HANDLE Handle);

extern pNtAllocateVirtualMemory NtAllocateVirtualMemory_f;
extern pNtProtectVirtualMemory NtProtectVirtualMemory_f;
extern pNtQueryInformationProcess NtQueryInformationProcess_f;
extern pNtReadVirtualMemory NtReadVirtualMemory_f;
extern pNtWriteVirtualMemory NtWriteVirtualMemory_f;
extern pNtClose NtClose_f;
// Typedefs to add alongside your other NTAPI ones
typedef struct _MEMORY_BASIC_INFORMATION_NT
{
    PVOID BaseAddress;
    PVOID AllocationBase;
    ULONG AllocationProtect;
    SIZE_T RegionSize;
    ULONG State;
    ULONG Protect;
    ULONG Type;
} MEMORY_BASIC_INFORMATION_NT, *PMEMORY_BASIC_INFORMATION_NT;

typedef LONG(NTAPI *_NtQueryVirtualMemory)(
    HANDLE ProcessHandle,
    PVOID BaseAddress,
    ULONG MemoryInformationClass, // 0 = MemoryBasicInformation
    PVOID MemoryInformation,
    SIZE_T MemoryInformationLength,
    PSIZE_T ReturnLength);

typedef LONG(NTAPI *_NtFreeVirtualMemory)(
    HANDLE ProcessHandle,
    PVOID *BaseAddress,
    PSIZE_T RegionSize,
    ULONG FreeType);
class AntiDebug
{
public:
    static void ClearPEBFlags()
    {
        printf("[DEBUG] AntiDebug::ClearPEBFlags - Starting\n");

#ifdef _WIN64
        PPEB peb = (PPEB)__readgsqword(0x60);
        printf("[DEBUG] PEB address (x64): 0x%p\n", peb);
#else
        PPEB peb = (PPEB)__readfsdword(0x30);
        printf("[DEBUG] PEB address (x86): 0x%p\n", peb);
#endif
        if (peb)
        {
            printf("[DEBUG] BeingDebugged before: %d\n", peb->BeingDebugged);
            printf("[DEBUG] NtGlobalFlag before: 0x%X\n", peb->NtGlobalFlag);

            peb->BeingDebugged = FALSE;
            peb->NtGlobalFlag = 0;

            printf("[DEBUG] BeingDebugged after: %d\n", peb->BeingDebugged);
            printf("[DEBUG] NtGlobalFlag after: 0x%X\n", peb->NtGlobalFlag);
            printf("[DEBUG] AntiDebug::ClearPEBFlags - Completed successfully\n");
        }
        else
        {
            printf("[ERROR] AntiDebug::ClearPEBFlags - Failed to get PEB\n");
        }
    }

    static void CheckHardwareBreakpoints()
    {
        printf("[DEBUG] AntiDebug::CheckHardwareBreakpoints - Starting\n");

        CONTEXT ctx = {0};
        ctx.ContextFlags = CONTEXT_DEBUG_REGISTERS;

        if (GetThreadContext(GetCurrentThread(), &ctx))
        {
            printf("[DEBUG] Debug registers - DR0: 0x%p, DR1: 0x%p, DR2: 0x%p, DR3: "
                   "0x%p\n",
                   ctx.Dr0, ctx.Dr1, ctx.Dr2, ctx.Dr3);

            if (ctx.Dr0 || ctx.Dr1 || ctx.Dr2 || ctx.Dr3)
            {
                printf("[DEBUG] Hardware breakpoints detected! Clearing them...\n");
                ctx.Dr0 = ctx.Dr1 = ctx.Dr2 = ctx.Dr3 = 0;
                ctx.Dr6 = ctx.Dr7 = 0;
                SetThreadContext(GetCurrentThread(), &ctx);
                printf("[DEBUG] Hardware breakpoints cleared\n");
            }
            else
            {
                printf("[DEBUG] No hardware breakpoints detected\n");
            }
        }
        else
        {
            printf("[ERROR] AntiDebug::CheckHardwareBreakpoints - Failed to get "
                   "thread context (error: %d)\n",
                   GetLastError());
        }
    }
};

class NtdllFresh
{
private:
    static HMODULE hOriginalNtdll;
    static BYTE *pNtdllData;
    static DWORD ntdllSize;

public:
    static bool Load()
    {
        printf("[DEBUG] NtdllFresh::Load - Starting\n");

        CHAR systemPath[MAX_PATH];
        GetSystemDirectoryA(systemPath, MAX_PATH);
        strcat_s(systemPath, "\\ntdll.dll");
        printf("[DEBUG] Loading ntdll from: %s\n", systemPath);

        HANDLE hFile = CreateFileA(systemPath, GENERIC_READ, FILE_SHARE_READ, NULL,
                                   OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile == INVALID_HANDLE_VALUE)
        {
            printf(
                "[ERROR] NtdllFresh::Load - Failed to open ntdll.dll (error: %d)\n",
                GetLastError());
            return false;
        }
        printf("[DEBUG] Successfully opened ntdll.dll\n");

        ntdllSize = GetFileSize(hFile, NULL);
        printf("[DEBUG] ntdll.dll size: %d bytes\n", ntdllSize);

        pNtdllData =
            (BYTE *)VirtualAlloc(NULL, ntdllSize, MEM_COMMIT, PAGE_READWRITE);
        if (!pNtdllData)
        {
            printf(
                "[ERROR] NtdllFresh::Load - Failed to allocate memory (error: %d)\n",
                GetLastError());
            CloseHandle(hFile);
            return false;
        }

        DWORD bytesRead;
        ReadFile(hFile, pNtdllData, ntdllSize, &bytesRead, NULL);
        CloseHandle(hFile);
        printf("[DEBUG] Read %d bytes from ntdll.dll\n", bytesRead);

        hOriginalNtdll = GetModuleHandleA("ntdll.dll");
        printf("[DEBUG] Original ntdll.dll module handle: 0x%p\n", hOriginalNtdll);

        if (pNtdllData != NULL)
        {
            printf("[DEBUG] NtdllFresh::Load - Successfully loaded fresh ntdll\n");
        }
        return pNtdllData != NULL;
    }

    static FARPROC GetProcAddress(const char *funcName)
    {
        if (!pNtdllData || !hOriginalNtdll)
        {
            printf("[ERROR] NtdllFresh::GetProcAddress - Invalid state (pNtdllData: "
                   "0x%p, hOriginalNtdll: 0x%p)\n",
                   pNtdllData, hOriginalNtdll);
            return NULL;
        }

        FARPROC originalAddr = ::GetProcAddress(hOriginalNtdll, funcName);
        if (!originalAddr)
        {
            printf(
                "[ERROR] NtdllFresh::GetProcAddress - Failed to get address for %s\n",
                funcName);
            return NULL;
        }

        DWORD offset = (DWORD)((PBYTE)originalAddr - (PBYTE)hOriginalNtdll);
        FARPROC freshAddr = (FARPROC)(pNtdllData + offset);

        printf("[DEBUG] NtdllFresh::GetProcAddress - %s: original=0x%p, "
               "offset=0x%X, fresh=0x%p\n",
               funcName, originalAddr, offset, freshAddr);

        return freshAddr;
    }

    static void Cleanup()
    {
        printf("[DEBUG] NtdllFresh::Cleanup - Starting\n");
        if (pNtdllData)
        {
            VirtualFree(pNtdllData, 0, MEM_RELEASE);
            pNtdllData = NULL;
            printf("[DEBUG] NtdllFresh::Cleanup - Freed fresh ntdll memory\n");
        }
    }
};

class SyscallBypass
{
public:
    static void Initialize()
    {
        printf("[DEBUG] SyscallBypass::Initialize - Starting\n");

        if (NtdllFresh::Load())
        {
            printf("[DEBUG] Successfully loaded fresh ntdll, getting function "
                   "addresses...\n");

            NtAllocateVirtualMemory_f =
                (pNtAllocateVirtualMemory)NtdllFresh::GetProcAddress(
                    "NtAllocateVirtualMemory");
            NtProtectVirtualMemory_f =
                (pNtProtectVirtualMemory)NtdllFresh::GetProcAddress(
                    "NtProtectVirtualMemory");
            NtQueryInformationProcess_f =
                (pNtQueryInformationProcess)NtdllFresh::GetProcAddress(
                    "NtQueryInformationProcess");
            NtReadVirtualMemory_f = (pNtReadVirtualMemory)NtdllFresh::GetProcAddress(
                "NtReadVirtualMemory");
            NtWriteVirtualMemory_f =
                (pNtWriteVirtualMemory)NtdllFresh::GetProcAddress(
                    "NtWriteVirtualMemory");
            NtClose_f = (pNtClose)NtdllFresh::GetProcAddress("NtClose");

            printf("[DEBUG] Syscall function pointers:\n");
            printf("  NtAllocateVirtualMemory_f: 0x%p\n", NtAllocateVirtualMemory_f);
            printf("  NtProtectVirtualMemory_f:  0x%p\n", NtProtectVirtualMemory_f);
            printf("  NtQueryInformationProcess_f: 0x%p\n",
                   NtQueryInformationProcess_f);
            printf("  NtReadVirtualMemory_f:     0x%p\n", NtReadVirtualMemory_f);
            printf("  NtWriteVirtualMemory_f:    0x%p\n", NtWriteVirtualMemory_f);
            printf("  NtClose_f:                 0x%p\n", NtClose_f);
        }
        else
        {
            printf(
                "[ERROR] SyscallBypass::Initialize - Failed to load fresh ntdll\n");
        }

        printf("[DEBUG] Clearing anti-debug flags...\n");
        AntiDebug::ClearPEBFlags();
        AntiDebug::CheckHardwareBreakpoints();

        printf("[DEBUG] SyscallBypass::Initialize - Completed\n");
    }

    static void Cleanup()
    {
        printf("[DEBUG] SyscallBypass::Cleanup - Starting\n");
        NtdllFresh::Cleanup();
        printf("[DEBUG] SyscallBypass::Cleanup - Completed\n");
    }

    static bool ProtectMemory(PVOID address, SIZE_T size, DWORD protect,
                              DWORD *oldProtect)
    {
        if (!NtProtectVirtualMemory_f)
        {
            printf("[ERROR] SyscallBypass::ProtectMemory - NtProtectVirtualMemory_f "
                   "is NULL\n");
            return false;
        }
        SIZE_T regionSize = size;
        NTSTATUS status = NtProtectVirtualMemory_f(
            GetCurrentProcess(), &address, &regionSize, protect, oldProtect);
        printf("[DEBUG] ProtectMemory - address=0x%p, size=%zu, protect=0x%X, "
               "status=0x%X\n",
               address, size, protect, status);
        return status == 0;
    }

    static PVOID AllocateMemory(SIZE_T size)
    {
        if (!NtAllocateVirtualMemory_f)
        {
            printf("[ERROR] SyscallBypass::AllocateMemory - "
                   "NtAllocateVirtualMemory_f is NULL\n");
            return NULL;
        }
        PVOID baseAddress = NULL;
        SIZE_T regionSize = size;
        NTSTATUS status = NtAllocateVirtualMemory_f(
            GetCurrentProcess(), &baseAddress, 0, &regionSize,
            MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
        printf("[DEBUG] AllocateMemory - size=%zu, baseAddress=0x%p, status=0x%X\n",
               size, baseAddress, status);
        return (status == 0) ? baseAddress : NULL;
    }

    static bool ReadMemory(HANDLE process, PVOID address, PVOID buffer,
                           SIZE_T size)
    {
        if (!NtReadVirtualMemory_f)
        {
            printf("[ERROR] SyscallBypass::ReadMemory - NtReadVirtualMemory_f is "
                   "NULL\n");
            return false;
        }
        SIZE_T bytesRead = 0;
        NTSTATUS status =
            NtReadVirtualMemory_f(process, address, buffer, size, &bytesRead);
        printf("[DEBUG] ReadMemory - address=0x%p, size=%zu, bytesRead=%zu, "
               "status=0x%X\n",
               address, size, bytesRead, status);
        return (status == 0 && bytesRead == size);
    }

    static bool WriteMemory(HANDLE process, PVOID address, PVOID buffer,
                            SIZE_T size)
    {
        if (!NtWriteVirtualMemory_f)
        {
            printf("[ERROR] SyscallBypass::WriteMemory - NtWriteVirtualMemory_f is "
                   "NULL\n");
            return false;
        }
        SIZE_T bytesWritten = 0;
        NTSTATUS status =
            NtWriteVirtualMemory_f(process, address, buffer, size, &bytesWritten);
        printf("[DEBUG] WriteMemory - address=0x%p, size=%zu, bytesWritten=%zu, "
               "status=0x%X\n",
               address, size, bytesWritten, status);
        return (status == 0 && bytesWritten == size);
    }
};