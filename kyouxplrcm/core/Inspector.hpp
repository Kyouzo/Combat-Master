#pragma once
#include <string>
#include <vector>
#include <functional>
#include <set>
#include <cstdint>
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <map>
#include <unordered_map>
#include <chrono>
#include <mutex>
#include <atomic>

// Forward declare Unity namespace and types
namespace Unity
{
    struct il2cppType;
    struct il2cppMethodInfo;
}

// Include FieldInfo from FieldFinder
#include "FieldFinder.hpp"

// ============= ORIGINAL STRUCTURES (MUST BE PRESENT) =============

// Original InspectorMethodInfo structure
struct InspectorMethodInfo
{
    std::string name;
    std::string returnType;
    std::vector<std::string> parameterTypes;
    std::vector<std::string> parameterNames;
    uintptr_t methodPointer;
    uintptr_t rva;
    int flags;
    int argsCount;
    bool isStatic;
    bool isVirtual;
    bool isAbstract;

    std::string GetSignature() const;
    std::string GetModifiers() const;
};

// Original PropertyInfo structure
struct PropertyInfo
{
    std::string name;
    std::string type;
    bool hasGetter;
    bool hasSetter;
    uintptr_t getterPointer;
    uintptr_t setterPointer;
};

// Original ClassInfo structure
struct ClassInfo
{
    std::string fullName;
    std::string namespaceName;
    std::string name;
    std::string parentClass;
    uintptr_t classPointer;
    size_t typeDefIndex;
    int flags;
    bool isValueType;
    bool isEnum;
    bool isAbstract;
    bool isSealed;
    bool isInterface;

    std::vector<FieldInfo> fields;
    std::vector<InspectorMethodInfo> methods;
    std::vector<PropertyInfo> properties;
    std::vector<std::string> interfaces;
};

// Original MethodHookInfo structure
struct MethodHookInfo
{
    std::string className;
    std::string methodName;
    std::string returnType;
    uintptr_t methodPointer;
    uintptr_t rva;
    bool isHooked;
    bool isStatic;
    int argsCount;
    std::vector<std::string> parameterTypes;

    // Hook settings
    bool modifyReturnValue;
    bool modifyParameters;

    // Return value override
    std::string returnValueOverride;

    // Parameter overrides
    std::vector<std::string> parameterOverrides;

    MethodHookInfo() : methodPointer(0), rva(0), isHooked(false),
                       isStatic(false), argsCount(0), modifyReturnValue(false),
                       modifyParameters(false) {}
};

// ============= CALL TRACKING STRUCTURES =============
struct CallMetrics
{
    std::atomic<uint64_t> callCount{0};
    std::atomic<uint64_t> totalCycles{0};
    std::chrono::high_resolution_clock::time_point lastCallTime;
    std::chrono::high_resolution_clock::time_point firstCallTime;
    double avgTimeMs{0.0};
    double minTimeMs{999999.0};
    double maxTimeMs{0.0};
    uint64_t callsThisFrame{0};
    uint64_t lastFrameCallCount{0};

    // Thread-local call counts
    std::unordered_map<uint32_t, uint64_t> threadCallCounts;

    CallMetrics()
    {
        auto now = std::chrono::high_resolution_clock::now();
        lastCallTime = now;
        firstCallTime = now;
    }
    
    // Copy constructor - manually copy atomics
    CallMetrics(const CallMetrics& other)
        : callCount(other.callCount.load())
        , totalCycles(other.totalCycles.load())
        , lastCallTime(other.lastCallTime)
        , firstCallTime(other.firstCallTime)
        , avgTimeMs(other.avgTimeMs)
        , minTimeMs(other.minTimeMs)
        , maxTimeMs(other.maxTimeMs)
        , callsThisFrame(other.callsThisFrame)
        , lastFrameCallCount(other.lastFrameCallCount)
        , threadCallCounts(other.threadCallCounts)
    {}
    
    // Assignment operator - manually copy atomics
    CallMetrics& operator=(const CallMetrics& other)
    {
        if (this != &other)
        {
            callCount.store(other.callCount.load());
            totalCycles.store(other.totalCycles.load());
            lastCallTime = other.lastCallTime;
            firstCallTime = other.firstCallTime;
            avgTimeMs = other.avgTimeMs;
            minTimeMs = other.minTimeMs;
            maxTimeMs = other.maxTimeMs;
            callsThisFrame = other.callsThisFrame;
            lastFrameCallCount = other.lastFrameCallCount;
            threadCallCounts = other.threadCallCounts;
        }
        return *this;
    }
};

