#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <sstream>
#include <iomanip>
#include "Inspector.hpp"

// Extern declarations for globals defined in Inspector.cpp
extern std::atomic<bool> g_IndexingInProgress;
extern std::atomic<float> g_IndexingProgress;

#ifndef HELPMARKER_DEFINED
#define HELPMARKER_DEFINED
// Helper function for tooltips
inline void HelpMarker(const char* desc)
{
    ImGui::TextDisabled("(?)");
    if (ImGui::IsItemHovered())
    {
        ImGui::BeginTooltip();
        ImGui::PushTextWrapPos(ImGui::GetFontSize() * 35.0f);
        ImGui::TextUnformatted(desc);
        ImGui::PopTextWrapPos();
        ImGui::EndTooltip();
    }
}
#endif

// Forward declaration for tab rendering functions
static void RenderObjectRegistryTab();
static void RenderGlobalMethodSearchTab();
static void RenderCallTrackingTab();
static void RenderCallGraphTab();
static void RenderSmartDiscoveryTab();
static void RenderPerformanceTab();
static void RenderHookGroupsTab();

void inspector()
{
    // Initialize enhanced features on first open
    static bool enhancedFeaturesInitialized = false;
    if (!enhancedFeaturesInitialized)
    {
        Inspector::InitializeEnhancedFeatures();
        enhancedFeaturesInitialized = true;
    }
    
    // Frame update for tracking
    Inspector::OnFrameUpdate();

    // ============= METHOD HOOKER TAB (ORIGINAL) =============
    if (ImGui::BeginTabItem("Method Hooker"))
    {
        ImGui::Spacing();

        // Class input
        ImGui::Text("Class Name:");
        ImGui::PushItemWidth(-1);
        ImGui::InputText("##HookClassInput", g_InspectorState.hookClassSearchBuffer, sizeof(g_InspectorState.hookClassSearchBuffer));
        ImGui::PopItemWidth();

        // Method filter
        ImGui::Text("Method Filter (optional):");
        ImGui::PushItemWidth(-1);
        ImGui::InputText("##HookMethodFilter", g_InspectorState.hookMethodSearchBuffer, sizeof(g_InspectorState.hookMethodSearchBuffer));
        ImGui::PopItemWidth();

        if (ImGui::Button("Find Methods", ImVec2(150, 30)))
        {
            g_InspectorState.hookableMethods = Inspector::FindHookableMethods(
                g_InspectorState.hookClassSearchBuffer,  
                g_InspectorState.hookMethodSearchBuffer);
            g_InspectorState.selectedHookMethod = -1;
        }

        ImGui::SameLine();
        if (ImGui::Button("Clear", ImVec2(80, 30)))
        {
            g_InspectorState.hookClassSearchBuffer[0] = '\0';
            g_InspectorState.hookMethodSearchBuffer[0] = '\0';
            g_InspectorState.hookableMethods.clear();
            g_InspectorState.selectedHookMethod = -1;
        }

        ImGui::Separator();

        // Split view - methods on left, active hooks on right
        ImGui::Columns(2, "hooker_columns", true);

        // Left column - Available methods
        ImGui::Text("Available Methods (%zu):", g_InspectorState.hookableMethods.size());
        ImGui::BeginChild("AvailableMethods", ImVec2(0, 300), true);

        for (size_t i = 0; i < g_InspectorState.hookableMethods.size(); i++)
        {
            const auto &method = g_InspectorState.hookableMethods[i];

            std::string displayName = method.name + " (" + method.returnType + ")";
            if (method.isStatic)
                displayName += " [static]";

            bool isSelected = (g_InspectorState.selectedHookMethod == (int)i);
            if (ImGui::Selectable(displayName.c_str(), isSelected))
            {
                g_InspectorState.selectedHookMethod = (int)i;

                // Prepare hook info
                g_InspectorState.currentHookInfo = MethodHookInfo();
                g_InspectorState.currentHookInfo.className = g_InspectorState.hookClassSearchBuffer;
                g_InspectorState.currentHookInfo.methodName = method.name;
                g_InspectorState.currentHookInfo.returnType = method.returnType;
                g_InspectorState.currentHookInfo.methodPointer = method.methodPointer;
                g_InspectorState.currentHookInfo.rva = method.rva;
                g_InspectorState.currentHookInfo.isStatic = method.isStatic;
                g_InspectorState.currentHookInfo.argsCount = method.argsCount;
                g_InspectorState.currentHookInfo.parameterTypes = method.parameterTypes;

                // Check if already hooked
                for (const auto &hook : g_InspectorState.activeHooks)
                {
                    if (hook.methodPointer == method.methodPointer)
                    {
                        g_InspectorState.currentHookInfo = hook;
                        break;
                    }
                }
            }
            
            // Show tooltip on hover
            if (ImGui::IsItemHovered())
            {
                ImGui::BeginTooltip();
                ImGui::Text("Signature: %s", method.GetSignature().c_str());
                ImGui::Text("RVA: 0x%llX", method.rva);
                ImGui::EndTooltip();
            }
        }

        ImGui::EndChild();

        ImGui::NextColumn();

        // Right column - Active hooks
        ImGui::Text("Active Hooks (%zu):", g_InspectorState.activeHooks.size());
        ImGui::BeginChild("ActiveHooks", ImVec2(0, 150), true);

        for (size_t i = 0; i < g_InspectorState.activeHooks.size(); i++)
        {
            const auto &hook = g_InspectorState.activeHooks[i];

            ImGui::PushID((int)i);

            std::string hookDisplay = hook.className + "::" + hook.methodName;

            // Show hook status with color
            if (hook.isHooked && hook.modifyReturnValue)
                ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "%s", hookDisplay.c_str());
            else if (hook.isHooked)
                ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "%s", hookDisplay.c_str());
            else
                ImGui::Text("%s", hookDisplay.c_str());

            ImGui::SameLine();

            if (ImGui::SmallButton("Unhook"))
            {
                MethodHookInfo unhookInfo = hook;
                Inspector::UnhookMethod(unhookInfo);
                g_InspectorState.activeHooks.erase(g_InspectorState.activeHooks.begin() + i);
                ImGui::PopID();
                break;
            }

            ImGui::PopID();
        }

        ImGui::EndChild();
        ImGui::Columns(1);
        ImGui::Separator();

        // Hook configuration panel
        if (g_InspectorState.selectedHookMethod >= 0 &&
            g_InspectorState.selectedHookMethod < (int)g_InspectorState.hookableMethods.size())
        {
            auto &hookInfo = g_InspectorState.currentHookInfo;

            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.0f, 1.0f, 1.0f, 1.0f));
            ImGui::Text("Hook Configuration: %s::%s", hookInfo.className.c_str(), hookInfo.methodName.c_str());
            ImGui::PopStyleColor();

            ImGui::Text("Return Type: %s", hookInfo.returnType.c_str());
            ImGui::Text("Method Pointer: %s", Inspector::FormatPointer(hookInfo.methodPointer).c_str());
            ImGui::Text("RVA: 0x%llX", hookInfo.rva);
            ImGui::Text("Static: %s", hookInfo.isStatic ? "Yes" : "No");
            ImGui::Text("Arguments: %d", hookInfo.argsCount);
            
            // Show call metrics if available
            auto metrics = Inspector::GetMethodMetrics(hookInfo.methodPointer);
            if (metrics.callCount > 0)
            {
                ImGui::Spacing();
                ImGui::Text("Call Count: %llu", metrics.callCount.load());
                ImGui::Text("Avg Time: %.4f ms", metrics.avgTimeMs);
                ImGui::Text("Calls This Frame: %llu", metrics.callsThisFrame);
            }

            ImGui::Spacing();
            ImGui::Separator();

            // ===== RETURN VALUE MODIFICATION SECTION =====
            ImGui::Checkbox("Modify Return Value", &hookInfo.modifyReturnValue);

            if (hookInfo.modifyReturnValue)
            {
                ImGui::Text("Return Value (%s):", hookInfo.returnType.c_str());
                ImGui::PushItemWidth(300);

                static char returnValueBuffer[256];
                strcpy_s(returnValueBuffer, hookInfo.returnValueOverride.c_str());

                if (ImGui::InputText("##ReturnValueInput", returnValueBuffer, sizeof(returnValueBuffer)))
                {
                    hookInfo.returnValueOverride = returnValueBuffer;
                }
                ImGui::PopItemWidth();

                // Quick set buttons based on type
                ImGui::Text("Quick Set:");
                if (hookInfo.returnType == "bool" || hookInfo.returnType == "System.Boolean")
                {
                    if (ImGui::Button("True"))
                        hookInfo.returnValueOverride = "true";
                    ImGui::SameLine();
                    if (ImGui::Button("False"))
                        hookInfo.returnValueOverride = "false";
                    ImGui::SameLine();
                    if (ImGui::Button("Toggle"))
                        hookInfo.returnValueOverride = (hookInfo.returnValueOverride == "true") ? "false" : "true";
                }
                else if (hookInfo.returnType == "int" || hookInfo.returnType == "System.Int32")
                {
                    if (ImGui::Button("0")) hookInfo.returnValueOverride = "0";
                    ImGui::SameLine();
                    if (ImGui::Button("1")) hookInfo.returnValueOverride = "1";
                    ImGui::SameLine();
                    if (ImGui::Button("100")) hookInfo.returnValueOverride = "100";
                    ImGui::SameLine();
                    if (ImGui::Button("-1")) hookInfo.returnValueOverride = "-1";
                    ImGui::SameLine();
                    if (ImGui::Button("999999")) hookInfo.returnValueOverride = "999999";
                }
                else if (hookInfo.returnType == "float" || hookInfo.returnType == "System.Single")
                {
                    if (ImGui::Button("0.0")) hookInfo.returnValueOverride = "0.0";
                    ImGui::SameLine();
                    if (ImGui::Button("1.0")) hookInfo.returnValueOverride = "1.0";
                    ImGui::SameLine();
                    if (ImGui::Button("100.0")) hookInfo.returnValueOverride = "100.0";
                    ImGui::SameLine();
                    if (ImGui::Button("3.14159")) hookInfo.returnValueOverride = "3.14159";
                }
                else if (hookInfo.returnType == "long" || hookInfo.returnType == "System.Int64")
                {
                    if (ImGui::Button("0")) hookInfo.returnValueOverride = "0";
                    ImGui::SameLine();
                    if (ImGui::Button("9999999999")) hookInfo.returnValueOverride = "9999999999";
                }
                else if (hookInfo.returnType == "double" || hookInfo.returnType == "System.Double")
                {
                    if (ImGui::Button("0.0")) hookInfo.returnValueOverride = "0.0";
                    ImGui::SameLine();
                    if (ImGui::Button("1.0")) hookInfo.returnValueOverride = "1.0";
                }
                else if (hookInfo.returnType == "void")
                {
                    ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.0f, 1.0f), "Cannot modify void return type");
                }
            }

            ImGui::Spacing();
            ImGui::Separator();

            // ===== APPLY BUTTON =====
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.0f, 0.6f, 0.0f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.0f, 0.8f, 0.0f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.0f, 0.4f, 0.0f, 1.0f));

            if (ImGui::Button("APPLY HOOK SETTINGS", ImVec2(200, 35)))
            {
                hookInfo.isHooked = true;

                if (Inspector::HookMethod(hookInfo))
                {
                    Inspector::UpdateHookValue(hookInfo);

                    bool found = false;
                    for (auto &h : g_InspectorState.activeHooks)
                    {
                        if (h.methodPointer == hookInfo.methodPointer)
                        {
                            h = hookInfo;
                            found = true;
                            break;
                        }
                    }
                    if (!found)
                    {
                        g_InspectorState.activeHooks.push_back(hookInfo);
                    }
                }
            }

            ImGui::PopStyleColor(3);

            ImGui::SameLine();

            if (ImGui::Button("Disable Hook", ImVec2(150, 35)))
            {
                Inspector::UnhookMethod(hookInfo);
                hookInfo.isHooked = false;

                for (auto it = g_InspectorState.activeHooks.begin(); it != g_InspectorState.activeHooks.end(); ++it)
                {
                    if (it->methodPointer == hookInfo.methodPointer)
                    {
                        g_InspectorState.activeHooks.erase(it);
                        break;
                    }
                }
            }

            // Show current hook status
            ImGui::Spacing();
            if (hookInfo.isHooked)
            {
                if (hookInfo.modifyReturnValue)
                    ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "Status: ACTIVE - Returning: %s", hookInfo.returnValueOverride.c_str());
                else
                    ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "Status: ACTIVE (Monitoring only)");
            }
            else
            {
                ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "Status: INACTIVE");
            }
        }

        ImGui::EndTabItem();
    }

    // ============= NEW: GLOBAL METHOD SEARCH TAB =============
    if (ImGui::BeginTabItem("Global Method Search"))
    {
        RenderGlobalMethodSearchTab();
        ImGui::EndTabItem();
    }
    
    // ============= NEW: OBJECT REGISTRY TAB =============
    if (ImGui::BeginTabItem("Object Registry"))
    {
        RenderObjectRegistryTab();
        ImGui::EndTabItem();
    }
    
    // ============= NEW: CALL TRACKING TAB =============
    if (ImGui::BeginTabItem("Call Tracking"))
    {
        RenderCallTrackingTab();
        ImGui::EndTabItem();
    }
    
    // ============= NEW: CALL GRAPH TAB =============
    if (ImGui::BeginTabItem("Call Graph"))
    {
        RenderCallGraphTab();
        ImGui::EndTabItem();
    }
    
    // ============= NEW: SMART DISCOVERY TAB =============
    if (ImGui::BeginTabItem("Smart Discovery"))
    {
        RenderSmartDiscoveryTab();
        ImGui::EndTabItem();
    }
    
    // ============= NEW: PERFORMANCE TAB =============
    if (ImGui::BeginTabItem("Performance"))
    {
        RenderPerformanceTab();
        ImGui::EndTabItem();
    }
    
    // ============= NEW: HOOK GROUPS TAB =============
    if (ImGui::BeginTabItem("Hook Groups"))
    {
        RenderHookGroupsTab();
        ImGui::EndTabItem();
    }

    // ============= ORIGINAL INSPECTOR TAB =============
    if (ImGui::BeginTabItem("Class Inspector"))
    {
        ImGui::BeginTabBar("InspectorTabs", ImGuiTabBarFlags_None);

        // Class Browser Tab (original)
        if (ImGui::BeginTabItem("Class Browser"))
        {
            ImGui::Spacing();

            ImGui::Text("Search Classes:");
            ImGui::PushItemWidth(-1);
            if (ImGui::InputText("##ClassSearch", g_InspectorState.classSearchBuffer, sizeof(g_InspectorState.classSearchBuffer)))
            {
                g_InspectorState.searchResults = Inspector::SearchClasses(g_InspectorState.classSearchBuffer);
            }
            ImGui::PopItemWidth();

            ImGui::Checkbox("Case Sensitive", &g_InspectorState.caseSensitiveSearch);

            if (ImGui::Button("Search", ImVec2(100, 25)))
            {
                g_InspectorState.searchResults = Inspector::SearchClasses(
                    g_InspectorState.classSearchBuffer,
                    g_InspectorState.caseSensitiveSearch);
            }

            ImGui::SameLine();
            if (ImGui::Button("Load All Classes", ImVec2(150, 25)))
            {
                g_InspectorState.searchResults = Inspector::GetAllClasses();
            }

            ImGui::SameLine();
            if (ImGui::Button("Clear", ImVec2(80, 25)))
            {
                g_InspectorState.classSearchBuffer[0] = '\0';
                g_InspectorState.searchResults.clear();
                g_InspectorState.selectedClass.clear();
                g_InspectorState.classInfoLoaded = false;
            }

            ImGui::Separator();

            // Results list
            ImGui::Text("Found %zu classes:", g_InspectorState.searchResults.size());
            ImGui::BeginChild("ClassList", ImVec2(0, 250), true);

            for (const auto &className : g_InspectorState.searchResults)
            {
                bool isSelected = (g_InspectorState.selectedClass == className);
                if (ImGui::Selectable(className.c_str(), isSelected))
                {
                    g_InspectorState.selectedClass = className;
                    g_InspectorState.classInfoLoaded = Inspector::GetClassInfoA(className.c_str(), g_InspectorState.currentClassInfo);
                }

                if (isSelected)
                    ImGui::SetItemDefaultFocus();
            }

            ImGui::EndChild();

            ImGui::Separator();

            // Class details
            if (g_InspectorState.classInfoLoaded)
            {
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.0f, 1.0f, 0.0f, 1.0f));
                ImGui::Text("Class: %s", g_InspectorState.currentClassInfo.fullName.c_str());
                ImGui::PopStyleColor();

                if (!g_InspectorState.currentClassInfo.namespaceName.empty())
                    ImGui::Text("Namespace: %s", g_InspectorState.currentClassInfo.namespaceName.c_str());

                if (!g_InspectorState.currentClassInfo.parentClass.empty())
                {
                    ImGui::Text("Parent: %s", g_InspectorState.currentClassInfo.parentClass.c_str());
                    ImGui::SameLine();
                    if (ImGui::SmallButton("Inspect Parent"))
                    {
                        strcpy_s(g_InspectorState.classSearchBuffer, g_InspectorState.currentClassInfo.parentClass.c_str());
                        g_InspectorState.selectedClass = g_InspectorState.currentClassInfo.parentClass;
                        g_InspectorState.classInfoLoaded = Inspector::GetClassInfoA(g_InspectorState.selectedClass.c_str(), g_InspectorState.currentClassInfo);
                    }
                }

                ImGui::Text("Pointer: %s", Inspector::FormatPointer(g_InspectorState.currentClassInfo.classPointer).c_str());
                ImGui::Text("Fields: %zu", g_InspectorState.currentClassInfo.fields.size());
                ImGui::Text("Methods: %zu", g_InspectorState.currentClassInfo.methods.size());
                
                // Show instance count
                size_t instanceCount = Inspector::GetInstanceCount(g_InspectorState.currentClassInfo.fullName.c_str());
                if (instanceCount > 0)
                {
                    ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "Live Instances: %zu", instanceCount);
                }

                // Fields table
                if (!g_InspectorState.currentClassInfo.fields.empty())
                {
                    ImGui::Spacing();
                    ImGui::Separator();
                    ImGui::Text("Fields:");

                    ImGui::BeginChild("ClassFields", ImVec2(0, 200), true);
                    ImGui::Columns(3, "class_fields", true);
                    ImGui::Text("Name"); ImGui::NextColumn();
                    ImGui::Text("Type"); ImGui::NextColumn();
                    ImGui::Text("Offset"); ImGui::NextColumn();
                    ImGui::Separator();

                    for (const auto &field : g_InspectorState.currentClassInfo.fields)
                    {
                        ImGui::Text("%s", field.name.c_str());
                        ImGui::NextColumn();
                        ImGui::Text("%s", field.type.c_str());
                        ImGui::NextColumn();
                        if (field.isStatic)
                            ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.0f, 1.0f), "Static");
                        else
                            ImGui::Text("0x%X", field.offset);
                        ImGui::NextColumn();
                    }
                    ImGui::Columns(1);
                    ImGui::EndChild();
                }

                // Methods table
                if (!g_InspectorState.currentClassInfo.methods.empty())
                {
                    ImGui::Spacing();
                    ImGui::Separator();
                    ImGui::Text("Methods:");

                    ImGui::BeginChild("ClassMethods", ImVec2(0, 200), true);
                    ImGui::Columns(5, "class_methods", true);
                    ImGui::Text("Name"); ImGui::NextColumn();
                    ImGui::Text("Return"); ImGui::NextColumn();
                    ImGui::Text("Args"); ImGui::NextColumn();
                    ImGui::Text("RVA"); ImGui::NextColumn();
                    ImGui::Text("Calls"); ImGui::NextColumn();
                    ImGui::Separator();

                    for (const auto &method : g_InspectorState.currentClassInfo.methods)
                    {
                        ImGui::Text("%s", method.name.c_str());
                        ImGui::NextColumn();
                        ImGui::Text("%s", method.returnType.c_str());
                        ImGui::NextColumn();
                        ImGui::Text("%d", method.argsCount);
                        ImGui::NextColumn();
                        if (method.rva > 0)
                            ImGui::Text("0x%llX", method.rva);
                        else
                            ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "-");
                        ImGui::NextColumn();
                        
                        // Show call count
                        uint64_t callCount = Inspector::GetMethodCallCount(method.methodPointer);
                        if (callCount > 0)
                            ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "%llu", callCount);
                        else
                            ImGui::Text("-");
                        ImGui::NextColumn();
                    }
                    ImGui::Columns(1);
                    ImGui::EndChild();
                }

                if (ImGui::Button("Export Class Info"))
                {
                    g_InspectorState.exportText = Inspector::ExportMethodDatabase();
                }
            }

            ImGui::EndTabItem();
        }

        // Method Finder Tab (original)
        if (ImGui::BeginTabItem("Method Finder"))
        {
            ImGui::Spacing();

            static char methodClassBuffer[256] = "";
            ImGui::Text("Class Name (optional for global search):");
            ImGui::PushItemWidth(-1);
            ImGui::InputText("##MethodClassInput", methodClassBuffer, sizeof(methodClassBuffer));
            ImGui::PopItemWidth();

            ImGui::Text("Method Name:");
            ImGui::PushItemWidth(-1);
            ImGui::InputText("##MethodSearchInput", g_InspectorState.methodSearchBuffer, sizeof(g_InspectorState.methodSearchBuffer));
            ImGui::PopItemWidth();

            ImGui::Checkbox("Search All Classes", &g_InspectorState.searchAllClasses);
            ImGui::SameLine();
            ImGui::Checkbox("Case Sensitive", &g_InspectorState.caseSensitiveSearch);

            if (ImGui::Button("Find Methods", ImVec2(150, 30)))
            {
                if (g_InspectorState.searchAllClasses || strlen(methodClassBuffer) == 0)
                {
                    g_InspectorState.methodSearchResults = Inspector::SearchAllMethods(
                        g_InspectorState.methodSearchBuffer,
                        g_InspectorState.caseSensitiveSearch);
                }
                else
                {
                    auto methods = Inspector::GetClassMethods(methodClassBuffer);
                    g_InspectorState.methodSearchResults.clear();

                    std::string search = g_InspectorState.methodSearchBuffer;
                    if (!g_InspectorState.caseSensitiveSearch)
                        std::transform(search.begin(), search.end(), search.begin(), ::tolower);

                    for (auto &method : methods)
                    {
                        std::string methodName = method.name;
                        if (!g_InspectorState.caseSensitiveSearch)
                            std::transform(methodName.begin(), methodName.end(), methodName.begin(), ::tolower);

                        if (search.empty() || methodName.find(search) != std::string::npos)
                            g_InspectorState.methodSearchResults.push_back(method);
                    }
                }
            }

            ImGui::SameLine();
            if (ImGui::Button("Clear", ImVec2(80, 30)))
            {
                methodClassBuffer[0] = '\0';
                g_InspectorState.methodSearchBuffer[0] = '\0';
                g_InspectorState.methodSearchResults.clear();
            }

            ImGui::Separator();
            ImGui::Text("Found %zu methods:", g_InspectorState.methodSearchResults.size());

            ImGui::BeginChild("MethodResults", ImVec2(0, 400), true);

            static int selectedMethod = -1;

            for (size_t i = 0; i < g_InspectorState.methodSearchResults.size(); i++)
            {
                const auto &method = g_InspectorState.methodSearchResults[i];

                std::string displayName = method.name;
                if (!method.returnType.empty())
                    displayName = method.returnType + " " + displayName;

                ImGui::PushID((int)i);

                bool isSelected = (selectedMethod == (int)i);
                if (ImGui::Selectable(displayName.c_str(), isSelected))
                    selectedMethod = (int)i;

                ImGui::PopID();

                if (isSelected)
                    ImGui::SetItemDefaultFocus();
            }

            ImGui::EndChild();

            if (selectedMethod >= 0 && selectedMethod < (int)g_InspectorState.methodSearchResults.size())
            {
                const auto &method = g_InspectorState.methodSearchResults[selectedMethod];

                ImGui::Separator();
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.0f, 1.0f, 1.0f, 1.0f));
                ImGui::Text("Method Details:");
                ImGui::PopStyleColor();

                ImGui::Text("Full Signature: %s", method.GetSignature().c_str());
                ImGui::Text("Modifiers: %s", method.GetModifiers().c_str());
                ImGui::Text("Return Type: %s", method.returnType.c_str());
                ImGui::Text("Arguments: %d", method.argsCount);
                ImGui::Text("Method Pointer: %s", Inspector::FormatPointer(method.methodPointer).c_str());
                ImGui::Text("RVA: 0x%llX", method.rva);
                ImGui::Text("Static: %s", method.isStatic ? "Yes" : "No");
                ImGui::Text("Virtual: %s", method.isVirtual ? "Yes" : "No");
                
                // Show metrics
                auto metrics = Inspector::GetMethodMetrics(method.methodPointer);
                if (metrics.callCount > 0)
                {
                    ImGui::Text("Call Count: %llu", metrics.callCount.load());
                    ImGui::Text("Avg Time: %.4f ms", metrics.avgTimeMs);
                }

                if (ImGui::Button("Copy Signature"))
                    g_InspectorState.exportText = method.GetSignature();
                ImGui::SameLine();
                if (ImGui::Button("Copy RVA"))
                {
                    char buffer[32];
                    snprintf(buffer, sizeof(buffer), "0x%llX", method.rva);
                    g_InspectorState.exportText = buffer;
                }
                ImGui::SameLine();
                if (ImGui::Button("Copy Pointer"))
                    g_InspectorState.exportText = Inspector::FormatPointer(method.methodPointer);
                ImGui::SameLine();
                if (ImGui::Button("Quick Hook"))
                {
                    // Switch to hooker tab and pre-fill
                    g_InspectorState.selectedHookMethod = -1;
                    // Would need tab switching logic
                }
            }

            ImGui::EndTabItem();
        }

        // Object Inspector Tab (original)
        if (ImGui::BeginTabItem("Object Inspector"))
        {
            ImGui::Spacing();

            ImGui::Text("Object Pointer (hex):");
            ImGui::PushItemWidth(-1);
            ImGui::InputText("##ObjectPtrInput", g_InspectorState.objectPointerBuffer, sizeof(g_InspectorState.objectPointerBuffer));
            ImGui::PopItemWidth();

            ImGui::Text("Class Name:");
            ImGui::PushItemWidth(-1);
            ImGui::InputText("##ObjectClassInput", g_InspectorState.objectClassBuffer, sizeof(g_InspectorState.objectClassBuffer));
            ImGui::PopItemWidth();

            if (ImGui::Button("Inspect Object", ImVec2(150, 30)))
            {
                g_InspectorState.currentObjectPtr = (void *)strtoull(g_InspectorState.objectPointerBuffer, nullptr, 16);

                if (g_InspectorState.currentObjectPtr && strlen(g_InspectorState.objectClassBuffer) > 0)
                {
                    g_InspectorState.objectInspected = Inspector::GetClassInfoA(
                        g_InspectorState.objectClassBuffer,
                        g_InspectorState.currentObjectInfo);
                }
            }

            ImGui::SameLine();
            if (ImGui::Button("Clear", ImVec2(80, 30)))
            {
                g_InspectorState.objectPointerBuffer[0] = '\0';
                g_InspectorState.objectClassBuffer[0] = '\0';
                g_InspectorState.currentObjectPtr = nullptr;
                g_InspectorState.objectInspected = false;
                g_InspectorState.currentObjectInfo = ClassInfo();
            }

            ImGui::Separator();

            if (g_InspectorState.objectInspected && g_InspectorState.currentObjectPtr)
            {
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.0f, 1.0f, 0.0f, 1.0f));
                ImGui::Text("Object Inspected Successfully!");
                ImGui::PopStyleColor();

                ImGui::Text("Class: %s", g_InspectorState.currentObjectInfo.fullName.c_str());
                ImGui::Text("Object Address: %s", Inspector::FormatPointer((uintptr_t)g_InspectorState.currentObjectPtr).c_str());

                ImGui::Separator();
                ImGui::Text("Field Values:");

                ImGui::BeginChild("ObjectFields", ImVec2(0, 300), true);
                ImGui::Columns(4, "object_fields", true);
                ImGui::Text("Name"); ImGui::NextColumn();
                ImGui::Text("Type"); ImGui::NextColumn();
                ImGui::Text("Offset"); ImGui::NextColumn();
                ImGui::Text("Value"); ImGui::NextColumn();
                ImGui::Separator();

                for (const auto &field : g_InspectorState.currentObjectInfo.fields)
                {
                    ImGui::Text("%s", field.name.c_str());
                    ImGui::NextColumn();
                    ImGui::Text("%s", field.type.c_str());
                    ImGui::NextColumn();

                    if (field.isStatic)
                    {
                        ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.0f, 1.0f), "Static");
                        ImGui::NextColumn();
                        ImGui::Text("-");
                        ImGui::NextColumn();
                    }
                    else
                    {
                        ImGui::Text("0x%X", field.offset);
                        ImGui::NextColumn();

                        uintptr_t fieldAddr = (uintptr_t)g_InspectorState.currentObjectPtr + field.offset;

                        if (field.type == "int" || field.type == "System.Int32")
                        {
                            int value = *(int *)fieldAddr;
                            ImGui::Text("%d (0x%X)", value, value);
                        }
                        else if (field.type == "float" || field.type == "System.Single")
                        {
                            float value = *(float *)fieldAddr;
                            ImGui::Text("%.4f", value);
                        }
                        else if (field.type == "bool" || field.type == "System.Boolean")
                        {
                            bool value = *(bool *)fieldAddr;
                            ImGui::Text("%s", value ? "true" : "false");
                        }
                        else if (field.type == "long" || field.type == "System.Int64")
                        {
                            long long value = *(long long *)fieldAddr;
                            ImGui::Text("%lld", value);
                        }
                        else if (field.type == "string" || field.type == "System.String")
                        {
                            void* strPtr = *(void**)fieldAddr;
                            ImGui::Text("%s", Inspector::FormatPointer((uintptr_t)strPtr).c_str());
                        }
                        else
                        {
                            void *ptrValue = *(void **)fieldAddr;
                            ImGui::Text("%s", Inspector::FormatPointer((uintptr_t)ptrValue).c_str());
                        }

                        ImGui::NextColumn();
                    }

                    if (ImGui::IsItemClicked())
                    {
                        g_InspectorState.selectedField = field.name;
                        g_InspectorState.fieldValueBuffer[0] = '\0';
                    }
                }
                ImGui::Columns(1);
                ImGui::EndChild();
            }

            ImGui::EndTabItem();
        }

        // Export Tab (original)
        if (ImGui::BeginTabItem("Export"))
        {
            ImGui::Spacing();
            ImGui::Text("Export Data:");

            ImGui::InputTextMultiline("##ExportText",
                                      (char *)g_InspectorState.exportText.c_str(),
                                      g_InspectorState.exportText.size(),
                                      ImVec2(-1, 300),
                                      ImGuiInputTextFlags_ReadOnly);

            if (ImGui::Button("Copy to Clipboard"))
            {
                if (OpenClipboard(nullptr))
                {
                    EmptyClipboard();
                    HGLOBAL hGlobal = GlobalAlloc(GMEM_MOVEABLE, g_InspectorState.exportText.size() + 1);
                    if (hGlobal)
                    {
                        memcpy(GlobalLock(hGlobal), g_InspectorState.exportText.c_str(), g_InspectorState.exportText.size() + 1);
                        GlobalUnlock(hGlobal);
                        SetClipboardData(CF_TEXT, hGlobal);
                    }
                    CloseClipboard();
                }
            }

            ImGui::SameLine();
            if (ImGui::Button("Clear"))
                g_InspectorState.exportText.clear();
                
            ImGui::Separator();
            
            // Export options for new features
            ImGui::Text("Export Options:");
            if (ImGui::Button("Export Method Database", ImVec2(200, 25)))
                g_InspectorState.exportText = Inspector::ExportMethodDatabase();
            ImGui::SameLine();
            if (ImGui::Button("Export Object Registry", ImVec2(200, 25)))
                g_InspectorState.exportText = Inspector::ExportObjectRegistry();
            ImGui::SameLine();
            if (ImGui::Button("Export Call Metrics", ImVec2(200, 25)))
                g_InspectorState.exportText = Inspector::ExportCallMetrics();
            if (ImGui::Button("Export Call Graph (DOT)", ImVec2(200, 25)))
                Inspector::ExportCallGraph("call_graph.dot");

            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
        ImGui::EndTabItem();
    }

    // ============= ORIGINAL FIELD FINDER TAB =============
    if (ImGui::BeginTabItem("Field Finder"))
    {
        ImGui::Spacing();

        static char classNameBuffer[256] = "";
        static char fieldNameBuffer[256] = "";
        static std::string lastError;
        static FieldSearchResult lastResult;
        static bool hasSearched = false;
        static std::vector<FieldInfo> allFields;
        static char classSearchBuffer[256] = "";
        static std::vector<std::string> searchResults;

        ImGui::Text("Field Offset Finder");
        ImGui::Separator();

        ImGui::Text("Class Name:");
        ImGui::PushItemWidth(-1);
        ImGui::InputText("##ClassNameInput", classNameBuffer, sizeof(classNameBuffer));
        ImGui::PopItemWidth();

        ImGui::Text("Search Classes:");
        ImGui::PushItemWidth(-1);
        if (ImGui::InputText("##ClassSearchInput", classSearchBuffer, sizeof(classSearchBuffer)))
            searchResults = FieldFinder::FindClassesByName(classSearchBuffer);
        ImGui::PopItemWidth();

        if (ImGui::Button("Search Classes"))
            searchResults = FieldFinder::FindClassesByName(classSearchBuffer);

        ImGui::SameLine();
        if (ImGui::Button("Clear Search"))
        {
            classSearchBuffer[0] = '\0';
            searchResults.clear();
        }

        if (!searchResults.empty())
        {
            ImGui::Text("Found %zu classes:", searchResults.size());
            ImGui::BeginChild("SearchResults", ImVec2(0, 150), true);
            for (const auto &className : searchResults)
            {
                if (ImGui::Selectable(className.c_str()))
                {
                    strcpy_s(classNameBuffer, className.c_str());
                    searchResults.clear();
                    classSearchBuffer[0] = '\0';
                }
            }
            ImGui::EndChild();
        }

        ImGui::Separator();

        ImGui::Text("Field Name:");
        ImGui::PushItemWidth(-1);
        ImGui::InputText("##FieldNameInput", fieldNameBuffer, sizeof(fieldNameBuffer));
        ImGui::PopItemWidth();

        ImGui::Spacing();

        if (ImGui::Button("Find Field", ImVec2(150, 30)))
        {
            lastResult = FieldFinder::FindField(classNameBuffer, fieldNameBuffer);
            hasSearched = true;

            if (lastResult.found)
                allFields = FieldFinder::GetAllFields(classNameBuffer);
            else
            {
                allFields.clear();
                lastError = lastResult.error;
            }
        }

        ImGui::SameLine();

        if (ImGui::Button("Get All Fields", ImVec2(150, 30)))
        {
            allFields = FieldFinder::GetAllFields(classNameBuffer);
            hasSearched = true;

            if (allFields.empty() && strlen(classNameBuffer) > 0)
                lastError = "No fields found or class doesn't exist";
        }

        ImGui::SameLine();

        if (ImGui::Button("Clear", ImVec2(100, 30)))
        {
            classNameBuffer[0] = '\0';
            fieldNameBuffer[0] = '\0';
            allFields.clear();
            hasSearched = false;
            lastError.clear();
        }

        ImGui::Separator();

        if (hasSearched)
        {
            if (lastResult.found)
            {
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.0f, 1.0f, 0.0f, 1.0f));
                ImGui::Text("Field Found!");
                ImGui::PopStyleColor();

                ImGui::Text("Class: %s", classNameBuffer);
                ImGui::Text("Field: %s", fieldNameBuffer);
                ImGui::Text("Type: %s", lastResult.type.c_str());
                ImGui::Text("Offset: 0x%X (%d)", lastResult.offset, lastResult.offset);

                ImGui::Spacing();
                ImGui::Separator();
                ImGui::Text("C++ Usage:");
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.7f, 0.7f, 1.0f, 1.0f));
                ImGui::Text("int offset = 0x%X; // %s::%s", lastResult.offset, classNameBuffer, fieldNameBuffer);
                ImGui::Text("%s value = *(%s*)((uintptr_t)instance + 0x%X);",
                            lastResult.type.c_str(), lastResult.type.c_str(), lastResult.offset);
                ImGui::PopStyleColor();
            }
            else if (!lastError.empty())
            {
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.0f, 0.0f, 1.0f));
                ImGui::Text("Error: %s", lastError.c_str());
                ImGui::PopStyleColor();
            }

            if (!allFields.empty())
            {
                ImGui::Spacing();
                ImGui::Separator();
                ImGui::Text("All Fields in %s (%zu total):", classNameBuffer, allFields.size());

                ImGui::BeginChild("AllFieldsList", ImVec2(0, 250), true);
                ImGui::Columns(3, "fields_columns", true);
                ImGui::Text("Field Name"); ImGui::NextColumn();
                ImGui::Text("Type"); ImGui::NextColumn();
                ImGui::Text("Offset"); ImGui::NextColumn();
                ImGui::Separator();

                for (const auto &field : allFields)
                {
                    ImGui::Text("%s", field.name.c_str());
                    ImGui::NextColumn();
                    ImGui::Text("%s", field.type.c_str());
                    ImGui::NextColumn();

                    if (field.isStatic)
                        ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.0f, 1.0f), "Static");
                    else
                        ImGui::Text("0x%X", field.offset);
                    ImGui::NextColumn();
                }

                ImGui::Columns(1);
                ImGui::EndChild();
            }
        }

        ImGui::EndTabItem();
    }
}

