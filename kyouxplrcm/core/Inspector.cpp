#include "Inspector.hpp"
#include "il2cpp_resolver.hpp"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <algorithm>
#include <cctype>
#include "kiero/minhook/include/MinHook.h"
#include <map>
#include <mutex>
#include <memory>
#include <chrono>
#include <queue>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <random>
#include <set>

// ============= FORWARD DECLARATIONS =============
static void UpdateObjectRegistry();
static void ProcessCallGraph();
static void AnalyzeMethodBehavior(uintptr_t methodPointer);
static void ScanManagedHeap();
static bool IsReadableMemory(uintptr_t address, size_t size);
static std::string WStringToString(const wchar_t *wstr);

// ============= GLOBAL STATE (preserved from original) =============
// NOTE: ActiveHookData is defined in Inspector.hpp
static std::map<uintptr_t, ActiveHookData> g_Hooks;
static std::mutex g_HookMutex;
InspectorState g_InspectorState;
// ============= ENHANCED FEATURES GLOBALS =============
static std::chrono::high_resolution_clock::time_point g_LastFrameTime;
std::atomic<bool> g_IndexingInProgress{false};      // REMOVED static
std::atomic<float> g_IndexingProgress{0.0f};        // REMOVED static
static std::mutex g_GlobalMethodMutex;
static std::mutex g_ObjectScanMutex;
static std::atomic<uint64_t> g_FrameCounter{0};

// Known class pointers cache for object scanning
static std::unordered_map<uintptr_t, std::string> g_ClassPointerCache;
static std::mutex g_ClassCacheMutex;

// ============= HOOK HANDLERS WITH TRAMPOLINES =============

// === BOOL RETURN ===
typedef bool(__fastcall *BoolFunc)(void *instance);

static bool __fastcall BoolHookHandler(void *instance)
{
    std::lock_guard<std::mutex> lock(g_HookMutex);

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.info.isHooked && data.info.modifyReturnValue)
        {
            if (data.info.returnType == "bool" || data.info.returnType == "System.Boolean")
            {
                const std::string &val = data.info.returnValueOverride;
                if (val == "true" || val == "1" || val == "True")
                    return true;
                else
                    return false;
            }
        }
    }

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.originalFunc &&
            (data.info.returnType == "bool" || data.info.returnType == "System.Boolean"))
        {
            return ((BoolFunc)data.originalFunc)(instance);
        }
    }

    return false;
}

// === INT RETURN (System.Int32) ===
typedef int(__fastcall *IntFunc)(void *instance);

static int __fastcall IntHookHandler(void *instance)
{
    std::lock_guard<std::mutex> lock(g_HookMutex);

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.info.isHooked && data.info.modifyReturnValue)
        {
            if (data.info.returnType == "int" || data.info.returnType == "System.Int32")
            {
                return atoi(data.info.returnValueOverride.c_str());
            }
        }
    }

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.originalFunc &&
            (data.info.returnType == "int" || data.info.returnType == "System.Int32"))
        {
            return ((IntFunc)data.originalFunc)(instance);
        }
    }

    return 0;
}

// === UINT RETURN (System.UInt32) ===
typedef unsigned int(__fastcall *UIntFunc)(void *instance);

static unsigned int __fastcall UIntHookHandler(void *instance)
{
    std::lock_guard<std::mutex> lock(g_HookMutex);

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.info.isHooked && data.info.modifyReturnValue)
        {
            if (data.info.returnType == "uint" || data.info.returnType == "System.UInt32" ||
                data.info.returnType == "unsigned int")
            {
                return (unsigned int)strtoul(data.info.returnValueOverride.c_str(), nullptr, 10);
            }
        }
    }

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.originalFunc &&
            (data.info.returnType == "uint" || data.info.returnType == "System.UInt32" ||
             data.info.returnType == "unsigned int"))
        {
            return ((UIntFunc)data.originalFunc)(instance);
        }
    }

    return 0;
}

// === SHORT RETURN (System.Int16) ===
typedef short(__fastcall *ShortFunc)(void *instance);

static short __fastcall ShortHookHandler(void *instance)
{
    std::lock_guard<std::mutex> lock(g_HookMutex);

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.info.isHooked && data.info.modifyReturnValue)
        {
            if (data.info.returnType == "short" || data.info.returnType == "System.Int16")
            {
                return (short)atoi(data.info.returnValueOverride.c_str());
            }
        }
    }

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.originalFunc &&
            (data.info.returnType == "short" || data.info.returnType == "System.Int16"))
        {
            return ((ShortFunc)data.originalFunc)(instance);
        }
    }

    return 0;
}

// === USHORT RETURN (System.UInt16) ===
typedef unsigned short(__fastcall *UShortFunc)(void *instance);

static unsigned short __fastcall UShortHookHandler(void *instance)
{
    std::lock_guard<std::mutex> lock(g_HookMutex);

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.info.isHooked && data.info.modifyReturnValue)
        {
            if (data.info.returnType == "ushort" || data.info.returnType == "System.UInt16" ||
                data.info.returnType == "unsigned short")
            {
                return (unsigned short)strtoul(data.info.returnValueOverride.c_str(), nullptr, 10);
            }
        }
    }

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.originalFunc &&
            (data.info.returnType == "ushort" || data.info.returnType == "System.UInt16" ||
             data.info.returnType == "unsigned short"))
        {
            return ((UShortFunc)data.originalFunc)(instance);
        }
    }

    return 0;
}

// === BYTE RETURN (System.Byte) ===
typedef unsigned char(__fastcall *ByteFunc)(void *instance);

static unsigned char __fastcall ByteHookHandler(void *instance)
{
    std::lock_guard<std::mutex> lock(g_HookMutex);

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.info.isHooked && data.info.modifyReturnValue)
        {
            if (data.info.returnType == "byte" || data.info.returnType == "System.Byte")
            {
                return (unsigned char)atoi(data.info.returnValueOverride.c_str());
            }
        }
    }

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.originalFunc &&
            (data.info.returnType == "byte" || data.info.returnType == "System.Byte"))
        {
            return ((ByteFunc)data.originalFunc)(instance);
        }
    }

    return 0;
}

// === SBYTE RETURN (System.SByte) ===
typedef signed char(__fastcall *SByteFunc)(void *instance);

static signed char __fastcall SByteHookHandler(void *instance)
{
    std::lock_guard<std::mutex> lock(g_HookMutex);

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.info.isHooked && data.info.modifyReturnValue)
        {
            if (data.info.returnType == "sbyte" || data.info.returnType == "System.SByte")
            {
                return (signed char)atoi(data.info.returnValueOverride.c_str());
            }
        }
    }

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.originalFunc &&
            (data.info.returnType == "sbyte" || data.info.returnType == "System.SByte"))
        {
            return ((SByteFunc)data.originalFunc)(instance);
        }
    }

    return 0;
}

// === FLOAT RETURN ===
typedef float(__fastcall *FloatFunc)(void *instance);

static float __fastcall FloatHookHandler(void *instance)
{
    std::lock_guard<std::mutex> lock(g_HookMutex);

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.info.isHooked && data.info.modifyReturnValue)
        {
            if (data.info.returnType == "float" || data.info.returnType == "System.Single")
            {
                return (float)atof(data.info.returnValueOverride.c_str());
            }
        }
    }

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.originalFunc &&
            (data.info.returnType == "float" || data.info.returnType == "System.Single"))
        {
            return ((FloatFunc)data.originalFunc)(instance);
        }
    }

    return 0.0f;
}

// === DOUBLE RETURN ===
typedef double(__fastcall *DoubleFunc)(void *instance);

static double __fastcall DoubleHookHandler(void *instance)
{
    std::lock_guard<std::mutex> lock(g_HookMutex);

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.info.isHooked && data.info.modifyReturnValue)
        {
            if (data.info.returnType == "double" || data.info.returnType == "System.Double")
            {
                return atof(data.info.returnValueOverride.c_str());
            }
        }
    }

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.originalFunc &&
            (data.info.returnType == "double" || data.info.returnType == "System.Double"))
        {
            return ((DoubleFunc)data.originalFunc)(instance);
        }
    }

    return 0.0;
}

// === LONG RETURN ===
typedef long long(__fastcall *LongFunc)(void *instance);

static long long __fastcall LongHookHandler(void *instance)
{
    std::lock_guard<std::mutex> lock(g_HookMutex);

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.info.isHooked && data.info.modifyReturnValue)
        {
            if (data.info.returnType == "long" || data.info.returnType == "System.Int64")
            {
                return _atoi64(data.info.returnValueOverride.c_str());
            }
        }
    }

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.originalFunc &&
            (data.info.returnType == "long" || data.info.returnType == "System.Int64"))
        {
            return ((LongFunc)data.originalFunc)(instance);
        }
    }

    return 0;
}

// === ULONG RETURN (System.UInt64) ===
typedef unsigned long long(__fastcall *ULongFunc)(void *instance);

static unsigned long long __fastcall ULongHookHandler(void *instance)
{
    std::lock_guard<std::mutex> lock(g_HookMutex);

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.info.isHooked && data.info.modifyReturnValue)
        {
            if (data.info.returnType == "ulong" || data.info.returnType == "System.UInt64" ||
                data.info.returnType == "unsigned long")
            {
                return _strtoui64(data.info.returnValueOverride.c_str(), nullptr, 10);
            }
        }
    }

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.originalFunc &&
            (data.info.returnType == "ulong" || data.info.returnType == "System.UInt64" ||
             data.info.returnType == "unsigned long"))
        {
            return ((ULongFunc)data.originalFunc)(instance);
        }
    }

    return 0;
}

// === CHAR RETURN (System.Char) ===
typedef wchar_t(__fastcall *CharFunc)(void *instance);

static wchar_t __fastcall CharHookHandler(void *instance)
{
    std::lock_guard<std::mutex> lock(g_HookMutex);

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.info.isHooked && data.info.modifyReturnValue)
        {
            if (data.info.returnType == "char" || data.info.returnType == "System.Char")
            {
                if (!data.info.returnValueOverride.empty())
                    return (wchar_t)data.info.returnValueOverride[0];
                return L'\0';
            }
        }
    }

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.originalFunc &&
            (data.info.returnType == "char" || data.info.returnType == "System.Char"))
        {
            return ((CharFunc)data.originalFunc)(instance);
        }
    }

    return L'\0';
}

// === STRING RETURN (System.String) ===
typedef void *(__fastcall *StringFunc)(void *instance);

static void *__fastcall StringHookHandler(void *instance)
{
    std::lock_guard<std::mutex> lock(g_HookMutex);

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.info.isHooked && data.info.modifyReturnValue)
        {
            if (data.info.returnType == "string" || data.info.returnType == "System.String")
            {
                // Create a new IL2CPP string and return it
                return (void *)IL2CPP::String::New(data.info.returnValueOverride.c_str());
            }
        }
    }

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.originalFunc &&
            (data.info.returnType == "string" || data.info.returnType == "System.String"))
        {
            return ((StringFunc)data.originalFunc)(instance);
        }
    }

    return nullptr;
}

// === VOID RETURN ===
typedef void(__fastcall *VoidFunc)(void *instance);

static void __fastcall VoidHookHandler(void *instance)
{
    std::lock_guard<std::mutex> lock(g_HookMutex);

    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.originalFunc)
        {
            ((VoidFunc)data.originalFunc)(instance);
            return;
        }
    }
}