struct MethodCallRecord
{
    uint64_t timestamp;
    uintptr_t methodPointer;
    uintptr_t instancePtr;
    std::vector<uint64_t> parameters;
    uint64_t returnValue;
    double executionTimeMs;
    uint32_t threadId;
    bool modifiedReturn;
    bool modifiedParams;
};

enum class MethodClassification
{
    Unknown,
    Update,
    LateUpdate,
    FixedUpdate,
    Awake,
    Start,
    OnEnable,
    OnDisable,
    OnDestroy,
    Movement,
    Combat,
    Damage,
    Health,
    Weapon,
    UI,
    Network,
    Physics,
    Input,
    AI,
    Animation,
    Audio,
    Initialization,
    Cleanup,
    Getter,
    Setter,
    Event,
    Coroutine,
    Utility
};

// ============= ENHANCED METHOD INFO =============
struct EnhancedMethodInfo : public InspectorMethodInfo
{
    // Discovery metadata
    float importanceScore{0.0f};
    std::vector<std::string> tags;
    MethodClassification classification{MethodClassification::Unknown};
    std::vector<uintptr_t> calledMethods;
    std::vector<uintptr_t> callerMethods;
    std::vector<std::string> fieldsAccessed;
    std::vector<std::string> fieldsModified;

    // Behavior analysis
    bool isFrequentlyCalled{false};
    bool isPerformanceCritical{false};
    bool mutatesState{false};
    bool hasSideEffects{false};
    bool isNetworkRelated{false};
    bool isGameLoopRelated{false};

    // Usage patterns
    std::map<uintptr_t, uint64_t> objectCallCounts;

    EnhancedMethodInfo() = default;
    EnhancedMethodInfo(const InspectorMethodInfo &base) : InspectorMethodInfo(base) {}
};

// ============= OBJECT REGISTRY =============
struct RegisteredObject
{
    uintptr_t address;
    std::string className;
    uintptr_t classPointer;
    std::chrono::high_resolution_clock::time_point firstSeen;
    std::chrono::high_resolution_clock::time_point lastSeen;
    std::chrono::high_resolution_clock::time_point destroyTime;
    bool isAlive{true};
    bool isActive{true};
    uint32_t generation{0};
    std::string displayName;

    // Runtime tracking
    std::unordered_map<std::string, uint64_t> methodCallCounts;
    uint64_t totalMethodCalls{0};

    // Relationships
    std::vector<uintptr_t> children;
    uintptr_t parent{0};
    std::vector<uintptr_t> components;

    // Position tracking (if transform available)
    bool hasTransform{false};
    float posX{0}, posY{0}, posZ{0};

    RegisteredObject()
    {
        auto now = std::chrono::high_resolution_clock::now();
        firstSeen = now;
        lastSeen = now;
    }

    bool operator<(const RegisteredObject &other) const
    {
        return totalMethodCalls > other.totalMethodCalls;
    }
};

// ============= GLOBAL METHOD INDEX =============
struct GlobalMethodEntry
{
    std::string name;
    std::string fullSignature;
    std::string className;
    std::string returnType;
    uintptr_t methodPointer;
    uintptr_t rva;
    int argsCount;
    bool isStatic;
    bool isVirtual;
    float popularityScore{0.0f};
    uint64_t globalCallCount{0};
    std::vector<std::string> tags;
    MethodClassification classification{MethodClassification::Unknown};
};

// ============= CALL GRAPH NODE =============
struct CallGraphNode
{
    uintptr_t methodPointer;
    std::string methodName;
    std::vector<uintptr_t> callees;
    std::vector<uintptr_t> callers;
    uint64_t callCount{0};
    double avgTimeMs{0.0};
    int depth{0};
    bool isRoot{false};
    bool isLeaf{false};
};

// ActiveHookData structure for internal hook tracking
struct ActiveHookData
{
    MethodHookInfo info;
    void *originalFunc;
    bool enabled;
};

// ============= INSPECTOR STATE ENHANCEMENTS =============
struct InspectorState
{
    // Class Browser
    char classSearchBuffer[256];
    std::vector<std::string> searchResults;
    std::string selectedClass;
    ClassInfo currentClassInfo;
    bool classInfoLoaded;