// ============= NEW TAB RENDER FUNCTIONS =============

static void RenderGlobalMethodSearchTab()
{
    ImGui::Spacing();
    
    ImGui::Text("Global Method Search");
    ImGui::SameLine();
    HelpMarker("Search across ALL classes for methods by name, tag, or classification");
    
    ImGui::Separator();
    
    // Search input
    ImGui::Text("Search:");
    ImGui::PushItemWidth(-1);
    ImGui::InputText("##GlobalMethodSearch", g_InspectorState.globalMethodSearchBuffer, 
                     sizeof(g_InspectorState.globalMethodSearchBuffer));
    ImGui::PopItemWidth();
    
    ImGui::Checkbox("Fuzzy Search", &g_InspectorState.globalSearchFuzzy);
    ImGui::SameLine();
    ImGui::Checkbox("Include System Classes", &g_InspectorState.globalSearchIncludeSystem);
    
    if (ImGui::Button("Search", ImVec2(120, 30)))
    {
        g_InspectorState.globalMethodResults = Inspector::SearchGlobalMethods(
            g_InspectorState.globalMethodSearchBuffer,
            g_InspectorState.globalSearchFuzzy);
    }
    
    ImGui::SameLine();
    
    if (ImGui::Button("Build Index", ImVec2(120, 30)))
    {
        Inspector::BuildGlobalMethodIndex();
    }
    
    ImGui::SameLine();
    
    // Filter by classification
    static int classificationFilter = -1;
    ImGui::PushItemWidth(200);
    if (ImGui::BeginCombo("##ClassFilter", classificationFilter >= 0 ? 
                          Inspector::ClassificationToString((MethodClassification)classificationFilter).c_str() : "All Classifications"))
    {
        if (ImGui::Selectable("All", classificationFilter == -1))
            classificationFilter = -1;
        
        for (int i = 0; i <= (int)MethodClassification::Utility; i++)
        {
            std::string name = Inspector::ClassificationToString((MethodClassification)i);
            if (ImGui::Selectable(name.c_str(), classificationFilter == i))
                classificationFilter = i;
        }
        ImGui::EndCombo();
    }
    ImGui::PopItemWidth();
    
    ImGui::SameLine();
    
    if (ImGui::Button("Apply Filter"))
    {
        if (classificationFilter >= 0)
        {
            g_InspectorState.globalMethodResults = Inspector::GetMethodsByClassification(
                (MethodClassification)classificationFilter);
        }
    }
    
    ImGui::Separator();
    
    // Results
    ImGui::Text("Found %zu methods:", g_InspectorState.globalMethodResults.size());
    
    ImGui::BeginChild("GlobalMethodResults", ImVec2(0, 400), true);
    
    for (size_t i = 0; i < g_InspectorState.globalMethodResults.size(); i++)
    {
        const auto& method = g_InspectorState.globalMethodResults[i];
        
        ImGui::PushID((int)i);
        
        std::string displayName = method.name;
        if (!method.returnType.empty())
            displayName = method.returnType + " " + displayName;
        
        // Color based on classification
        ImVec4 color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
        switch (method.classification)
        {
        case MethodClassification::Update:
        case MethodClassification::LateUpdate:
        case MethodClassification::FixedUpdate:
            color = ImVec4(0.0f, 1.0f, 0.0f, 1.0f);
            break;
        case MethodClassification::Combat:
        case MethodClassification::Damage:
            color = ImVec4(1.0f, 0.3f, 0.3f, 1.0f);
            break;
        case MethodClassification::Movement:
            color = ImVec4(0.3f, 0.5f, 1.0f, 1.0f);
            break;
        case MethodClassification::Network:
            color = ImVec4(1.0f, 0.5f, 0.0f, 1.0f);
            break;
        default:
            break;
        }
        
        ImGui::PushStyleColor(ImGuiCol_Text, color);
        bool selected = (g_InspectorState.selectedGlobalMethod == (int)i);
        if (ImGui::Selectable(displayName.c_str(), selected))
            g_InspectorState.selectedGlobalMethod = (int)i;
        ImGui::PopStyleColor();
        
        if (ImGui::IsItemHovered())
        {
            ImGui::BeginTooltip();
            ImGui::Text("Signature: %s", method.fullSignature.c_str());
            ImGui::Text("Class: %s", method.className.c_str());
            ImGui::Text("Calls: %llu", method.globalCallCount);
            ImGui::Text("Classification: %s", Inspector::ClassificationToString(method.classification).c_str());
            if (!method.tags.empty())
            {
                ImGui::Text("Tags: ");
                for (size_t t = 0; t < method.tags.size() && t < 5; t++)
                    ImGui::Text("  %s", method.tags[t].c_str());
            }
            ImGui::EndTooltip();
        }
        
        ImGui::PopID();
    }
    
    ImGui::EndChild();
    
    // Selected method details
    if (g_InspectorState.selectedGlobalMethod >= 0 && 
        g_InspectorState.selectedGlobalMethod < (int)g_InspectorState.globalMethodResults.size())
    {
        const auto& method = g_InspectorState.globalMethodResults[g_InspectorState.selectedGlobalMethod];
        
        ImGui::Separator();
        ImGui::Text("Method Details:");
        ImGui::Text("Name: %s", method.name.c_str());
        ImGui::Text("Signature: %s", method.fullSignature.c_str());
        ImGui::Text("Return: %s", method.returnType.c_str());
        ImGui::Text("Pointer: %s", Inspector::FormatPointer(method.methodPointer).c_str());
        ImGui::Text("RVA: 0x%llX", method.rva);
        ImGui::Text("Arguments: %d", method.argsCount);
        ImGui::Text("Static: %s", method.isStatic ? "Yes" : "No");
        ImGui::Text("Classification: %s", Inspector::ClassificationToString(method.classification).c_str());
        ImGui::Text("Importance: %.2f", method.popularityScore);
        ImGui::Text("Total Calls: %llu", method.globalCallCount);
        
        if (!method.tags.empty())
        {
            ImGui::Text("Tags:");
            for (const auto& tag : method.tags)
                ImGui::Text("  - %s", tag.c_str());
        }
        
        // Actions
        if (ImGui::Button("Quick Hook", ImVec2(120, 25)))
        {
            // Prepare hook info
            g_InspectorState.currentHookInfo = MethodHookInfo();
            g_InspectorState.currentHookInfo.methodName = method.name;
            g_InspectorState.currentHookInfo.returnType = method.returnType;
            g_InspectorState.currentHookInfo.methodPointer = method.methodPointer;
            g_InspectorState.currentHookInfo.rva = method.rva;
            g_InspectorState.currentHookInfo.isStatic = method.isStatic;
            g_InspectorState.currentHookInfo.argsCount = method.argsCount;
        }
        
        ImGui::SameLine();
        
        auto enhanced = Inspector::GetEnhancedMethodInfo(method.methodPointer);
        if (ImGui::Button("Analyze Behavior", ImVec2(150, 25)))
        {
            // Show behavior analysis
        }
    }
}