// === OBJECT/POINTER RETURN (everything else - just passes through) ===
typedef void *(__fastcall *ObjectFunc)(void *instance);

static void *__fastcall ObjectHookHandler(void *instance)
{
    std::lock_guard<std::mutex> lock(g_HookMutex);

    // For object returns, we just call original since we can't easily modify
    for (auto &pair : g_Hooks)
    {
        ActiveHookData &data = pair.second;
        if (data.enabled && data.originalFunc)
        {
            return ((ObjectFunc)data.originalFunc)(instance);
        }
    }

    return nullptr;
}

// ============= Method Hooker Implementation =============

std::vector<InspectorMethodInfo> Inspector::FindHookableMethods(const char *className, const char *methodNameFilter)
{
    std::vector<InspectorMethodInfo> result;

    if (!className || !*className)
        return result;

    auto methods = GetClassMethods(className);

    for (const auto &method : methods)
    {
        if (method.methodPointer == 0)
            continue;

        if (methodNameFilter && *methodNameFilter)
        {
            std::string methodNameLower = method.name;
            std::string filterLower = methodNameFilter;
            std::transform(methodNameLower.begin(), methodNameLower.end(), methodNameLower.begin(), ::tolower);
            std::transform(filterLower.begin(), filterLower.end(), filterLower.begin(), ::tolower);

            if (methodNameLower.find(filterLower) == std::string::npos)
                continue;
        }

        result.push_back(method);
    }

    return result;
}

bool Inspector::HookMethod(MethodHookInfo &hookInfo)
{
    std::lock_guard<std::mutex> lock(g_HookMutex);

    if (hookInfo.methodPointer == 0)
    {
        printf("[HookMethod] Invalid method pointer\n");
        return false;
    }

    // Check if already hooked
    auto it = g_Hooks.find(hookInfo.methodPointer);
    if (it != g_Hooks.end())
    {
        // Update existing hook
        it->second.info = hookInfo;
        it->second.enabled = true;
        MH_EnableHook((void *)hookInfo.methodPointer);
        hookInfo.isHooked = true;
        printf("[HookMethod] Updated existing hook for %s::%s\n",
               hookInfo.className.c_str(), hookInfo.methodName.c_str());
        return true;
    }

    // Create new hook data
    ActiveHookData data;
    data.info = hookInfo;
    data.enabled = true;
    data.originalFunc = nullptr;

    void *hookHandler = nullptr;
    std::string returnTypeLower = hookInfo.returnType;
    std::transform(returnTypeLower.begin(), returnTypeLower.end(), returnTypeLower.begin(), ::tolower);

    // Select appropriate handler based on return type
    if (returnTypeLower == "bool" || returnTypeLower == "system.boolean")
        hookHandler = BoolHookHandler;
    else if (returnTypeLower == "int" || returnTypeLower == "system.int32")
        hookHandler = IntHookHandler;
    else if (returnTypeLower == "uint" || returnTypeLower == "system.uint32" || returnTypeLower == "unsigned int")
        hookHandler = UIntHookHandler;
    else if (returnTypeLower == "short" || returnTypeLower == "system.int16")
        hookHandler = ShortHookHandler;
    else if (returnTypeLower == "ushort" || returnTypeLower == "system.uint16" || returnTypeLower == "unsigned short")
        hookHandler = UShortHookHandler;
    else if (returnTypeLower == "byte" || returnTypeLower == "system.byte")
        hookHandler = ByteHookHandler;
    else if (returnTypeLower == "sbyte" || returnTypeLower == "system.sbyte")
        hookHandler = SByteHookHandler;
    else if (returnTypeLower == "float" || returnTypeLower == "system.single")
        hookHandler = FloatHookHandler;
    else if (returnTypeLower == "double" || returnTypeLower == "system.double")
        hookHandler = DoubleHookHandler;
    else if (returnTypeLower == "long" || returnTypeLower == "system.int64")
        hookHandler = LongHookHandler;
    else if (returnTypeLower == "ulong" || returnTypeLower == "system.uint64" || returnTypeLower == "unsigned long")
        hookHandler = ULongHookHandler;
    else if (returnTypeLower == "char" || returnTypeLower == "system.char")
        hookHandler = CharHookHandler;
    else if (returnTypeLower == "string" || returnTypeLower == "system.string")
        hookHandler = StringHookHandler;
    else if (returnTypeLower == "void")
        hookHandler = VoidHookHandler;
    else
    {
        // For any other type (objects, structs, etc.) use generic object handler
        // This prevents the "Unsupported return type" error
        printf("[HookMethod] Using generic handler for type: %s (monitoring only, no return modification)\n",
               hookInfo.returnType.c_str());
        hookHandler = ObjectHookHandler;

        // Disable return value modification for unsupported types
        if (hookInfo.modifyReturnValue)
        {
            printf("[HookMethod] Warning: Cannot modify return value for type %s\n", hookInfo.returnType.c_str());
            hookInfo.modifyReturnValue = false;
        }
    }

    // Create the hook with MinHook
    MH_STATUS status = MH_CreateHook(
        (void *)hookInfo.methodPointer,
        hookHandler,
        &data.originalFunc);

    if (status != MH_OK)
    {
        printf("[HookMethod] Failed to create hook: %s\n", MH_StatusToString(status));
        return false;
    }

    g_Hooks[hookInfo.methodPointer] = data;

    status = MH_EnableHook((void *)hookInfo.methodPointer);
    if (status != MH_OK)
    {
        printf("[HookMethod] Failed to enable hook: %s\n", MH_StatusToString(status));
        g_Hooks.erase(hookInfo.methodPointer);
        return false;
    }

    hookInfo.isHooked = true;
    data.info.isHooked = true;

    printf("[HookMethod] Successfully hooked %s::%s at 0x%llX\n",
           hookInfo.className.c_str(), hookInfo.methodName.c_str(), hookInfo.methodPointer);

    return true;
}

bool Inspector::UnhookMethod(MethodHookInfo &hookInfo)
{
    std::lock_guard<std::mutex> lock(g_HookMutex);

    auto it = g_Hooks.find(hookInfo.methodPointer);
    if (it == g_Hooks.end())
    {
        hookInfo.isHooked = false;
        return true;
    }

    MH_DisableHook((void *)hookInfo.methodPointer);
    MH_RemoveHook((void *)hookInfo.methodPointer);

    it->second.enabled = false;
    it->second.info.isHooked = false;
    g_Hooks.erase(it);

    hookInfo.isHooked = false;

    printf("[UnhookMethod] Unhooked %s::%s\n",
           hookInfo.className.c_str(), hookInfo.methodName.c_str());

    return true;
}

void Inspector::UpdateHookValue(MethodHookInfo &hookInfo)
{
    std::lock_guard<std::mutex> lock(g_HookMutex);

    auto it = g_Hooks.find(hookInfo.methodPointer);
    if (it != g_Hooks.end())
    {
        it->second.info = hookInfo;
    }
}

std::string Inspector::GetMethodReturnTypeString(const InspectorMethodInfo &method)
{
    return method.returnType;
}

void Inspector::BuildGlobalMethodIndex()
{
    if (g_IndexingInProgress.exchange(true))
        return;

    std::lock_guard<std::mutex> lock(g_GlobalMethodMutex);
    g_InspectorState.methodNameIndex.clear();
    g_InspectorState.enhancedMethodCache.clear();

    auto allClasses = GetAllClasses();
    size_t totalClasses = allClasses.size();
    size_t processedClasses = 0;

    for (const auto &className : allClasses)
    {
        auto methods = GetClassMethods(className.c_str());

        for (auto &method : methods)
        {
            if (method.methodPointer == 0)
                continue;

            EnhancedMethodInfo enhanced(method);
            enhanced.classification = ClassifyMethod(enhanced);
            enhanced.importanceScore = CalculateMethodImportance(method.methodPointer);

            // Auto-tag based on name and classification
            std::string lowerName = method.name;
            std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);

            if (lowerName.find("update") != std::string::npos)
                enhanced.tags.push_back("update");
            if (lowerName.find("damage") != std::string::npos || lowerName.find("health") != std::string::npos)
                enhanced.tags.push_back("combat");
            if (lowerName.find("move") != std::string::npos || lowerName.find("position") != std::string::npos)
                enhanced.tags.push_back("movement");
            if (lowerName.find("network") != std::string::npos || lowerName.find("rpc") != std::string::npos)
                enhanced.tags.push_back("network");
            if (lowerName.find("on") == 0)
                enhanced.tags.push_back("event");
            if (lowerName.find("get") != std::string::npos)
                enhanced.tags.push_back("getter");
            if (lowerName.find("set") != std::string::npos)
                enhanced.tags.push_back("setter");

            // Store in name index
            g_InspectorState.methodNameIndex[method.name].push_back(enhanced);
            g_InspectorState.enhancedMethodCache[method.methodPointer] = enhanced;

            // Add to classification index
            g_InspectorState.classifiedMethods[static_cast<int>(enhanced.classification)].push_back(method.methodPointer);
        }

        processedClasses++;
        g_IndexingProgress = (float)processedClasses / (float)totalClasses;
    }

    g_InspectorState.methodIndexBuilt = true;
    g_IndexingInProgress = false;
    g_IndexingProgress = 1.0f;

    printf("[Inspector] Global method index built: %zu unique method names, %zu total methods\n",
           g_InspectorState.methodNameIndex.size(), g_InspectorState.enhancedMethodCache.size());
}

std::vector<GlobalMethodEntry> Inspector::SearchGlobalMethods(const char *searchTerm, bool fuzzy)
{
    std::vector<GlobalMethodEntry> results;

    if (!searchTerm || !*searchTerm)
        return results;

    if (!g_InspectorState.methodIndexBuilt)
    {
        BuildGlobalMethodIndex();
    }

    std::string search = searchTerm;
    std::transform(search.begin(), search.end(), search.begin(), ::tolower);

    std::lock_guard<std::mutex> lock(g_GlobalMethodMutex);

    // Search by method name first
    for (const auto &[methodName, methods] : g_InspectorState.methodNameIndex)
    {
        std::string lowerName = methodName;
        std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);

        bool matches = false;
        if (fuzzy)
        {
            // Simple fuzzy: contains substring
            matches = (lowerName.find(search) != std::string::npos);
        }
        else
        {
            matches = (lowerName == search);
        }

        if (matches)
        {
            for (const auto &method : methods)
            {
                GlobalMethodEntry entry;
                entry.name = method.name;
                entry.fullSignature = method.GetSignature();
                entry.className = ""; // We don't track class name in this structure yet
                entry.returnType = method.returnType;
                entry.methodPointer = method.methodPointer;
                entry.rva = method.rva;
                entry.argsCount = method.argsCount;
                entry.isStatic = method.isStatic;
                entry.isVirtual = method.isVirtual;
                entry.popularityScore = method.importanceScore;
                entry.globalCallCount = GetMethodCallCount(method.methodPointer);
                entry.tags = method.tags;
                entry.classification = method.classification;

                // Try to get class name
                auto it = g_InspectorState.enhancedMethodCache.find(method.methodPointer);
                if (it != g_InspectorState.enhancedMethodCache.end())
                {
                    // Class name not stored, but we can search
                }

                results.push_back(entry);
            }
        }
    }

    // Also search by class name if provided
    for (const auto &[ptr, method] : g_InspectorState.enhancedMethodCache)
    {
        // Additional search logic can be added here
    }

    // Sort by popularity score
    std::sort(results.begin(), results.end(), [](const GlobalMethodEntry &a, const GlobalMethodEntry &b)
              { return a.popularityScore > b.popularityScore; });

    return results;
}