    // Assembly filter
    std::vector<std::string> assemblies;
    int selectedAssembly;
    std::string currentAssemblyFilter;

    // Namespace filter
    std::vector<std::string> namespaces;
    int selectedNamespace;
    std::string currentNamespaceFilter;

    // Method Finder
    char methodSearchBuffer[256];
    std::vector<InspectorMethodInfo> methodSearchResults;
    bool searchAllClasses;
    bool caseSensitiveSearch;

    // Object Inspector
    char objectPointerBuffer[32];
    char objectClassBuffer[256];
    void *currentObjectPtr;
    ClassInfo currentObjectInfo;
    bool objectInspected;

    // Method Hooker (original)
    char hookClassSearchBuffer[256];
    char hookMethodSearchBuffer[256];
    std::vector<InspectorMethodInfo> hookableMethods;
    std::vector<MethodHookInfo> activeHooks;
    int selectedHookMethod;
    MethodHookInfo currentHookInfo;
    bool showHookEditor;

    // Field value editor
    char fieldValueBuffer[512];
    std::string selectedField;

    // Export
    std::string exportText;

    // ============= NEW: GLOBAL METHOD SEARCH =============
    char globalMethodSearchBuffer[256];
    std::vector<GlobalMethodEntry> globalMethodResults;
    bool globalSearchIncludeSystem{false};
    bool globalSearchFuzzy{true};
    int selectedGlobalMethod{-1};

    // ============= NEW: LIVE OBJECT REGISTRY =============
    std::vector<RegisteredObject> registeredObjects;
    std::unordered_map<uintptr_t, size_t> objectIndexMap;
    std::mutex objectRegistryMutex;
    bool autoScanEnabled{true};
    float scanInterval{0.5f};
    float lastScanTime{0};
    int selectedObjectIndex{-1};
    char objectFilterBuffer[256];
    std::string objectFilterType;

    // Object grouping
    std::unordered_map<std::string, std::vector<size_t>> objectsByClass;
    int selectedClassGroup{-1};

    // ============= NEW: METHOD CALL TRACKING =============
    std::unordered_map<uintptr_t, CallMetrics> methodCallMetrics;
    std::vector<MethodCallRecord> recentCallRecords;
    std::mutex callRecordMutex;
    size_t maxCallRecords{1000};
    bool callTrackingEnabled{true};
    bool logParameters{false};
    bool logReturnValues{true};

    // ============= NEW: ENHANCED METHOD DATABASE =============
    std::unordered_map<std::string, std::vector<EnhancedMethodInfo>> methodNameIndex;
    std::unordered_map<uintptr_t, EnhancedMethodInfo> enhancedMethodCache;
    std::mutex methodCacheMutex;
    bool methodIndexBuilt{false};
    float indexingProgress{0.0f};

    // ============= NEW: CALL GRAPH =============
    std::unordered_map<uintptr_t, CallGraphNode> callGraph;
    std::vector<uintptr_t> callGraphRoots;
    bool callGraphEnabled{true};
    int maxGraphDepth{5};

    // ============= NEW: METHOD CLASSIFICATION =============
    std::unordered_map<int, std::vector<uintptr_t>> classifiedMethods;

    // ============= NEW: PERFORMANCE MONITORING =============
    struct PerformanceStats
    {
        double totalHookOverheadMs{0.0};
        uint64_t totalHooksExecuted{0};
        double avgFrameTime{0.0};
        std::vector<std::pair<uintptr_t, double>> topSlowMethods;
    } perfStats;

    // ============= NEW: SMART DISCOVERY =============
    struct DiscoveredPattern
    {
        std::string patternName;
        std::vector<uintptr_t> methods;
        float confidence{0.0f};
        std::string description;
    };
    std::vector<DiscoveredPattern> discoveredPatterns;
    bool autoDiscoverEnabled{true};

    // ============= NEW: HOOK GROUPS =============
    struct HookGroup
    {
        std::string name;
        std::vector<uintptr_t> methodPointers;
        bool enabled{false};
        std::string returnValueOverride;
    };
    std::vector<HookGroup> hookGroups;
    int selectedHookGroup{-1};