static void RenderObjectRegistryTab()
{
    ImGui::Spacing();
    
    ImGui::Text("Live Object Registry");
    ImGui::SameLine();
    HelpMarker("Automatically discovered and tracked game objects");
    
    ImGui::Separator();
    
    // Controls
    ImGui::Checkbox("Auto Scan", &g_InspectorState.autoScanEnabled);
    ImGui::SameLine();
    ImGui::SliderFloat("Scan Interval", &g_InspectorState.scanInterval, 0.1f, 5.0f, "%.1f s");
    
    if (ImGui::Button("Force Scan", ImVec2(120, 25)))
        Inspector::ScanForObjects(true);
    
    ImGui::SameLine();
    if (ImGui::Button("Refresh Hierarchy", ImVec2(150, 25)))
        Inspector::RefreshObjectHierarchy();
    
    ImGui::SameLine();
    if (ImGui::Button("Clear Registry", ImVec2(120, 25)))
    {
        std::lock_guard<std::mutex> lock(g_InspectorState.objectRegistryMutex);
        g_InspectorState.registeredObjects.clear();
        g_InspectorState.objectIndexMap.clear();
        g_InspectorState.objectsByClass.clear();
    }
    
    ImGui::Separator();
    
    // Filter
    ImGui::Text("Filter by Class:");
    ImGui::PushItemWidth(300);
    ImGui::InputText("##ObjectFilter", g_InspectorState.objectFilterBuffer, sizeof(g_InspectorState.objectFilterBuffer));
    ImGui::PopItemWidth();
    
    ImGui::SameLine();
    if (ImGui::Button("Apply Filter"))
        g_InspectorState.objectFilterType = g_InspectorState.objectFilterBuffer;
    
    ImGui::SameLine();
    if (ImGui::Button("Clear Filter"))
    {
        g_InspectorState.objectFilterBuffer[0] = '\0';
        g_InspectorState.objectFilterType.clear();
    }
    
    ImGui::Separator();
    
    // Stats
    size_t totalObjects = g_InspectorState.registeredObjects.size();
    size_t aliveObjects = 0;
    for (const auto& obj : g_InspectorState.registeredObjects)
        if (obj.isAlive) aliveObjects++;
    
    ImGui::Text("Total Objects: %zu | Alive: %zu | Dead: %zu", 
                totalObjects, aliveObjects, totalObjects - aliveObjects);
    
    ImGui::Separator();
    
    // Object list
    ImGui::Columns(5, "object_registry_columns", true);
    ImGui::Text("Class"); ImGui::NextColumn();
    ImGui::Text("Address"); ImGui::NextColumn();
    ImGui::Text("Status"); ImGui::NextColumn();
    ImGui::Text("Calls"); ImGui::NextColumn();
    ImGui::Text("Last Seen"); ImGui::NextColumn();
    ImGui::Separator();
    
    for (size_t i = 0; i < g_InspectorState.registeredObjects.size(); i++)
    {
        const auto& obj = g_InspectorState.registeredObjects[i];
        
        // Apply filter
        if (!g_InspectorState.objectFilterType.empty() && 
            obj.className != g_InspectorState.objectFilterType)
            continue;
        
        ImGui::PushID((int)i);
        
        // Class name
        ImGui::Text("%s", obj.className.c_str());
        ImGui::NextColumn();
        
        // Address
        ImGui::Text("%s", Inspector::FormatPointer(obj.address).c_str());
        ImGui::NextColumn();
        
        // Status
        if (obj.isAlive)
            ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "Alive");
        else
            ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "Dead");
        ImGui::NextColumn();
        
        // Call count
        ImGui::Text("%llu", obj.totalMethodCalls);
        ImGui::NextColumn();
        
        // Last seen
        auto now = std::chrono::high_resolution_clock::now();
        auto elapsed = std::chrono::duration<float>(now - obj.lastSeen).count();
        ImGui::Text("%.1f s ago", elapsed);
        ImGui::NextColumn();
        
        // Selectable
        if (ImGui::IsItemClicked())
            g_InspectorState.selectedObjectIndex = (int)i;
        
        ImGui::PopID();
    }
    
    ImGui::Columns(1);
    ImGui::Separator();
    
    // Selected object details
    if (g_InspectorState.selectedObjectIndex >= 0 && 
        g_InspectorState.selectedObjectIndex < (int)g_InspectorState.registeredObjects.size())
    {
        const auto& obj = g_InspectorState.registeredObjects[g_InspectorState.selectedObjectIndex];
        
        ImGui::Text("Object Details:");
        ImGui::Text("Class: %s", obj.className.c_str());
        ImGui::Text("Address: %s", Inspector::FormatPointer(obj.address).c_str());
        ImGui::Text("Display: %s", obj.displayName.c_str());
        ImGui::Text("Total Method Calls: %llu", obj.totalMethodCalls);
        
        if (obj.hasTransform)
        {
            ImGui::Text("Position: (%.2f, %.2f, %.2f)", obj.posX, obj.posY, obj.posZ);
        }
        
        if (!obj.methodCallCounts.empty())
        {
            ImGui::Text("Method Call Distribution:");
            ImGui::BeginChild("ObjectMethodCalls", ImVec2(0, 150), true);
            for (const auto& [methodName, count] : obj.methodCallCounts)
            {
                ImGui::Text("%s: %llu calls", methodName.c_str(), count);
            }
            ImGui::EndChild();
        }
        
        if (ImGui::Button("Inspect Object"))
        {
            snprintf(g_InspectorState.objectPointerBuffer, sizeof(g_InspectorState.objectPointerBuffer), 
                     "%llX", (unsigned long long)obj.address);
            strcpy_s(g_InspectorState.objectClassBuffer, obj.className.c_str());
        }
    }
}