std::vector<GlobalMethodEntry> Inspector::GetMethodsByTag(const std::string &tag)
{
    std::vector<GlobalMethodEntry> results;

    if (!g_InspectorState.methodIndexBuilt)
        BuildGlobalMethodIndex();

    std::lock_guard<std::mutex> lock(g_GlobalMethodMutex);

    for (const auto &[ptr, method] : g_InspectorState.enhancedMethodCache)
    {
        if (std::find(method.tags.begin(), method.tags.end(), tag) != method.tags.end())
        {
            GlobalMethodEntry entry;
            entry.name = method.name;
            entry.fullSignature = method.GetSignature();
            entry.returnType = method.returnType;
            entry.methodPointer = method.methodPointer;
            entry.rva = method.rva;
            entry.argsCount = method.argsCount;
            entry.isStatic = method.isStatic;
            entry.isVirtual = method.isVirtual;
            entry.popularityScore = method.importanceScore;
            entry.globalCallCount = GetMethodCallCount(method.methodPointer);
            entry.tags = method.tags;
            entry.classification = method.classification;
            results.push_back(entry);
        }
    }

    return results;
}

std::vector<GlobalMethodEntry> Inspector::GetMethodsByClassification(MethodClassification classification)
{
    std::vector<GlobalMethodEntry> results;

    if (!g_InspectorState.methodIndexBuilt)
        BuildGlobalMethodIndex();

    auto it = g_InspectorState.classifiedMethods.find(static_cast<int>(classification));
    if (it == g_InspectorState.classifiedMethods.end())
        return results;

    for (uintptr_t ptr : it->second)
    {
        auto methodIt = g_InspectorState.enhancedMethodCache.find(ptr);
        if (methodIt == g_InspectorState.enhancedMethodCache.end())
            continue;

        const auto &method = methodIt->second;

        GlobalMethodEntry entry;
        entry.name = method.name;
        entry.fullSignature = method.GetSignature();
        entry.returnType = method.returnType;
        entry.methodPointer = method.methodPointer;
        entry.rva = method.rva;
        entry.argsCount = method.argsCount;
        entry.isStatic = method.isStatic;
        entry.isVirtual = method.isVirtual;
        entry.popularityScore = method.importanceScore;
        entry.globalCallCount = GetMethodCallCount(method.methodPointer);
        entry.tags = method.tags;
        entry.classification = method.classification;
        results.push_back(entry);
    }

    return results;
}

std::vector<GlobalMethodEntry> Inspector::GetFrequentlyCalledMethods(int topN)
{
    std::vector<GlobalMethodEntry> results;

    std::lock_guard<std::mutex> lock(g_InspectorState.callRecordMutex);

    // Create vector of pairs for sorting
    std::vector<std::pair<uintptr_t, uint64_t>> sortedCalls;
    for (const auto &[ptr, metrics] : g_InspectorState.methodCallMetrics)
    {
        sortedCalls.push_back({ptr, metrics.callCount.load()});
    }

    std::sort(sortedCalls.begin(), sortedCalls.end(),
              [](const auto &a, const auto &b)
              { return a.second > b.second; });

    int count = 0;
    for (const auto &[ptr, callCount] : sortedCalls)
    {
        if (count++ >= topN)
            break;

        auto it = g_InspectorState.enhancedMethodCache.find(ptr);
        if (it != g_InspectorState.enhancedMethodCache.end())
        {
            const auto &method = it->second;

            GlobalMethodEntry entry;
            entry.name = method.name;
            entry.fullSignature = method.GetSignature();
            entry.returnType = method.returnType;
            entry.methodPointer = method.methodPointer;
            entry.rva = method.rva;
            entry.argsCount = method.argsCount;
            entry.isStatic = method.isStatic;
            entry.isVirtual = method.isVirtual;
            entry.popularityScore = method.importanceScore;
            entry.globalCallCount = callCount;
            entry.tags = method.tags;
            entry.classification = method.classification;
            results.push_back(entry);
        }
    }

    return results;
}

EnhancedMethodInfo Inspector::GetEnhancedMethodInfo(uintptr_t methodPointer)
{
    auto it = g_InspectorState.enhancedMethodCache.find(methodPointer);
    if (it != g_InspectorState.enhancedMethodCache.end())
        return it->second;

    return EnhancedMethodInfo();
}

EnhancedMethodInfo Inspector::GetEnhancedMethodInfo(const char *className, const char *methodName)
{
    uintptr_t ptr = FindMethodPointer(className, methodName, -1);
    return GetEnhancedMethodInfo(ptr);
}

// ============= NEW: LIVE OBJECT REGISTRY IMPLEMENTATION =============

void Inspector::ScanForObjects(bool forceFullScan)
{
    std::lock_guard<std::mutex> lock(g_InspectorState.objectRegistryMutex);

    static auto lastFullScan = std::chrono::high_resolution_clock::now();
    auto now = std::chrono::high_resolution_clock::now();
    float elapsed = std::chrono::duration<float>(now - lastFullScan).count();

    if (!forceFullScan && elapsed < g_InspectorState.scanInterval)
        return;

    lastFullScan = now;

    // Scan managed heap for objects
    ScanManagedHeap();

    // Update activity status
    for (auto &obj : g_InspectorState.registeredObjects)
    {
        // Check if object is still valid
        if (!IsValidObject(obj.address))
        {
            obj.isAlive = false;
            obj.destroyTime = now;
        }
        else
        {
            obj.lastSeen = now;
            obj.isAlive = true;

            // Try to update position if transform exists
            if (obj.hasTransform)
            {
                // Position update logic would go here
                // Requires specific game SDK integration
            }
        }
    }

    // Remove dead objects older than 10 seconds
    g_InspectorState.registeredObjects.erase(
        std::remove_if(g_InspectorState.registeredObjects.begin(),
                       g_InspectorState.registeredObjects.end(),
                       [now](const RegisteredObject &obj)
                       {
                           if (obj.isAlive)
                               return false;
                           float deadTime = std::chrono::duration<float>(now - obj.destroyTime).count();
                           return deadTime > 10.0f;
                       }),
        g_InspectorState.registeredObjects.end());

    // Rebuild index map
    g_InspectorState.objectIndexMap.clear();
    g_InspectorState.objectsByClass.clear();

    for (size_t i = 0; i < g_InspectorState.registeredObjects.size(); i++)
    {
        const auto &obj = g_InspectorState.registeredObjects[i];
        g_InspectorState.objectIndexMap[obj.address] = i;
        g_InspectorState.objectsByClass[obj.className].push_back(i);
    }
}

void Inspector::RegisterObject(uintptr_t address, const char *className)
{
    if (address == 0 || !className)
        return;

    std::lock_guard<std::mutex> lock(g_InspectorState.objectRegistryMutex);

    // Check if already registered
    auto it = g_InspectorState.objectIndexMap.find(address);
    if (it != g_InspectorState.objectIndexMap.end())
    {
        auto &obj = g_InspectorState.registeredObjects[it->second];
        obj.lastSeen = std::chrono::high_resolution_clock::now();
        obj.isAlive = true;
        return;
    }

    RegisteredObject obj;
    obj.address = address;
    obj.className = className;
    obj.classPointer = (uintptr_t)IL2CPP::Class::Find(className);
    obj.displayName = std::string(className) + "@" + FormatPointer(address);
    obj.generation = ++g_FrameCounter;

    g_InspectorState.registeredObjects.push_back(obj);
    g_InspectorState.objectIndexMap[address] = g_InspectorState.registeredObjects.size() - 1;
    g_InspectorState.objectsByClass[className].push_back(g_InspectorState.registeredObjects.size() - 1);
}

void Inspector::UnregisterObject(uintptr_t address)
{
    std::lock_guard<std::mutex> lock(g_InspectorState.objectRegistryMutex);

    auto it = g_InspectorState.objectIndexMap.find(address);
    if (it != g_InspectorState.objectIndexMap.end())
    {
        auto &obj = g_InspectorState.registeredObjects[it->second];
        obj.isAlive = false;
        obj.destroyTime = std::chrono::high_resolution_clock::now();
    }
}

void Inspector::UpdateObjectActivity(uintptr_t address)
{
    std::lock_guard<std::mutex> lock(g_InspectorState.objectRegistryMutex);

    auto it = g_InspectorState.objectIndexMap.find(address);
    if (it != g_InspectorState.objectIndexMap.end())
    {
        auto &obj = g_InspectorState.registeredObjects[it->second];
        obj.lastSeen = std::chrono::high_resolution_clock::now();
    }
}

std::vector<RegisteredObject> Inspector::GetObjectsByClass(const char *className)
{
    std::vector<RegisteredObject> results;

    std::lock_guard<std::mutex> lock(g_InspectorState.objectRegistryMutex);

    auto it = g_InspectorState.objectsByClass.find(className);
    if (it != g_InspectorState.objectsByClass.end())
    {
        for (size_t idx : it->second)
        {
            if (g_InspectorState.registeredObjects[idx].isAlive)
                results.push_back(g_InspectorState.registeredObjects[idx]);
        }
    }

    // Sort by last seen (most recent first)
    std::sort(results.begin(), results.end(), [](const RegisteredObject &a, const RegisteredObject &b)
              { return a.lastSeen > b.lastSeen; });

    return results;
}

std::vector<RegisteredObject> Inspector::GetAllActiveObjects()
{
    std::vector<RegisteredObject> results;

    std::lock_guard<std::mutex> lock(g_InspectorState.objectRegistryMutex);

    for (const auto &obj : g_InspectorState.registeredObjects)
    {
        if (obj.isAlive)
            results.push_back(obj);
    }

    return results;
}

RegisteredObject *Inspector::FindObject(uintptr_t address)
{
    std::lock_guard<std::mutex> lock(g_InspectorState.objectRegistryMutex);

    auto it = g_InspectorState.objectIndexMap.find(address);
    if (it != g_InspectorState.objectIndexMap.end())
        return &g_InspectorState.registeredObjects[it->second];

    return nullptr;
}

void Inspector::RefreshObjectHierarchy()
{
    std::lock_guard<std::mutex> lock(g_InspectorState.objectRegistryMutex);

    for (auto &obj : g_InspectorState.registeredObjects)
    {
        if (!obj.isAlive)
            continue;

        obj.children.clear();
        obj.components.clear();

        // This would require game-specific GameObject/Transform API calls
        // Example structure (commented out - requires actual game SDK):
        /*
        auto transform = GetTransform(obj.address);
        if (transform)
        {
            obj.hasTransform = true;
            obj.posX = transform->GetPosition().x;
            obj.posY = transform->GetPosition().y;
            obj.posZ = transform->GetPosition().z;

            // Get children
            int childCount = transform->GetChildCount();
            for (int i = 0; i < childCount; i++)
            {
                auto child = transform->GetChild(i);
                if (child)
                    obj.children.push_back((uintptr_t)child);
            }

            // Get parent
            auto parent = transform->GetParent();
            if (parent)
                obj.parent = (uintptr_t)parent;
        }
        */
    }
}