    InspectorState()
        : classInfoLoaded(false), selectedAssembly(-1), selectedNamespace(-1),
          searchAllClasses(false), caseSensitiveSearch(false),
          currentObjectPtr(nullptr), objectInspected(false),
          selectedHookMethod(-1), showHookEditor(false)
    {
        memset(classSearchBuffer, 0, sizeof(classSearchBuffer));
        memset(methodSearchBuffer, 0, sizeof(methodSearchBuffer));
        memset(objectPointerBuffer, 0, sizeof(objectPointerBuffer));
        memset(objectClassBuffer, 0, sizeof(objectClassBuffer));
        memset(fieldValueBuffer, 0, sizeof(fieldValueBuffer));
        memset(hookClassSearchBuffer, 0, sizeof(hookClassSearchBuffer));
        memset(hookMethodSearchBuffer, 0, sizeof(hookMethodSearchBuffer));
        memset(globalMethodSearchBuffer, 0, sizeof(globalMethodSearchBuffer));
        memset(objectFilterBuffer, 0, sizeof(objectFilterBuffer));
    }
};

extern InspectorState g_InspectorState;
class Inspector
{
public:
    // Original hook methods (unchanged)
    static std::vector<InspectorMethodInfo> FindHookableMethods(const char *className, const char *methodNameFilter = nullptr);
    static bool HookMethod(MethodHookInfo &hookInfo);
    static bool UnhookMethod(MethodHookInfo &hookInfo);
    static void UpdateHookValue(MethodHookInfo &hookInfo);
    static std::string GetMethodReturnTypeString(const InspectorMethodInfo &method);

    // Class Browser
    static std::vector<std::string> GetAllAssemblies();
    static std::vector<std::string> GetClassesInAssembly(const char *assemblyName);
    static std::vector<std::string> GetAllClasses();
    static std::vector<std::string> SearchClasses(const char *searchTerm, bool caseSensitive = false);
    static std::vector<std::string> GetClassesInNamespace(const char *namespaceName);
    static std::vector<std::string> GetAllNamespaces();

    // Class Inspector
    static bool GetClassInfoA(const char *fullClassName, ClassInfo &outInfo);
    static std::vector<FieldInfo> GetClassFields(const char *fullClassName);
    static std::vector<InspectorMethodInfo> GetClassMethods(const char *fullClassName);
    static std::vector<PropertyInfo> GetClassProperties(const char *fullClassName);
    static std::string GetClassHierarchy(const char *fullClassName);

    // Method Finder
    static std::vector<InspectorMethodInfo> FindMethodsByName(const char *className, const char *methodName);
    static std::vector<InspectorMethodInfo> SearchAllMethods(const char *searchTerm, bool caseSensitive = false);
    static InspectorMethodInfo GetMethodInfo(const char *className, const char *methodName, int argsCount = -1);
    static uintptr_t FindMethodPointer(const char *className, const char *methodName, int argsCount = -1);

    // Object Inspector
    static bool InspectObject(void *objectPtr, const char *className, ClassInfo &outInfo);
    static std::string GetObjectFieldValue(void *objectPtr, const char *className, const char *fieldName);
    static bool SetObjectFieldValue(void *objectPtr, const char *className, const char *fieldName, const std::string &value);

    // Utility
    static std::string FormatPointer(uintptr_t ptr);
    static std::string GetTypeName(Unity::il2cppType *type);

    // ============= NEW: GLOBAL METHOD SEARCH =============
    static void BuildGlobalMethodIndex();
    static std::vector<GlobalMethodEntry> SearchGlobalMethods(const char *searchTerm, bool fuzzy = true);
    static std::vector<GlobalMethodEntry> GetMethodsByTag(const std::string &tag);
    static std::vector<GlobalMethodEntry> GetMethodsByClassification(MethodClassification classification);
    static std::vector<GlobalMethodEntry> GetFrequentlyCalledMethods(int topN = 50);
    static EnhancedMethodInfo GetEnhancedMethodInfo(uintptr_t methodPointer);
    static EnhancedMethodInfo GetEnhancedMethodInfo(const char *className, const char *methodName);