static void RenderCallTrackingTab()
{
    ImGui::Spacing();
    
    ImGui::Text("Method Call Tracking");
    ImGui::SameLine();
    HelpMarker("Track and analyze method calls in real-time");
    
    ImGui::Separator();
    
    ImGui::Checkbox("Enable Call Tracking", &g_InspectorState.callTrackingEnabled);
    ImGui::SameLine();
    ImGui::Checkbox("Log Parameters", &g_InspectorState.logParameters);
    ImGui::SameLine();
    ImGui::Checkbox("Log Return Values", &g_InspectorState.logReturnValues);
    
    if (ImGui::Button("Clear History"))
        Inspector::ClearCallHistory();
    
    ImGui::SameLine();
    if (ImGui::Button("Export Metrics"))
        g_InspectorState.exportText = Inspector::ExportCallMetrics();
    
    ImGui::Separator();
    
    // Top called methods
    ImGui::Text("Most Called Methods:");
    
    ImGui::BeginChild("TopMethods", ImVec2(0, 200), true);
    ImGui::Columns(5, "top_methods", true);
    ImGui::Text("Method"); ImGui::NextColumn();
    ImGui::Text("Total Calls"); ImGui::NextColumn();
    ImGui::Text("Frame Calls"); ImGui::NextColumn();
    ImGui::Text("Avg Time (ms)"); ImGui::NextColumn();
    ImGui::Text("Classification"); ImGui::NextColumn();
    ImGui::Separator();
    
    // Sort methods by call count
    std::vector<std::pair<uintptr_t, uint64_t>> sortedMethods;
    {
        std::lock_guard<std::mutex> lock(g_InspectorState.callRecordMutex);
        for (const auto& [ptr, metrics] : g_InspectorState.methodCallMetrics)
        {
            sortedMethods.push_back({ptr, metrics.callCount.load()});
        }
    }
    
    std::sort(sortedMethods.begin(), sortedMethods.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });
    
    int shown = 0;
    for (const auto& [ptr, callCount] : sortedMethods)
    {
        if (shown++ >= 20) break;
        
        std::string methodName = Inspector::FormatPointer(ptr);
        auto it = g_InspectorState.enhancedMethodCache.find(ptr);
        MethodClassification classification = MethodClassification::Unknown;
        
        if (it != g_InspectorState.enhancedMethodCache.end())
        {
            methodName = it->second.name;
            classification = it->second.classification;
        }
        
        // Get live metrics for this method
        double avgTimeMs = 0.0;
        uint64_t callsThisFrame = 0;
        {
            auto mIt = g_InspectorState.methodCallMetrics.find(ptr);
            if (mIt != g_InspectorState.methodCallMetrics.end())
            {
                avgTimeMs = mIt->second.avgTimeMs;
                callsThisFrame = mIt->second.callsThisFrame;
            }
        }
        
        ImGui::Text("%s", methodName.c_str()); ImGui::NextColumn();
        ImGui::Text("%llu", callCount); ImGui::NextColumn();
        ImGui::Text("%llu", callsThisFrame); ImGui::NextColumn();
        ImGui::Text("%.4f", avgTimeMs); ImGui::NextColumn();
        ImGui::Text("%s", Inspector::ClassificationToString(classification).c_str()); ImGui::NextColumn();
    }
    
    ImGui::Columns(1);
    ImGui::EndChild();
    
    ImGui::Separator();
    
    // Recent call records
    ImGui::Text("Recent Calls (Last %zu):", g_InspectorState.recentCallRecords.size());
    
    ImGui::BeginChild("RecentCalls", ImVec2(0, 250), true);
    
    std::lock_guard<std::mutex> lock(g_InspectorState.callRecordMutex);
    
    int displayCount = (std::min)(50, (int)g_InspectorState.recentCallRecords.size());
    int startIdx = (std::max)(0, (int)g_InspectorState.recentCallRecords.size() - displayCount);
    
    ImGui::Columns(4, "recent_calls", true);
    ImGui::Text("Instance"); ImGui::NextColumn();
    ImGui::Text("Time (ms)"); ImGui::NextColumn();
    ImGui::Text("Thread"); ImGui::NextColumn();
    ImGui::Text("Modified"); ImGui::NextColumn();
    ImGui::Separator();
    
    for (int i = startIdx; i < (int)g_InspectorState.recentCallRecords.size(); i++)
    {
        const auto& record = g_InspectorState.recentCallRecords[i];
        
        ImGui::Text("%s", Inspector::FormatPointer(record.instancePtr).c_str()); ImGui::NextColumn();
        ImGui::Text("%.4f", record.executionTimeMs); ImGui::NextColumn();
        ImGui::Text("%u", record.threadId); ImGui::NextColumn();
        
        if (record.modifiedReturn)
            ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "Return");
        else if (record.modifiedParams)
            ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "Params");
        else
            ImGui::Text("-");
        ImGui::NextColumn();
    }
    
    ImGui::Columns(1);
    ImGui::EndChild();
}