void Inspector::UpdateObjectPositions()
{
    RefreshObjectHierarchy();
}

// ============= NEW: METHOD CALL TRACKING IMPLEMENTATION =============

void Inspector::RecordMethodCall(uintptr_t methodPointer, uintptr_t instancePtr,
                                 const std::vector<uint64_t> &params, uint64_t returnValue,
                                 double executionTimeMs, bool modifiedReturn, bool modifiedParams)
{
    if (!g_InspectorState.callTrackingEnabled)
        return;

    auto now = std::chrono::high_resolution_clock::now();
    uint32_t threadId = GetCurrentThreadId();

    // Update metrics
    {
        std::lock_guard<std::mutex> lock(g_InspectorState.callRecordMutex);

        auto &metrics = g_InspectorState.methodCallMetrics[methodPointer];
        metrics.callCount++;
        metrics.callsThisFrame++;
        metrics.totalCycles += (uint64_t)(executionTimeMs * 1000000); // Convert to cycles approx

        auto timeSinceEpoch = now.time_since_epoch();
        if (metrics.callCount == 1)
        {
            metrics.firstCallTime = now;
        }
        metrics.lastCallTime = now;

        // Update timing stats
        double oldAvg = metrics.avgTimeMs;
        uint64_t n = metrics.callCount.load();
        metrics.avgTimeMs = oldAvg + (executionTimeMs - oldAvg) / n;

        if (executionTimeMs < metrics.minTimeMs)
            metrics.minTimeMs = executionTimeMs;
        if (executionTimeMs > metrics.maxTimeMs)
            metrics.maxTimeMs = executionTimeMs;

        metrics.threadCallCounts[threadId]++;

        // Store call record if enabled
        if (g_InspectorState.logParameters || g_InspectorState.logReturnValues)
        {
            MethodCallRecord record;
            record.timestamp = std::chrono::duration_cast<std::chrono::microseconds>(
                                   now.time_since_epoch())
                                   .count();
            record.instancePtr = instancePtr;
            record.parameters = params;
            record.returnValue = returnValue;
            record.executionTimeMs = executionTimeMs;
            record.threadId = threadId;
            record.modifiedReturn = modifiedReturn;
            record.modifiedParams = modifiedParams;

            g_InspectorState.recentCallRecords.push_back(record);

            // Keep only last N records
            while (g_InspectorState.recentCallRecords.size() > g_InspectorState.maxCallRecords)
            {
                g_InspectorState.recentCallRecords.erase(g_InspectorState.recentCallRecords.begin());
            }
        }
    }

    // Update object call count if instance provided
    if (instancePtr != 0)
    {
        std::lock_guard<std::mutex> lock(g_InspectorState.objectRegistryMutex);

        auto it = g_InspectorState.objectIndexMap.find(instancePtr);
        if (it != g_InspectorState.objectIndexMap.end())
        {
            auto &obj = g_InspectorState.registeredObjects[it->second];
            obj.totalMethodCalls++;

            // Try to get method name
            auto methodIt = g_InspectorState.enhancedMethodCache.find(methodPointer);
            if (methodIt != g_InspectorState.enhancedMethodCache.end())
            {
                obj.methodCallCounts[methodIt->second.name]++;
            }
        }
    }

    // Update call graph
    if (g_InspectorState.callGraphEnabled)
    {
        // Track call stack for graph building
        static thread_local std::vector<uintptr_t> callStack;

        if (!callStack.empty())
        {
            uintptr_t caller = callStack.back();
            AddCallGraphEdge(caller, methodPointer);
        }

        callStack.push_back(methodPointer);

        // Process the actual method call
        // In a real implementation, this would be done through hook trampolines

        callStack.pop_back();
    }
}

CallMetrics Inspector::GetMethodMetrics(uintptr_t methodPointer)
{
    std::lock_guard<std::mutex> lock(g_InspectorState.callRecordMutex);

    auto it = g_InspectorState.methodCallMetrics.find(methodPointer);
    if (it != g_InspectorState.methodCallMetrics.end())
    {
        CallMetrics result;
        result.callCount = it->second.callCount.load();
        result.totalCycles = it->second.totalCycles.load();
        result.lastCallTime = it->second.lastCallTime;
        result.firstCallTime = it->second.firstCallTime;
        result.avgTimeMs = it->second.avgTimeMs;
        result.minTimeMs = it->second.minTimeMs;
        result.maxTimeMs = it->second.maxTimeMs;
        result.callsThisFrame = it->second.callsThisFrame;
        result.lastFrameCallCount = it->second.lastFrameCallCount;
        result.threadCallCounts = it->second.threadCallCounts;
        return result;
    }

    return CallMetrics();
}

std::vector<MethodCallRecord> Inspector::GetRecentCalls(int count)
{
    std::vector<MethodCallRecord> results;

    std::lock_guard<std::mutex> lock(g_InspectorState.callRecordMutex);

    int startIdx = (std::max)(0, (int)g_InspectorState.recentCallRecords.size() - count);
    for (size_t i = startIdx; i < g_InspectorState.recentCallRecords.size(); i++)
    {
        results.push_back(g_InspectorState.recentCallRecords[i]);
    }

    return results;
}

std::vector<MethodCallRecord> Inspector::GetCallsForMethod(uintptr_t methodPointer, int count)
{
    std::vector<MethodCallRecord> results;

    std::lock_guard<std::mutex> lock(g_InspectorState.callRecordMutex);

    // Search backwards for this method's calls
    for (auto it = g_InspectorState.recentCallRecords.rbegin();
         it != g_InspectorState.recentCallRecords.rend() && (int)results.size() < count;
         ++it)
    {
        // Note: We don't store methodPointer in record currently
        // Would need to add it to MethodCallRecord
    }

    return results;
}

std::vector<MethodCallRecord> Inspector::GetCallsForObject(uintptr_t objectPtr, int count)
{
    std::vector<MethodCallRecord> results;

    std::lock_guard<std::mutex> lock(g_InspectorState.callRecordMutex);

    for (auto it = g_InspectorState.recentCallRecords.rbegin();
         it != g_InspectorState.recentCallRecords.rend() && (int)results.size() < count;
         ++it)
    {
        if (it->instancePtr == objectPtr)
        {
            results.push_back(*it);
        }
    }

    return results;
}

void Inspector::ClearCallHistory()
{
    std::lock_guard<std::mutex> lock(g_InspectorState.callRecordMutex);

    g_InspectorState.recentCallRecords.clear();
    g_InspectorState.methodCallMetrics.clear();
}

void Inspector::UpdateFrameCallCounts()
{
    std::lock_guard<std::mutex> lock(g_InspectorState.callRecordMutex);

    for (auto &[ptr, metrics] : g_InspectorState.methodCallMetrics)
    {
        metrics.lastFrameCallCount = metrics.callsThisFrame;
        metrics.callsThisFrame = 0;
    }

    g_FrameCounter++;
}

// ============= NEW: CALL GRAPH IMPLEMENTATION =============

void Inspector::BuildCallGraph()
{
    std::lock_guard<std::mutex> lock(g_InspectorState.callRecordMutex);

    g_InspectorState.callGraph.clear();
    g_InspectorState.callGraphRoots.clear();

    // Build graph from recorded calls
    // This is simplified - real implementation would use recorded edge data

    // Identify roots (methods with no callers)
    for (const auto &[ptr, node] : g_InspectorState.callGraph)
    {
        if (node.callers.empty())
        {
            g_InspectorState.callGraphRoots.push_back(ptr);
            g_InspectorState.callGraph[ptr].isRoot = true;
        }
        if (node.callees.empty())
        {
            g_InspectorState.callGraph[ptr].isLeaf = true;
        }
    }
}

void Inspector::AddCallGraphEdge(uintptr_t caller, uintptr_t callee)
{
    if (caller == 0 || callee == 0)
        return;

    std::lock_guard<std::mutex> lock(g_InspectorState.callRecordMutex);

    // Initialize nodes if they don't exist
    if (g_InspectorState.callGraph.find(caller) == g_InspectorState.callGraph.end())
    {
        CallGraphNode node;
        node.methodPointer = caller;

        auto it = g_InspectorState.enhancedMethodCache.find(caller);
        if (it != g_InspectorState.enhancedMethodCache.end())
            node.methodName = it->second.name;
        else
            node.methodName = FormatPointer(caller);

        g_InspectorState.callGraph[caller] = node;
    }

    if (g_InspectorState.callGraph.find(callee) == g_InspectorState.callGraph.end())
    {
        CallGraphNode node;
        node.methodPointer = callee;

        auto it = g_InspectorState.enhancedMethodCache.find(callee);
        if (it != g_InspectorState.enhancedMethodCache.end())
            node.methodName = it->second.name;
        else
            node.methodName = FormatPointer(callee);

        g_InspectorState.callGraph[callee] = node;
    }

    // Add edge
    auto &callerNode = g_InspectorState.callGraph[caller];
    auto &calleeNode = g_InspectorState.callGraph[callee];

    if (std::find(callerNode.callees.begin(), callerNode.callees.end(), callee) == callerNode.callees.end())
        callerNode.callees.push_back(callee);

    if (std::find(calleeNode.callers.begin(), calleeNode.callers.end(), caller) == calleeNode.callers.end())
        calleeNode.callers.push_back(caller);

    callerNode.callCount++;
}

std::vector<CallGraphNode> Inspector::GetCallGraph(const std::string &rootMethod)
{
    std::vector<CallGraphNode> results;

    if (!g_InspectorState.callGraphEnabled)
        return results;

    std::lock_guard<std::mutex> lock(g_InspectorState.callRecordMutex);

    if (rootMethod.empty())
    {
        // Return all roots
        for (uintptr_t root : g_InspectorState.callGraphRoots)
        {
            results.push_back(g_InspectorState.callGraph[root]);
        }
    }
    else
    {
        // Find method by name and return its subgraph
        for (const auto &[ptr, node] : g_InspectorState.callGraph)
        {
            if (node.methodName == rootMethod)
            {
                results.push_back(node);
                break;
            }
        }
    }

    return results;
}

std::vector<CallGraphNode> Inspector::GetCallers(uintptr_t methodPointer, int maxDepth)
{
    std::vector<CallGraphNode> results;
    std::set<uintptr_t> visited;
    std::queue<std::pair<uintptr_t, int>> toProcess;

    toProcess.push({methodPointer, 0});

    while (!toProcess.empty())
    {
        auto [current, depth] = toProcess.front();
        toProcess.pop();

        if (visited.count(current) || depth > maxDepth)
            continue;

        visited.insert(current);

        auto it = g_InspectorState.callGraph.find(current);
        if (it != g_InspectorState.callGraph.end())
        {
            results.push_back(it->second);

            for (uintptr_t caller : it->second.callers)
            {
                toProcess.push({caller, depth + 1});
            }
        }
    }

    return results;
}