    // ============= NEW: LIVE OBJECT REGISTRY =============
    static void ScanForObjects(bool forceFullScan = false);
    static void RegisterObject(uintptr_t address, const char *className);
    static void UnregisterObject(uintptr_t address);
    static void UpdateObjectActivity(uintptr_t address);
    static std::vector<RegisteredObject> GetObjectsByClass(const char *className);
    static std::vector<RegisteredObject> GetAllActiveObjects();
    static RegisteredObject *FindObject(uintptr_t address);
    static void RefreshObjectHierarchy();
    static void UpdateObjectPositions();

    // ============= NEW: METHOD CALL TRACKING =============
    static void RecordMethodCall(uintptr_t methodPointer, uintptr_t instancePtr,
                                 const std::vector<uint64_t> &params, uint64_t returnValue,
                                 double executionTimeMs, bool modifiedReturn, bool modifiedParams);
    static CallMetrics GetMethodMetrics(uintptr_t methodPointer);
    static std::vector<MethodCallRecord> GetRecentCalls(int count = 100);
    static std::vector<MethodCallRecord> GetCallsForMethod(uintptr_t methodPointer, int count = 50);
    static std::vector<MethodCallRecord> GetCallsForObject(uintptr_t objectPtr, int count = 50);
    static void ClearCallHistory();
    static void UpdateFrameCallCounts();

    // ============= NEW: CALL GRAPH =============
    static void BuildCallGraph();
    static void AddCallGraphEdge(uintptr_t caller, uintptr_t callee);
    static std::vector<CallGraphNode> GetCallGraph(const std::string &rootMethod = "");
    static std::vector<CallGraphNode> GetCallers(uintptr_t methodPointer, int maxDepth = 3);
    static std::vector<CallGraphNode> GetCallees(uintptr_t methodPointer, int maxDepth = 3);
    static std::vector<CallGraphNode> FindCallPaths(uintptr_t from, uintptr_t to);
    static void ExportCallGraph(const char *filename);

    // ============= NEW: METHOD CLASSIFICATION =============
    static void ClassifyMethods();
    static MethodClassification ClassifyMethod(uintptr_t methodPointer);
    static MethodClassification ClassifyMethod(const EnhancedMethodInfo &method);
    static std::string ClassificationToString(MethodClassification classification);
    static std::vector<uintptr_t> GetMethodsByType(MethodClassification type);
    static void AutoTagMethods();

    // ============= NEW: SMART DISCOVERY =============
    static void DiscoverPatterns();
    static std::vector<uintptr_t> FindUpdateLoopMethods();
    static std::vector<uintptr_t> FindCombatMethods();
    static std::vector<uintptr_t> FindNetworkMethods();
    static std::vector<uintptr_t> FindStateMachineMethods();
    static std::vector<uintptr_t> FindImportantMethods(float minImportance = 0.5f);
    static float CalculateMethodImportance(uintptr_t methodPointer);

    // ============= NEW: HOOK GROUPS =============
    static void CreateHookGroup(const std::string &name, const std::vector<uintptr_t> &methods);
    static bool EnableHookGroup(const std::string &name);
    static bool DisableHookGroup(const std::string &name);
    static bool SetGroupReturnValue(const std::string &name, const std::string &value);
    static std::vector<std::string> GetHookGroupNames();
    static void RemoveHookGroup(const std::string &name);

    // ============= NEW: PERFORMANCE MONITORING =============
    static void UpdatePerformanceStats();
    static std::vector<std::pair<uintptr_t, double>> GetTopSlowMethods(int count = 20);
    static double GetMethodAverageTime(uintptr_t methodPointer);
    static uint64_t GetMethodCallCount(uintptr_t methodPointer);
    static double GetTotalHookOverhead();

    // ============= NEW: UTILITY FUNCTIONS =============
    static bool IsValidObject(uintptr_t address);
    static uintptr_t GetObjectClass(uintptr_t address);
    static std::string GetObjectClassName(uintptr_t address);
    static std::vector<uintptr_t> FindAllInstances(const char *className);
    static size_t GetInstanceCount(const char *className);
    static void ForceGarbageCollection();

    // ============= NEW: EXPORT/IMPORT =============
    static std::string ExportMethodDatabase();
    static std::string ExportObjectRegistry();
    static std::string ExportCallMetrics();
    static bool ImportMethodDatabase(const std::string &data);

    // ============= NEW: INITIALIZATION =============
    static void InitializeEnhancedFeatures();
    static void ShutdownEnhancedFeatures();
    static void OnFrameUpdate();
};