static void RenderCallGraphTab()
{
    ImGui::Spacing();
    
    ImGui::Text("Call Graph Visualization");
    ImGui::SameLine();
    HelpMarker("Visualize method call relationships");
    
    ImGui::Separator();
    
    ImGui::Checkbox("Enable Call Graph", &g_InspectorState.callGraphEnabled);
    ImGui::SameLine();
    ImGui::SliderInt("Max Depth", &g_InspectorState.maxGraphDepth, 1, 10);
    
    if (ImGui::Button("Build Call Graph"))
        Inspector::BuildCallGraph();
    
    ImGui::SameLine();
    if (ImGui::Button("Export as DOT"))
        Inspector::ExportCallGraph("call_graph.dot");
    
    ImGui::Separator();
    
    // Display graph roots
    ImGui::Text("Call Graph Roots (%zu):", g_InspectorState.callGraphRoots.size());
    
    ImGui::BeginChild("GraphRoots", ImVec2(0, 200), true);
    
    for (uintptr_t root : g_InspectorState.callGraphRoots)
    {
        auto it = g_InspectorState.callGraph.find(root);
        if (it == g_InspectorState.callGraph.end())
            continue;
        
        const auto& node = it->second;
        
        ImGui::PushID((int)root);
        
        std::string displayName = node.methodName;
        if (ImGui::TreeNode(displayName.c_str()))
        {
            ImGui::Text("Pointer: %s", Inspector::FormatPointer(node.methodPointer).c_str());
            ImGui::Text("Call Count: %llu", node.callCount);
            ImGui::Text("Avg Time: %.4f ms", node.avgTimeMs);
            ImGui::Text("Callees: %zu", node.callees.size());
            ImGui::Text("Callers: %zu", node.callers.size());
            
            if (!node.callees.empty())
            {
                if (ImGui::TreeNode("Callees"))
                {
                    for (uintptr_t callee : node.callees)
                    {
                        auto calleeIt = g_InspectorState.callGraph.find(callee);
                        if (calleeIt != g_InspectorState.callGraph.end())
                        {
                            ImGui::BulletText("%s", calleeIt->second.methodName.c_str());
                        }
                    }
                    ImGui::TreePop();
                }
            }
            
            ImGui::TreePop();
        }
        
        ImGui::PopID();
    }
    
    ImGui::EndChild();
    
    // Graph statistics
    ImGui::Separator();
    ImGui::Text("Graph Statistics:");
    ImGui::Text("Total Nodes: %zu", g_InspectorState.callGraph.size());
    
    size_t totalEdges = 0;
    for (const auto& [ptr, node] : g_InspectorState.callGraph)
        totalEdges += node.callees.size();
    ImGui::Text("Total Edges: %zu", totalEdges);
    ImGui::Text("Root Nodes: %zu", g_InspectorState.callGraphRoots.size());
}