std::vector<CallGraphNode> Inspector::GetCallees(uintptr_t methodPointer, int maxDepth)
{
    std::vector<CallGraphNode> results;
    std::set<uintptr_t> visited;
    std::queue<std::pair<uintptr_t, int>> toProcess;

    toProcess.push({methodPointer, 0});

    while (!toProcess.empty())
    {
        auto [current, depth] = toProcess.front();
        toProcess.pop();

        if (visited.count(current) || depth > maxDepth)
            continue;

        visited.insert(current);

        auto it = g_InspectorState.callGraph.find(current);
        if (it != g_InspectorState.callGraph.end())
        {
            results.push_back(it->second);

            for (uintptr_t callee : it->second.callees)
            {
                toProcess.push({callee, depth + 1});
            }
        }
    }

    return results;
}

std::vector<CallGraphNode> Inspector::FindCallPaths(uintptr_t from, uintptr_t to)
{
    std::vector<CallGraphNode> path;
    std::set<uintptr_t> visited;

    // BFS to find shortest path
    std::queue<std::vector<uintptr_t>> queue;
    queue.push({from});

    while (!queue.empty())
    {
        auto currentPath = queue.front();
        queue.pop();

        uintptr_t current = currentPath.back();

        if (current == to)
        {
            // Found path - convert to nodes
            for (uintptr_t ptr : currentPath)
            {
                auto it = g_InspectorState.callGraph.find(ptr);
                if (it != g_InspectorState.callGraph.end())
                    path.push_back(it->second);
            }
            break;
        }

        if (visited.count(current))
            continue;

        visited.insert(current);

        auto it = g_InspectorState.callGraph.find(current);
        if (it != g_InspectorState.callGraph.end())
        {
            for (uintptr_t callee : it->second.callees)
            {
                auto newPath = currentPath;
                newPath.push_back(callee);
                queue.push(newPath);
            }
        }
    }

    return path;
}

void Inspector::ExportCallGraph(const char *filename)
{
    FILE *file = fopen(filename, "w");
    if (!file)
        return;

    fprintf(file, "digraph CallGraph {\n");
    fprintf(file, "    node [shape=box];\n");

    for (const auto &[ptr, node] : g_InspectorState.callGraph)
    {
        fprintf(file, "    \"%llx\" [label=\"%s\\nCalls: %llu\"];\n",
                (unsigned long long)ptr, node.methodName.c_str(), (unsigned long long)node.callCount);

        for (uintptr_t callee : node.callees)
        {
            fprintf(file, "    \"%llx\" -> \"%llx\";\n",
                    (unsigned long long)ptr, (unsigned long long)callee);
        }
    }

    fprintf(file, "}\n");
    fclose(file);
}

// ============= NEW: METHOD CLASSIFICATION IMPLEMENTATION =============

void Inspector::ClassifyMethods()
{
    if (!g_InspectorState.methodIndexBuilt)
        BuildGlobalMethodIndex();

    std::lock_guard<std::mutex> lock(g_GlobalMethodMutex);

    for (auto &[ptr, method] : g_InspectorState.enhancedMethodCache)
    {
        method.classification = ClassifyMethod(method);
        g_InspectorState.classifiedMethods[static_cast<int>(method.classification)].push_back(ptr);
    }
}

MethodClassification Inspector::ClassifyMethod(uintptr_t methodPointer)
{
    auto it = g_InspectorState.enhancedMethodCache.find(methodPointer);
    if (it != g_InspectorState.enhancedMethodCache.end())
        return ClassifyMethod(it->second);

    return MethodClassification::Unknown;
}

MethodClassification Inspector::ClassifyMethod(const EnhancedMethodInfo &method)
{
    std::string lowerName = method.name;
    std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);

    // Unity lifecycle methods
    if (lowerName == "update")
        return MethodClassification::Update;
    if (lowerName == "lateupdate")
        return MethodClassification::LateUpdate;
    if (lowerName == "fixedupdate")
        return MethodClassification::FixedUpdate;
    if (lowerName == "awake")
        return MethodClassification::Awake;
    if (lowerName == "start")
        return MethodClassification::Start;
    if (lowerName == "onenable")
        return MethodClassification::OnEnable;
    if (lowerName == "ondisable")
        return MethodClassification::OnDisable;
    if (lowerName == "ondestroy")
        return MethodClassification::OnDestroy;

    // Combat/damage related
    if (lowerName.find("damage") != std::string::npos)
        return MethodClassification::Damage;
    if (lowerName.find("health") != std::string::npos)
        return MethodClassification::Health;
    if (lowerName.find("attack") != std::string::npos)
        return MethodClassification::Combat;
    if (lowerName.find("shoot") != std::string::npos || lowerName.find("fire") != std::string::npos)
        return MethodClassification::Weapon;

    // Movement
    if (lowerName.find("move") != std::string::npos || lowerName.find("position") != std::string::npos)
        return MethodClassification::Movement;

    // Physics
    if (lowerName.find("collision") != std::string::npos || lowerName.find("trigger") != std::string::npos ||
        lowerName.find("rigidbody") != std::string::npos || lowerName.find("physics") != std::string::npos)
        return MethodClassification::Physics;

    // Network
    if (lowerName.find("rpc") != std::string::npos || lowerName.find("network") != std::string::npos ||
        lowerName.find("sync") != std::string::npos || lowerName.find("photon") != std::string::npos)
        return MethodClassification::Network;

    // UI
    if (lowerName.find("ui") != std::string::npos || lowerName.find("gui") != std::string::npos ||
        lowerName.find("button") != std::string::npos || lowerName.find("text") != std::string::npos)
        return MethodClassification::UI;

    // Input
    if (lowerName.find("input") != std::string::npos || lowerName.find("key") != std::string::npos ||
        lowerName.find("mouse") != std::string::npos || lowerName.find("touch") != std::string::npos)
        return MethodClassification::Input;

    // AI
    if (lowerName.find("ai") != std::string::npos || lowerName.find("bot") != std::string::npos ||
        lowerName.find("behavior") != std::string::npos)
        return MethodClassification::AI;

    // Animation
    if (lowerName.find("anim") != std::string::npos)
        return MethodClassification::Animation;

    // Audio
    if (lowerName.find("audio") != std::string::npos || lowerName.find("sound") != std::string::npos)
        return MethodClassification::Audio;

    // Getters/Setters
    if (lowerName.find("get") == 0)
        return MethodClassification::Getter;
    if (lowerName.find("set") == 0)
        return MethodClassification::Setter;

    // Event handlers
    if (lowerName.find("on") == 0)
        return MethodClassification::Event;

    // Coroutines
    if (method.returnType == "System.Collections.IEnumerator")
        return MethodClassification::Coroutine;

    // Initialization
    if (lowerName.find("init") != std::string::npos || lowerName.find("initialize") != std::string::npos)
        return MethodClassification::Initialization;

    return MethodClassification::Unknown;
}

std::string Inspector::ClassificationToString(MethodClassification classification)
{
    switch (classification)
    {
    case MethodClassification::Update:
        return "Update";
    case MethodClassification::LateUpdate:
        return "LateUpdate";
    case MethodClassification::FixedUpdate:
        return "FixedUpdate";
    case MethodClassification::Awake:
        return "Awake";
    case MethodClassification::Start:
        return "Start";
    case MethodClassification::OnEnable:
        return "OnEnable";
    case MethodClassification::OnDisable:
        return "OnDisable";
    case MethodClassification::OnDestroy:
        return "OnDestroy";
    case MethodClassification::Movement:
        return "Movement";
    case MethodClassification::Combat:
        return "Combat";
    case MethodClassification::Damage:
        return "Damage";
    case MethodClassification::Health:
        return "Health";
    case MethodClassification::Weapon:
        return "Weapon";
    case MethodClassification::UI:
        return "UI";
    case MethodClassification::Network:
        return "Network";
    case MethodClassification::Physics:
        return "Physics";
    case MethodClassification::Input:
        return "Input";
    case MethodClassification::AI:
        return "AI";
    case MethodClassification::Animation:
        return "Animation";
    case MethodClassification::Audio:
        return "Audio";
    case MethodClassification::Initialization:
        return "Init";
    case MethodClassification::Cleanup:
        return "Cleanup";
    case MethodClassification::Getter:
        return "Getter";
    case MethodClassification::Setter:
        return "Setter";
    case MethodClassification::Event:
        return "Event";
    case MethodClassification::Coroutine:
        return "Coroutine";
    case MethodClassification::Utility:
        return "Utility";
    default:
        return "Unknown";
    }
}

std::vector<uintptr_t> Inspector::GetMethodsByType(MethodClassification type)
{
    auto it = g_InspectorState.classifiedMethods.find(static_cast<int>(type));
    if (it != g_InspectorState.classifiedMethods.end())
        return it->second;

    return {};
}

void Inspector::AutoTagMethods()
{
    if (!g_InspectorState.methodIndexBuilt)
        BuildGlobalMethodIndex();

    for (auto &[ptr, method] : g_InspectorState.enhancedMethodCache)
    {
        method.tags.clear();

        std::string lowerName = method.name;
        std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);

        // Auto-tagging based on name patterns
        if (lowerName.find("update") != std::string::npos)
            method.tags.push_back("update");
        if (lowerName.find("fixed") != std::string::npos)
            method.tags.push_back("fixed");
        if (lowerName.find("late") != std::string::npos)
            method.tags.push_back("late");
        if (lowerName.find("damage") != std::string::npos)
            method.tags.push_back("damage");
        if (lowerName.find("health") != std::string::npos || lowerName.find("hp") != std::string::npos)
            method.tags.push_back("health");
        if (lowerName.find("move") != std::string::npos)
            method.tags.push_back("movement");
        if (lowerName.find("shoot") != std::string::npos || lowerName.find("fire") != std::string::npos)
            method.tags.push_back("shooting");
        if (lowerName.find("reload") != std::string::npos)
            method.tags.push_back("weapon");
        if (lowerName.find("spawn") != std::string::npos)
            method.tags.push_back("spawning");
        if (lowerName.find("die") != std::string::npos || lowerName.find("death") != std::string::npos)
            method.tags.push_back("death");
        if (lowerName.find("respawn") != std::string::npos)
            method.tags.push_back("respawn");
        if (lowerName.find("score") != std::string::npos || lowerName.find("point") != std::string::npos)
            method.tags.push_back("scoring");
        if (lowerName.find("team") != std::string::npos)
            method.tags.push_back("team");
        if (method.isStatic)
            method.tags.push_back("static");
        if (method.isVirtual)
            method.tags.push_back("virtual");

        // Add classification as tag
        method.tags.push_back(ClassificationToString(method.classification));
    }
}

// ============= NEW: SMART DISCOVERY IMPLEMENTATION =============

void Inspector::DiscoverPatterns()
{
    if (!g_InspectorState.methodIndexBuilt)
        BuildGlobalMethodIndex();

    g_InspectorState.discoveredPatterns.clear();

    // Find update loop methods
    {
        InspectorState::DiscoveredPattern pattern;
        pattern.patternName = "Update Loop";
        pattern.methods = FindUpdateLoopMethods();
        pattern.confidence = 0.95f;
        pattern.description = "Methods called every frame as part of Unity's update loop";
        g_InspectorState.discoveredPatterns.push_back(pattern);
    }

    // Find combat methods
    {
        InspectorState::DiscoveredPattern pattern;
        pattern.patternName = "Combat System";
        pattern.methods = FindCombatMethods();
        pattern.confidence = 0.85f;
        pattern.description = "Methods related to damage, health, and combat mechanics";
        g_InspectorState.discoveredPatterns.push_back(pattern);
    }

    // Find network methods
    {
        InspectorState::DiscoveredPattern pattern;
        pattern.patternName = "Network Sync";
        pattern.methods = FindNetworkMethods();
        pattern.confidence = 0.80f;
        pattern.description = "Methods handling network synchronization and RPCs";
        g_InspectorState.discoveredPatterns.push_back(pattern);
    }

    // Find state machine methods
    {
        InspectorState::DiscoveredPattern pattern;
        pattern.patternName = "State Machines";
        pattern.methods = FindStateMachineMethods();
        pattern.confidence = 0.75f;
        pattern.description = "Methods managing state transitions and behavior";
        g_InspectorState.discoveredPatterns.push_back(pattern);
    }
}

