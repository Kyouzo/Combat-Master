#pragma once

#include <string>
#include <vector>
#include <windows.h>


typedef struct _UNICODE_STRING {
  USHORT Length;
  USHORT MaximumLength;
  PWCH Buffer;
} UNICODE_STRING;
typedef UNICODE_STRING *PUNICODE_STRING;

typedef struct _PEB_LDR_DATA {
  ULONG Length;
  BOOLEAN Initialized;
  PVOID SsHandle;
  LIST_ENTRY InLoadOrderModuleList;
  LIST_ENTRY InMemoryOrderModuleList;
  LIST_ENTRY InInitializationOrderModuleList;
} PEB_LDR_DATA, *PPEB_LDR_DATA;


struct _PEB;
typedef struct _PEB PEB, *PPEB;

typedef struct _LDR_MODULE {
  LIST_ENTRY InLoadOrderModuleList;
  LIST_ENTRY InMemoryOrderModuleList;
  LIST_ENTRY InInitializationOrderModuleList;
  PVOID BaseAddress;
  PVOID EntryPoint;
  ULONG SizeOfImage;
  UNICODE_STRING FullDllName;
  UNICODE_STRING BaseDllName;
  ULONG Flags;
  SHORT LoadCount;
  SHORT TlsIndex;
  LIST_ENTRY HashTableEntry;
  ULONG TimeDateStamp;
} LDR_MODULE, *PLDR_MODULE;

typedef struct _UNLINKED_MODULE {
  HMODULE hModule;
  PLIST_ENTRY RealInLoadOrderLinks;
  PLIST_ENTRY RealInMemoryOrderLinks;
  PLIST_ENTRY RealInInitializationOrderLinks;
  PLDR_MODULE Entry;
} UNLINKED_MODULE;

// Thread hiding structure
typedef struct _HIDDEN_THREAD {
  HANDLE hThread;
  DWORD dwThreadId;
} HIDDEN_THREAD;

#define UNLINK(x)                                                              \
  (x).Flink->Blink = (x).Blink;                                                \
  (x).Blink->Flink = (x).Flink;

#define RELINK(x, real)                                                        \
  (x).Flink->Blink = (real);                                                   \
  (x).Blink->Flink = (real);                                                   \
  (real)->Blink = (x).Blink;                                                   \
  (real)->Flink = (x).Flink;

struct FindModuleHandle {
  HMODULE m_hModule;
  FindModuleHandle(HMODULE hModule) : m_hModule(hModule) {}
  bool operator()(UNLINKED_MODULE const &Module) const {
    return (Module.hModule == m_hModule);
  }
};

extern std::vector<HANDLE> HiddenHandles;
extern std::vector<HIDDEN_THREAD> HiddenThreads;

void UnlinkModuleFromPEB(HMODULE hModule);
void RelinkModuleToPEB(HMODULE hModule);
void RemovePeHeader(HANDLE GetModuleBase);

void HideMemoryRegion(LPVOID lpAddress, SIZE_T dwSize);
void HideAllMemoryRegions(HMODULE hModule);
void HideThread(HANDLE hThread);
void HideCurrentThread();
void HideHandle(HANDLE hHandle);
void HideAllHandles();
void RestoreHiddenThreads();
void RestoreHiddenHandles();