static void RenderSmartDiscoveryTab()
{
    ImGui::Spacing();
    
    ImGui::Text("Smart Method Discovery");
    ImGui::SameLine();
    HelpMarker("Automatically discover important methods and patterns");
    
    ImGui::Separator();
    
    ImGui::Checkbox("Auto Discover", &g_InspectorState.autoDiscoverEnabled);
    
    if (ImGui::Button("Discover Patterns"))
        Inspector::DiscoverPatterns();
    
    ImGui::SameLine();
    if (ImGui::Button("Classify Methods"))
        Inspector::ClassifyMethods();
    
    ImGui::SameLine();
    if (ImGui::Button("Auto-Tag Methods"))
        Inspector::AutoTagMethods();
    
    ImGui::Separator();
    
    // Indexing progress
    if (g_IndexingInProgress)
    {
        ImGui::Text("Indexing Methods: %.1f%%", g_IndexingProgress * 100.0f);
        ImGui::ProgressBar(g_IndexingProgress, ImVec2(-1, 20));
    }
    else if (g_InspectorState.methodIndexBuilt)
    {
        ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "Method Index Ready");
        ImGui::Text("Total Methods Indexed: %zu", g_InspectorState.enhancedMethodCache.size());
        ImGui::Text("Unique Method Names: %zu", g_InspectorState.methodNameIndex.size());
    }
    
    ImGui::Separator();
    
    // Discovered patterns
    ImGui::Text("Discovered Patterns (%zu):", g_InspectorState.discoveredPatterns.size());
    
    ImGui::BeginChild("Patterns", ImVec2(0, 300), true);
    
    for (size_t i = 0; i < g_InspectorState.discoveredPatterns.size(); i++)
    {
        const auto& pattern = g_InspectorState.discoveredPatterns[i];
        
        ImGui::PushID((int)i);
        
        std::string header = pattern.patternName + " (" + std::to_string(pattern.methods.size()) + " methods)";
        if (ImGui::TreeNode(header.c_str()))
        {
            ImGui::Text("Confidence: %.1f%%", pattern.confidence * 100.0f);
            ImGui::Text("Description: %s", pattern.description.c_str());
            
            if (!pattern.methods.empty())
            {
                ImGui::Text("Methods:");
                ImGui::BeginChild("PatternMethods", ImVec2(0, 150), true);
                
                for (uintptr_t ptr : pattern.methods)
                {
                    auto it = g_InspectorState.enhancedMethodCache.find(ptr);
                    if (it != g_InspectorState.enhancedMethodCache.end())
                    {
                        ImGui::BulletText("%s", it->second.name.c_str());
                        
                        if (ImGui::IsItemHovered())
                        {
                            ImGui::BeginTooltip();
                            ImGui::Text("Signature: %s", it->second.GetSignature().c_str());
                            ImGui::Text("Calls: %llu", Inspector::GetMethodCallCount(ptr));
                            ImGui::EndTooltip();
                        }
                    }
                }
                
                ImGui::EndChild();
            }
            
            if (ImGui::Button("Create Hook Group"))
            {
                Inspector::CreateHookGroup(pattern.patternName, pattern.methods);
            }
            
            ImGui::TreePop();
        }
        
        ImGui::PopID();
    }
    
    ImGui::EndChild();
    
    ImGui::Separator();
    
    // Important methods
    ImGui::Text("Most Important Methods:");
    
    static float importanceThreshold = 0.5f;
    ImGui::SliderFloat("Importance Threshold", &importanceThreshold, 0.0f, 1.0f);
    
    auto importantMethods = Inspector::FindImportantMethods(importanceThreshold);
    
    ImGui::BeginChild("ImportantMethods", ImVec2(0, 200), true);
    
    for (uintptr_t ptr : importantMethods)
    {
        auto it = g_InspectorState.enhancedMethodCache.find(ptr);
        if (it == g_InspectorState.enhancedMethodCache.end())
            continue;
        
        const auto& method = it->second;
        
        ImGui::Text("%s (%.2f)", method.name.c_str(), method.importanceScore);
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "- %s", 
                           Inspector::ClassificationToString(method.classification).c_str());
    }
    
    ImGui::EndChild();
}