std::vector<uintptr_t> Inspector::FindUpdateLoopMethods()
{
    std::vector<uintptr_t> results;

    // Unity update methods
    std::vector<std::string> updateNames = {"Update", "LateUpdate", "FixedUpdate"};

    for (const auto &name : updateNames)
    {
        auto it = g_InspectorState.methodNameIndex.find(name);
        if (it != g_InspectorState.methodNameIndex.end())
        {
            for (const auto &method : it->second)
            {
                results.push_back(method.methodPointer);
            }
        }
    }

    // Also find methods that are called very frequently
    for (const auto &[ptr, metrics] : g_InspectorState.methodCallMetrics)
    {
        if (metrics.callsThisFrame > 10) // Called many times per frame
        {
            if (std::find(results.begin(), results.end(), ptr) == results.end())
                results.push_back(ptr);
        }
    }

    return results;
}

std::vector<uintptr_t> Inspector::FindCombatMethods()
{
    std::vector<uintptr_t> results;

    std::vector<std::string> combatKeywords = {
        "Damage", "Health", "Attack", "Shoot", "Fire", "Hit", "Kill",
        "Death", "Die", "Respawn", "Heal", "TakeDamage", "DealDamage"};

    for (const auto &[name, methods] : g_InspectorState.methodNameIndex)
    {
        std::string lowerName = name;
        std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);

        for (const auto &keyword : combatKeywords)
        {
            std::string lowerKeyword = keyword;
            std::transform(lowerKeyword.begin(), lowerKeyword.end(), lowerKeyword.begin(), ::tolower);

            if (lowerName.find(lowerKeyword) != std::string::npos)
            {
                for (const auto &method : methods)
                {
                    results.push_back(method.methodPointer);
                }
                break;
            }
        }
    }

    return results;
}

std::vector<uintptr_t> Inspector::FindNetworkMethods()
{
    std::vector<uintptr_t> results;

    std::vector<std::string> networkKeywords = {
        "RPC", "Network", "Photon", "Sync", "Serialize", "Deserialize",
        "Send", "Receive", "Packet", "Message", "Client", "Server"};

    for (const auto &[name, methods] : g_InspectorState.methodNameIndex)
    {
        std::string lowerName = name;
        std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);

        for (const auto &keyword : networkKeywords)
        {
            std::string lowerKeyword = keyword;
            std::transform(lowerKeyword.begin(), lowerKeyword.end(), lowerKeyword.begin(), ::tolower);

            if (lowerName.find(lowerKeyword) != std::string::npos)
            {
                for (const auto &method : methods)
                {
                    results.push_back(method.methodPointer);
                }
                break;
            }
        }
    }

    return results;
}

std::vector<uintptr_t> Inspector::FindStateMachineMethods()
{
    std::vector<uintptr_t> results;

    std::vector<std::string> stateKeywords = {
        "State", "Transition", "EnterState", "ExitState", "ChangeState",
        "SetState", "GetState", "FSM", "Machine"};

    for (const auto &[name, methods] : g_InspectorState.methodNameIndex)
    {
        std::string lowerName = name;
        std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);

        for (const auto &keyword : stateKeywords)
        {
            std::string lowerKeyword = keyword;
            std::transform(lowerKeyword.begin(), lowerKeyword.end(), lowerKeyword.begin(), ::tolower);

            if (lowerName.find(lowerKeyword) != std::string::npos)
            {
                for (const auto &method : methods)
                {
                    results.push_back(method.methodPointer);
                }
                break;
            }
        }
    }

    return results;
}

std::vector<uintptr_t> Inspector::FindImportantMethods(float minImportance)
{
    std::vector<uintptr_t> results;

    for (const auto &pair : g_InspectorState.enhancedMethodCache)
    {
        if (pair.second.importanceScore >= minImportance)
            results.push_back(pair.first);
    }

    std::sort(results.begin(), results.end(), [](uintptr_t a, uintptr_t b)
              {
        auto itA = g_InspectorState.enhancedMethodCache.find(a);
        auto itB = g_InspectorState.enhancedMethodCache.find(b);
        if (itA != g_InspectorState.enhancedMethodCache.end() &&
            itB != g_InspectorState.enhancedMethodCache.end())
        {
            return itA->second.importanceScore > itB->second.importanceScore;
        }
        return false; });

    return results;
}

float Inspector::CalculateMethodImportance(uintptr_t methodPointer)
{
    float score = 0.0f;

    // Get call metrics
    auto metrics = GetMethodMetrics(methodPointer);

    // High call count = more important
    if (metrics.callCount > 1000)
        score += 0.3f;
    else if (metrics.callCount > 100)
        score += 0.15f;

    // High frequency = more important
    if (metrics.callsThisFrame > 5)
        score += 0.2f;

    // Check classification
    auto classification = ClassifyMethod(methodPointer);
    switch (classification)
    {
    case MethodClassification::Update:
    case MethodClassification::LateUpdate:
    case MethodClassification::FixedUpdate:
        score += 0.4f;
        break;
    case MethodClassification::Combat:
    case MethodClassification::Damage:
    case MethodClassification::Health:
        score += 0.25f;
        break;
    case MethodClassification::Movement:
        score += 0.2f;
        break;
    case MethodClassification::Network:
        score += 0.2f;
        break;
    default:
        score += 0.05f;
    }

    // Virtual methods often important for polymorphism
    auto it = g_InspectorState.enhancedMethodCache.find(methodPointer);
    if (it != g_InspectorState.enhancedMethodCache.end())
    {
        if (it->second.isVirtual)
            score += 0.1f;
        if (!it->second.isStatic)
            score += 0.05f;
    }

    return (std::min)(1.0f, score);
}

// ============= NEW: HOOK GROUPS IMPLEMENTATION =============

void Inspector::CreateHookGroup(const std::string &name, const std::vector<uintptr_t> &methods)
{
    InspectorState::HookGroup group;
    group.name = name;
    group.methodPointers = methods;
    group.enabled = false;

    g_InspectorState.hookGroups.push_back(group);
}

bool Inspector::EnableHookGroup(const std::string &name)
{
    for (auto &group : g_InspectorState.hookGroups)
    {
        if (group.name == name)
        {
            for (uintptr_t ptr : group.methodPointers)
            {
                // Find and enable hook for this method
                for (auto &hook : g_InspectorState.activeHooks)
                {
                    if (hook.methodPointer == ptr)
                    {
                        HookMethod(hook);
                        break;
                    }
                }
            }
            group.enabled = true;
            return true;
        }
    }
    return false;
}

bool Inspector::DisableHookGroup(const std::string &name)
{
    for (auto &group : g_InspectorState.hookGroups)
    {
        if (group.name == name)
        {
            for (uintptr_t ptr : group.methodPointers)
            {
                for (auto &hook : g_InspectorState.activeHooks)
                {
                    if (hook.methodPointer == ptr)
                    {
                        UnhookMethod(hook);
                        break;
                    }
                }
            }
            group.enabled = false;
            return true;
        }
    }
    return false;
}

bool Inspector::SetGroupReturnValue(const std::string &name, const std::string &value)
{
    for (auto &group : g_InspectorState.hookGroups)
    {
        if (group.name == name)
        {
            group.returnValueOverride = value;

            for (uintptr_t ptr : group.methodPointers)
            {
                for (auto &hook : g_InspectorState.activeHooks)
                {
                    if (hook.methodPointer == ptr)
                    {
                        hook.returnValueOverride = value;
                        UpdateHookValue(hook);
                        break;
                    }
                }
            }
            return true;
        }
    }
    return false;
}

std::vector<std::string> Inspector::GetHookGroupNames()
{
    std::vector<std::string> names;
    for (const auto &group : g_InspectorState.hookGroups)
    {
        names.push_back(group.name);
    }
    return names;
}

void Inspector::RemoveHookGroup(const std::string &name)
{
    g_InspectorState.hookGroups.erase(
        std::remove_if(g_InspectorState.hookGroups.begin(),
                       g_InspectorState.hookGroups.end(),
                       [&name](const InspectorState::HookGroup &g)
                       { return g.name == name; }),
        g_InspectorState.hookGroups.end());
}

// ============= NEW: PERFORMANCE MONITORING IMPLEMENTATION =============

void Inspector::UpdatePerformanceStats()
{
    std::lock_guard<std::mutex> lock(g_InspectorState.callRecordMutex);

    auto now = std::chrono::high_resolution_clock::now();

    if (g_LastFrameTime.time_since_epoch().count() > 0)
    {
        auto frameTime = std::chrono::duration<double, std::milli>(now - g_LastFrameTime).count();
        g_InspectorState.perfStats.avgFrameTime =
            g_InspectorState.perfStats.avgFrameTime * 0.9 + frameTime * 0.1;
    }
    g_LastFrameTime = now;

    // Find top slow methods
    std::vector<std::pair<uintptr_t, double>> methodTimes;
    for (const auto &[ptr, metrics] : g_InspectorState.methodCallMetrics)
    {
        if (metrics.callCount > 10)
        {
            methodTimes.push_back({ptr, metrics.avgTimeMs});
        }
    }

    std::sort(methodTimes.begin(), methodTimes.end(),
              [](const auto &a, const auto &b)
              { return a.second > b.second; });

    g_InspectorState.perfStats.topSlowMethods.clear();
    for (size_t i = 0; i < (std::min)(size_t(20), methodTimes.size()); i++)
    {
        g_InspectorState.perfStats.topSlowMethods.push_back(methodTimes[i]);
    }
}

std::vector<std::pair<uintptr_t, double>> Inspector::GetTopSlowMethods(int count)
{
    return g_InspectorState.perfStats.topSlowMethods;
}

double Inspector::GetMethodAverageTime(uintptr_t methodPointer)
{
    auto metrics = GetMethodMetrics(methodPointer);
    return metrics.avgTimeMs;
}

uint64_t Inspector::GetMethodCallCount(uintptr_t methodPointer)
{
    auto metrics = GetMethodMetrics(methodPointer);
    return metrics.callCount.load();
}

double Inspector::GetTotalHookOverhead()
{
    return g_InspectorState.perfStats.totalHookOverheadMs;
}

// ============= NEW: UTILITY FUNCTIONS IMPLEMENTATION =============

bool Inspector::IsValidObject(uintptr_t address)
{
    if (address == 0 || address < 0x10000)
        return false;

    // Try to read the object's class pointer
    uintptr_t classPtr = *(uintptr_t *)address;
    if (classPtr == 0 || classPtr < 0x10000)
        return false;

    // Try to read class name
    const char *className = *(const char **)(classPtr + offsetof(Unity::il2cppClass, m_pName));
    if (className == nullptr)
        return false;

    // Check if string is readable
    volatile char c = className[0];
    (void)c;

    return true;
}