static void RenderPerformanceTab()
{
    ImGui::Spacing();
    
    ImGui::Text("Performance Monitoring");
    ImGui::SameLine();
    HelpMarker("Track method performance and overhead");
    
    ImGui::Separator();
    
    // Overall stats
    ImGui::Text("Overall Statistics:");
    ImGui::Text("Avg Frame Time: %.2f ms", g_InspectorState.perfStats.avgFrameTime);
    ImGui::Text("Total Hooks Executed: %llu", g_InspectorState.perfStats.totalHooksExecuted);
    ImGui::Text("Hook Overhead: %.4f ms", g_InspectorState.perfStats.totalHookOverheadMs);
    
    ImGui::Separator();
    
    // Top slow methods
    ImGui::Text("Slowest Methods (Top 20):");
    
    ImGui::BeginChild("SlowMethods", ImVec2(0, 300), true);
    ImGui::Columns(4, "slow_methods", true);
    ImGui::Text("Method"); ImGui::NextColumn();
    ImGui::Text("Avg Time (ms)"); ImGui::NextColumn();
    ImGui::Text("Total Calls"); ImGui::NextColumn();
    ImGui::Text("Total Time (ms)"); ImGui::NextColumn();
    ImGui::Separator();
    
    auto slowMethods = Inspector::GetTopSlowMethods(20);
    
    for (const auto& [ptr, avgTime] : slowMethods)
    {
        std::string methodName = Inspector::FormatPointer(ptr);
        auto it = g_InspectorState.enhancedMethodCache.find(ptr);
        
        if (it != g_InspectorState.enhancedMethodCache.end())
            methodName = it->second.name;
        
        uint64_t callCount = Inspector::GetMethodCallCount(ptr);
        double totalTime = avgTime * callCount;
        
        // Color based on total time
        if (totalTime > 10.0)
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.3f, 0.3f, 1.0f));
        else if (totalTime > 1.0)
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 0.3f, 1.0f));
        
        ImGui::Text("%s", methodName.c_str()); ImGui::NextColumn();
        ImGui::Text("%.4f", avgTime); ImGui::NextColumn();
        ImGui::Text("%llu", callCount); ImGui::NextColumn();
        ImGui::Text("%.2f", totalTime); ImGui::NextColumn();
        
        if (totalTime > 1.0)
            ImGui::PopStyleColor();
    }
    
    ImGui::Columns(1);
    ImGui::EndChild();
    
    ImGui::Separator();
    
    // Thread statistics
    ImGui::Text("Thread Call Distribution:");
    
    std::unordered_map<uint32_t, uint64_t> threadTotals;
    {
        std::lock_guard<std::mutex> lock(g_InspectorState.callRecordMutex);
        for (const auto& [ptr, metrics] : g_InspectorState.methodCallMetrics)
        {
            for (const auto& [tid, count] : metrics.threadCallCounts)
            {
                threadTotals[tid] += count;
            }
        }
    }
    
    ImGui::BeginChild("ThreadStats", ImVec2(0, 150), true);
    
    for (const auto& [tid, count] : threadTotals)
    {
        ImGui::Text("Thread %u: %llu calls", tid, count);
    }
    
    ImGui::EndChild();
}