uintptr_t Inspector::GetObjectClass(uintptr_t address)
{
    if (!IsValidObject(address))
        return 0;

    __try
    {
        return *(uintptr_t *)address;
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        return 0;
    }
}

std::string Inspector::GetObjectClassName(uintptr_t address)
{
    uintptr_t classPtr = GetObjectClass(address);
    if (classPtr == 0)
        return "Unknown";

    
        const char *name = *(const char **)(classPtr + offsetof(Unity::il2cppClass, m_pName));
        const char *ns = *(const char **)(classPtr + offsetof(Unity::il2cppClass, m_pNamespace));

        if (ns && ns[0])
            return std::string(ns) + "." + std::string(name ? name : "Unknown");
        else
            return name ? name : "Unknown";

}

std::vector<uintptr_t> Inspector::FindAllInstances(const char *className)
{
    std::vector<uintptr_t> results;

    // Force a scan first
    ScanForObjects(true);

    std::lock_guard<std::mutex> lock(g_InspectorState.objectRegistryMutex);

    auto it = g_InspectorState.objectsByClass.find(className);
    if (it != g_InspectorState.objectsByClass.end())
    {
        for (size_t idx : it->second)
        {
            const auto &obj = g_InspectorState.registeredObjects[idx];
            if (obj.isAlive)
                results.push_back(obj.address);
        }
    }

    return results;
}

size_t Inspector::GetInstanceCount(const char *className)
{
    std::lock_guard<std::mutex> lock(g_InspectorState.objectRegistryMutex);

    auto it = g_InspectorState.objectsByClass.find(className);
    if (it != g_InspectorState.objectsByClass.end())
    {
        size_t count = 0;
        for (size_t idx : it->second)
        {
            if (g_InspectorState.registeredObjects[idx].isAlive)
                count++;
        }
        return count;
    }

    return 0;
}

void Inspector::ForceGarbageCollection()
{
    // IL2CPP doesn't expose GC.Collect directly in the same way
    // This would require finding and calling the GC collect function
}

// ============= NEW: EXPORT/IMPORT IMPLEMENTATION =============

std::string Inspector::ExportMethodDatabase()
{
    std::stringstream ss;

    ss << "// IL2CPP Method Database Export\n";
    ss << "// Generated: " << __TIMESTAMP__ << "\n\n";

    for (const auto &[ptr, method] : g_InspectorState.enhancedMethodCache)
    {
        ss << "Method: " << method.name << "\n";
        ss << "  Signature: " << method.GetSignature() << "\n";
        ss << "  Pointer: 0x" << std::hex << std::uppercase << ptr << std::dec << "\n";
        ss << "  RVA: 0x" << std::hex << std::uppercase << method.rva << std::dec << "\n";
        ss << "  Classification: " << ClassificationToString(method.classification) << "\n";
        ss << "  Importance: " << method.importanceScore << "\n";
        ss << "  Tags: ";
        for (size_t i = 0; i < method.tags.size(); i++)
        {
            if (i > 0)
                ss << ", ";
            ss << method.tags[i];
        }
        ss << "\n\n";
    }

    return ss.str();
}

std::string Inspector::ExportObjectRegistry()
{
    std::stringstream ss;

    ss << "// Live Object Registry Export\n";
    ss << "// Generated: " << __TIMESTAMP__ << "\n\n";

    for (const auto &obj : g_InspectorState.registeredObjects)
    {
        if (!obj.isAlive)
            continue;

        ss << "Object: " << obj.displayName << "\n";
        ss << "  Class: " << obj.className << "\n";
        ss << "  Address: 0x" << std::hex << std::uppercase << obj.address << std::dec << "\n";
        ss << "  Total Calls: " << obj.totalMethodCalls << "\n";

        if (obj.hasTransform)
        {
            ss << "  Position: (" << obj.posX << ", " << obj.posY << ", " << obj.posZ << ")\n";
        }

        if (!obj.methodCallCounts.empty())
        {
            ss << "  Method Calls:\n";
            for (const auto &[methodName, count] : obj.methodCallCounts)
            {
                ss << "    " << methodName << ": " << count << "\n";
            }
        }
        ss << "\n";
    }

    return ss.str();
}

std::string Inspector::ExportCallMetrics()
{
    std::stringstream ss;

    ss << "// Method Call Metrics Export\n";
    ss << "// Generated: " << __TIMESTAMP__ << "\n\n";

    // Header
    ss << std::left << std::setw(40) << "Method"
       << std::right << std::setw(12) << "Calls"
       << std::setw(12) << "Avg(ms)"
       << std::setw(12) << "Min(ms)"
       << std::setw(12) << "Max(ms)"
       << std::setw(12) << "Frame\n";
    ss << std::string(100, '-') << "\n";

    // Sort by call count
    std::vector<std::pair<uintptr_t, CallMetrics>> sortedMetrics;
    for (const auto &[ptr, metrics] : g_InspectorState.methodCallMetrics)
    {
        sortedMetrics.push_back(std::make_pair(ptr, metrics));
    }

    std::sort(sortedMetrics.begin(), sortedMetrics.end(),
              [](const auto &a, const auto &b)
              {
                  return a.second.callCount > b.second.callCount;
              });

    for (const auto &[ptr, metrics] : sortedMetrics)
    {
        std::string methodName = FormatPointer(ptr);

        auto it = g_InspectorState.enhancedMethodCache.find(ptr);
        if (it != g_InspectorState.enhancedMethodCache.end())
        {
            methodName = it->second.name;
            if (methodName.length() > 38)
                methodName = methodName.substr(0, 35) + "...";
        }

        ss << std::left << std::setw(40) << methodName
           << std::right << std::setw(12) << metrics.callCount.load()
           << std::setw(12) << std::fixed << std::setprecision(4) << metrics.avgTimeMs
           << std::setw(12) << metrics.minTimeMs
           << std::setw(12) << metrics.maxTimeMs
           << std::setw(12) << metrics.callsThisFrame
           << "\n";
    }

    return ss.str();
}

bool Inspector::ImportMethodDatabase(const std::string &data)
{
    // Parse and import method database
    // This would restore saved method information
    return true;
}

// ============= NEW: INITIALIZATION/SHUTDOWN =============

void Inspector::InitializeEnhancedFeatures()
{
    printf("[Inspector] Initializing enhanced features...\n");

    // Start method index build in background thread
    std::thread([]()
                {
        BuildGlobalMethodIndex();
        ClassifyMethods();
        AutoTagMethods();
        DiscoverPatterns();
        printf("[Inspector] Method indexing complete!\n"); })
        .detach();

    g_LastFrameTime = std::chrono::high_resolution_clock::now();

    printf("[Inspector] Enhanced features initialized\n");
}

void Inspector::ShutdownEnhancedFeatures()
{
    printf("[Inspector] Shutting down enhanced features...\n");

    g_InspectorState.callTrackingEnabled = false;
    g_InspectorState.autoScanEnabled = false;

    // Clear all data
    g_InspectorState.methodNameIndex.clear();
    g_InspectorState.enhancedMethodCache.clear();
    g_InspectorState.registeredObjects.clear();
    g_InspectorState.recentCallRecords.clear();
    g_InspectorState.methodCallMetrics.clear();
    g_InspectorState.callGraph.clear();

    printf("[Inspector] Enhanced features shut down\n");
}

void Inspector::OnFrameUpdate()
{
    static auto lastFrameTime = std::chrono::high_resolution_clock::now();
    auto now = std::chrono::high_resolution_clock::now();
    float deltaTime = std::chrono::duration<float>(now - lastFrameTime).count();
    lastFrameTime = now;

    // Update frame call counts
    UpdateFrameCallCounts();

    // Auto-scan for objects
    if (g_InspectorState.autoScanEnabled)
    {
        g_InspectorState.lastScanTime += deltaTime;
        if (g_InspectorState.lastScanTime >= g_InspectorState.scanInterval)
        {
            ScanForObjects(false);
            g_InspectorState.lastScanTime = 0;
        }
    }

    // Update performance stats
    UpdatePerformanceStats();

    // Build call graph periodically
    if (g_InspectorState.callGraphEnabled && (g_FrameCounter % 60 == 0))
    {
        BuildCallGraph();
    }

    // Auto-discover patterns periodically
    if (g_InspectorState.autoDiscoverEnabled && (g_FrameCounter % 300 == 0))
    {
        DiscoverPatterns();
    }
}

// ============= HELPER FUNCTIONS =============

static void ScanManagedHeap()
{
    // This is a simplified implementation
    // Real implementation would walk the managed heap using IL2CPP internals

    // For each known class, try to find instances
    // This would require access to IL2CPP's GC and heap walking

    // Placeholder: Register some objects from known SDK functions
    // In practice, this would be integrated with the game's object management
}

static bool IsReadableMemory(uintptr_t address, size_t size)
{
    if (address == 0 || address < 0x10000)
        return false;

    __try
    {
        for (size_t i = 0; i < size; i += 4096)
        {
            volatile char c = *(char *)(address + i);
            (void)c;
        }
        return true;
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        return false;
    }
}

static std::string WStringToString(const wchar_t *wstr)
{
    if (!wstr)
        return "";

    int len = WideCharToMultiByte(CP_UTF8, 0, wstr, -1, nullptr, 0, nullptr, nullptr);
    if (len <= 0)
        return "";

    std::string result(len - 1, '\0');
    WideCharToMultiByte(CP_UTF8, 0, wstr, -1, &result[0], len, nullptr, nullptr);
    return result;
}

std::string InspectorMethodInfo::GetSignature() const
{
    std::stringstream ss;
    ss << returnType << " " << name << "(";
    for (size_t i = 0; i < parameterTypes.size(); i++)
    {
        if (i > 0)
            ss << ", ";
        ss << parameterTypes[i];
        if (i < parameterNames.size() && !parameterNames[i].empty())
        {
            ss << " " << parameterNames[i];
        }
    }
    ss << ")";
    return ss.str();
}

std::string InspectorMethodInfo::GetModifiers() const
{
    std::stringstream ss;
    if (isStatic)
        ss << "static ";
    if (isVirtual && !isAbstract)
        ss << "virtual ";
    if (isAbstract)
        ss << "abstract ";
    return ss.str();
}

// Helper function to convert string to lowercase
static void ToLower(std::string &str)
{
    for (char &c : str)
    {
        c = static_cast<char>(::tolower(static_cast<unsigned char>(c)));
    }
}