static void RenderHookGroupsTab()
{
    ImGui::Spacing();
    
    ImGui::Text("Hook Groups");
    ImGui::SameLine();
    HelpMarker("Group multiple hooks together for batch operations");
    
    ImGui::Separator();
    
    // Create new group
    static char newGroupName[256] = "";
    ImGui::Text("Create Group:");
    ImGui::PushItemWidth(300);
    ImGui::InputText("##NewGroupName", newGroupName, sizeof(newGroupName));
    ImGui::PopItemWidth();
    
    ImGui::SameLine();
    if (ImGui::Button("Create from Selected"))
    {
        // Would need to track selected methods
    }
    
    ImGui::Separator();
    
    // List groups
    ImGui::Text("Hook Groups (%zu):", g_InspectorState.hookGroups.size());
    
    ImGui::BeginChild("HookGroups", ImVec2(0, 300), true);
    
    for (size_t i = 0; i < g_InspectorState.hookGroups.size(); i++)
    {
        auto& group = g_InspectorState.hookGroups[i];
        
        ImGui::PushID((int)i);
        
        std::string header = group.name + " (" + std::to_string(group.methodPointers.size()) + " methods)";
        
        ImVec4 color = group.enabled ? ImVec4(0.0f, 1.0f, 0.0f, 1.0f) : ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
        ImGui::PushStyleColor(ImGuiCol_Text, color);
        
        if (ImGui::TreeNode(header.c_str()))
        {
            ImGui::PopStyleColor();
            
            // Group controls
            if (group.enabled)
            {
                if (ImGui::Button("Disable Group"))
                    Inspector::DisableHookGroup(group.name);
            }
            else
            {
                if (ImGui::Button("Enable Group"))
                    Inspector::EnableHookGroup(group.name);
            }
            
            ImGui::SameLine();
            if (ImGui::Button("Remove Group"))
            {
                Inspector::RemoveHookGroup(group.name);
                ImGui::TreePop();
                ImGui::PopID();
                break;
            }
            
            // Return value override
            ImGui::Text("Return Value Override:");
            static char groupReturnBuffer[256];
            strcpy_s(groupReturnBuffer, group.returnValueOverride.c_str());
            
            ImGui::PushItemWidth(300);
            if (ImGui::InputText("##GroupReturnValue", groupReturnBuffer, sizeof(groupReturnBuffer)))
            {
                group.returnValueOverride = groupReturnBuffer;
            }
            ImGui::PopItemWidth();
            
            ImGui::SameLine();
            if (ImGui::Button("Apply"))
                Inspector::SetGroupReturnValue(group.name, group.returnValueOverride);
            
            // Method list
            ImGui::Text("Methods in group:");
            ImGui::BeginChild("GroupMethods", ImVec2(0, 150), true);
            
            for (uintptr_t ptr : group.methodPointers)
            {
                auto it = g_InspectorState.enhancedMethodCache.find(ptr);
                if (it != g_InspectorState.enhancedMethodCache.end())
                {
                    ImGui::BulletText("%s", it->second.name.c_str());
                }
                else
                {
                    ImGui::BulletText("%s", Inspector::FormatPointer(ptr).c_str());
                }
            }
            
            ImGui::EndChild();
            
            ImGui::TreePop();
        }
        else
        {
            ImGui::PopStyleColor();
        }
        
        ImGui::PopID();
    }
    
    ImGui::EndChild();
}