// ============= Inspector Implementation =============
std::vector<std::string> Inspector::GetAllAssemblies()
{
    std::vector<std::string> result;

    size_t assemblyCount = 0;
    Unity::il2cppAssembly **assemblies = IL2CPP::Domain::GetAssemblies(&assemblyCount);

    if (!assemblies || assemblyCount == 0)
        return result;

    for (size_t i = 0; i < assemblyCount; i++)
    {
        if (assemblies[i] && assemblies[i]->m_pImage)
        {
            const char *name = assemblies[i]->m_pImage->m_pNameNoExt;
            if (name && name[0])
            {
                result.push_back(name);
            }
        }
    }

    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::string> Inspector::GetClassesInAssembly(const char *assemblyName)
{
    std::vector<std::string> result;

    if (!assemblyName || !*assemblyName)
        return result;

    size_t assemblyCount = 0;
    Unity::il2cppAssembly **assemblies = IL2CPP::Domain::GetAssemblies(&assemblyCount);

    if (!assemblies || assemblyCount == 0)
        return result;

    for (size_t i = 0; i < assemblyCount; i++)
    {
        Unity::il2cppAssembly *assembly = assemblies[i];
        if (!assembly || !assembly->m_pImage)
            continue;

        const char *name = assembly->m_pImage->m_pNameNoExt;
        if (!name || strcmp(name, assemblyName) != 0)
            continue;

        Unity::il2cppImage *image = assembly->m_pImage;
        size_t classCount = reinterpret_cast<size_t(IL2CPP_CALLING_CONVENTION)(void *)>(IL2CPP::Data.Functions.m_pImageGetClassCount)(image);

        for (size_t j = 0; j < classCount; j++)
        {
            Unity::il2cppClass *klass = reinterpret_cast<Unity::il2cppClass *(IL2CPP_CALLING_CONVENTION)(void *, size_t)>(IL2CPP::Data.Functions.m_pImageGetClass)(image, j);

            if (!klass || !klass->m_pName)
                continue;

            if (klass->m_pNamespace && klass->m_pNamespace[0])
            {
                result.push_back(std::string(klass->m_pNamespace) + "." + klass->m_pName);
            }
            else
            {
                result.push_back(klass->m_pName);
            }
        }
        break;
    }

    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::string> Inspector::GetAllClasses()
{
    std::vector<std::string> result;

    size_t assemblyCount = 0;
    Unity::il2cppAssembly **assemblies = IL2CPP::Domain::GetAssemblies(&assemblyCount);

    if (!assemblies || assemblyCount == 0)
        return result;

    for (size_t i = 0; i < assemblyCount; i++)
    {
        Unity::il2cppAssembly *assembly = assemblies[i];
        if (!assembly || !assembly->m_pImage)
            continue;

        Unity::il2cppImage *image = assembly->m_pImage;
        size_t classCount = reinterpret_cast<size_t(IL2CPP_CALLING_CONVENTION)(void *)>(IL2CPP::Data.Functions.m_pImageGetClassCount)(image);

        for (size_t j = 0; j < classCount; j++)
        {
            Unity::il2cppClass *klass = reinterpret_cast<Unity::il2cppClass *(IL2CPP_CALLING_CONVENTION)(void *, size_t)>(IL2CPP::Data.Functions.m_pImageGetClass)(image, j);

            if (!klass || !klass->m_pName)
                continue;

            if (klass->m_pNamespace && klass->m_pNamespace[0])
            {
                result.push_back(std::string(klass->m_pNamespace) + "." + klass->m_pName);
            }
            else
            {
                result.push_back(klass->m_pName);
            }
        }
    }

    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::string> Inspector::SearchClasses(const char *searchTerm, bool caseSensitive)
{
    std::vector<std::string> result;

    if (!searchTerm || !*searchTerm)
        return GetAllClasses();

    std::string search = searchTerm;
    if (!caseSensitive)
    {
        ToLower(search);
    }

    auto allClasses = GetAllClasses();
    for (const auto &className : allClasses)
    {
        std::string compareName = className;
        if (!caseSensitive)
        {
            ToLower(compareName);
        }

        if (compareName.find(search) != std::string::npos)
        {
            result.push_back(className);
        }
    }

    return result;
}

std::vector<std::string> Inspector::GetClassesInNamespace(const char *namespaceName)
{
    std::vector<std::string> result;
    auto allClasses = GetAllClasses();

    for (const auto &className : allClasses)
    {
        size_t lastDot = className.find_last_of('.');
        if (lastDot != std::string::npos)
        {
            std::string ns = className.substr(0, lastDot);
            if (strcmp(ns.c_str(), namespaceName) == 0)
            {
                result.push_back(className);
            }
        }
        else if (!namespaceName || !*namespaceName)
        {
            result.push_back(className);
        }
    }

    return result;
}

std::vector<std::string> Inspector::GetAllNamespaces()
{
    std::vector<std::string> result;
    std::set<std::string> uniqueNamespaces;

    auto allClasses = GetAllClasses();
    for (const auto &className : allClasses)
    {
        size_t lastDot = className.find_last_of('.');
        if (lastDot != std::string::npos)
        {
            uniqueNamespaces.insert(className.substr(0, lastDot));
        }
    }

    result.assign(uniqueNamespaces.begin(), uniqueNamespaces.end());
    return result;
}

bool Inspector::GetClassInfoA(const char *fullClassName, ClassInfo &outInfo)
{
    if (!fullClassName || !*fullClassName)
        return false;

    Unity::il2cppClass *klass = IL2CPP::Class::Find(fullClassName);
    if (!klass)
        return false;

    outInfo = ClassInfo();
    outInfo.classPointer = reinterpret_cast<uintptr_t>(klass);
    outInfo.fullName = fullClassName;
    outInfo.name = klass->m_pName ? klass->m_pName : "";
    outInfo.namespaceName = klass->m_pNamespace ? klass->m_pNamespace : "";

    // Parent class
    if (klass->m_pParentClass && klass->m_pParentClass->m_pName)
    {
        if (klass->m_pParentClass->m_pNamespace && klass->m_pParentClass->m_pNamespace[0])
        {
            outInfo.parentClass = std::string(klass->m_pParentClass->m_pNamespace) + "." + klass->m_pParentClass->m_pName;
        }
        else
        {
            outInfo.parentClass = klass->m_pParentClass->m_pName;
        }
    }

    // Get fields
    outInfo.fields = FieldFinder::GetAllFields(fullClassName);

    // Get methods
    outInfo.methods = Inspector::GetClassMethods(fullClassName);

    return true;
}

std::vector<FieldInfo> Inspector::GetClassFields(const char *fullClassName)
{
    return FieldFinder::GetAllFields(fullClassName);
}

std::vector<InspectorMethodInfo> Inspector::GetClassMethods(const char *fullClassName)
{
    std::vector<InspectorMethodInfo> result;

    Unity::il2cppClass *klass = IL2CPP::Class::Find(fullClassName);
    if (!klass)
        return result;

    void *iterator = nullptr;
    while (true)
    {
        Unity::il2cppMethodInfo *method = IL2CPP::Class::GetMethods(klass, &iterator);
        if (!method)
            break;

        if (!method->m_pName)
            continue;

        InspectorMethodInfo info;
        info.name = method->m_pName;
        info.methodPointer = reinterpret_cast<uintptr_t>(method->m_pMethodPointer);
        info.flags = method->m_uFlags;
        info.argsCount = method->m_uArgsCount;
        info.isStatic = (method->m_uFlags & 0x0010) != 0;
        info.isVirtual = (method->m_uFlags & 0x0100) != 0;
        info.isAbstract = (method->m_uFlags & 0x0200) != 0;

        // Calculate RVA
        static uintptr_t gameAssemblyBase = (uintptr_t)GetModuleHandleA("Project.dll");
        if (info.methodPointer && gameAssemblyBase)
        {
            info.rva = info.methodPointer - gameAssemblyBase;
        }

        // Return type
        if (method->m_pReturnType)
        {
            info.returnType = GetTypeName(method->m_pReturnType);
        }
        else
        {
            info.returnType = "void";
        }

        // Parameters
        if (method->m_uArgsCount > 0 && method->m_pParameters)
        {
            for (unsigned char i = 0; i < method->m_uArgsCount; i++)
            {
                if (method->m_pParameters[i])
                {
                    info.parameterTypes.push_back(GetTypeName(method->m_pParameters[i]));

                    // Try to get parameter name
                    const char *paramName = nullptr;
                    if (IL2CPP::Data.Functions.m_pMethodGetParamName)
                    {
                        paramName = reinterpret_cast<const char *(IL2CPP_CALLING_CONVENTION)(Unity::il2cppMethodInfo *, unsigned int)>(IL2CPP::Data.Functions.m_pMethodGetParamName)(method, i);
                    }

                    if (paramName && paramName[0])
                    {
                        info.parameterNames.push_back(paramName);
                    }
                    else
                    {
                        char genericName[16];
                        snprintf(genericName, sizeof(genericName), "arg%d", i);
                        info.parameterNames.push_back(genericName);
                    }
                }
            }
        }

        result.push_back(info);
    }

    // Sort by name
    std::sort(result.begin(), result.end(), [](const InspectorMethodInfo &a, const InspectorMethodInfo &b)
              { return a.name < b.name; });

    return result;
}

std::vector<InspectorMethodInfo> Inspector::FindMethodsByName(const char *className, const char *methodName)
{
    std::vector<InspectorMethodInfo> result;

    auto methods = GetClassMethods(className);
    for (const auto &method : methods)
    {
        if (strcmp(method.name.c_str(), methodName) == 0)
        {
            result.push_back(method);
        }
    }

    return result;
}

std::vector<InspectorMethodInfo> Inspector::SearchAllMethods(const char *searchTerm, bool caseSensitive)
{
    std::vector<InspectorMethodInfo> result;

    if (!searchTerm || !*searchTerm)
        return result;

    std::string search = searchTerm;
    if (!caseSensitive)
    {
        ToLower(search);
    }

    auto allClasses = GetAllClasses();
    for (const auto &className : allClasses)
    {
        auto methods = GetClassMethods(className.c_str());
        for (auto &method : methods)
        {
            std::string methodName = method.name;
            if (!caseSensitive)
            {
                ToLower(methodName);
            }

            if (methodName.find(search) != std::string::npos)
            {
                // Add class name to method for context
                method.name = className + "::" + method.name;
                result.push_back(method);
            }
        }
    }

    return result;
}

InspectorMethodInfo Inspector::GetMethodInfo(const char *className, const char *methodName, int argsCount)
{
    InspectorMethodInfo result;

    auto methods = FindMethodsByName(className, methodName);
    for (const auto &method : methods)
    {
        if (argsCount == -1 || method.argsCount == argsCount)
        {
            return method;
        }
    }

    if (!methods.empty())
    {
        return methods[0];
    }

    return result;
}

uintptr_t Inspector::FindMethodPointer(const char *className, const char *methodName, int argsCount)
{
    auto info = GetMethodInfo(className, methodName, argsCount);
    return info.methodPointer;
}

std::string Inspector::FormatPointer(uintptr_t ptr)
{
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "0x%llX", (unsigned long long)ptr);
    return std::string(buffer);
}

std::string Inspector::GetTypeName(Unity::il2cppType *type)
{
    if (!type)
        return "void";

    // Use the dumper function
    return IL2CPP::Dumper2::GetTypeName(type);
}

// Stub implementations for unimplemented functions
std::vector<PropertyInfo> Inspector::GetClassProperties(const char *fullClassName)
{
    std::vector<PropertyInfo> result;
    return result;
}

std::string Inspector::GetClassHierarchy(const char *fullClassName)
{
    return "";
}

bool Inspector::InspectObject(void *objectPtr, const char *className, ClassInfo &outInfo)
{
    return GetClassInfoA(className, outInfo);
}

std::string Inspector::GetObjectFieldValue(void *objectPtr, const char *className, const char *fieldName)
{
    return "";
}

bool Inspector::SetObjectFieldValue(void *objectPtr, const char *className, const char *fieldName, const std::string &value)
{
    return false;
}