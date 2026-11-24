#include "includes.h"
#include "overlay/Rendering.hpp"
#include "imgui/Nexa-ExtraLight.h"
#include "imgui/Nexa-Heavy.h"
#include "overlay/Font.h"
#include "game/sdk.h"
#include "overlay/Menu.h"
#include "game/functions.h"
#include "kiero/minhook/include/MinHook.h"
#include "il2cpp_resolver.hpp"
#include "game/Lists.hpp"
#include "game/Callback.hpp"
#include <Utils/VFunc.hpp>
#include <iostream>
#include "game/PaternScan.hpp"
#include <intrin.h>
#include <sstream>
#include <thread>
#include <chrono>
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>
#include <mutex>
#include "FieldFinder.hpp"
#include "Inspector.hpp"
#include "sdk.h"
#include "syscall.h"
#include "hidemodule.h"
#include "ui.h"
using namespace mem;
static std::mutex g_StateMutex;
static bool g_IsCleaningUp = false;
static bool g_ImGuiInitialized = false;

HMODULE NtdllFresh::hOriginalNtdll = NULL;
BYTE *NtdllFresh::pNtdllData = NULL;
DWORD NtdllFresh::ntdllSize = 0;

pNtAllocateVirtualMemory NtAllocateVirtualMemory_f = NULL;
pNtProtectVirtualMemory NtProtectVirtualMemory_f = NULL;
pNtQueryInformationProcess NtQueryInformationProcess_f = NULL;
pNtReadVirtualMemory NtReadVirtualMemory_f = NULL;
pNtWriteVirtualMemory NtWriteVirtualMemory_f = NULL;
pNtClose NtClose_f = NULL;

std::vector<UnityVector3> roots;

inline bool IsValidPointer2(void *ptr)
{
	return ptr != nullptr &&
		   ptr != (void *)-1 &&
		   ptr != (void *)0xFFFFFFFFFFFFFFFF;
}

void PatchAntiDebug()
{
	void *dbgBreak = GetProcAddress(GetModuleHandleA("ntdll.dll"), "DbgUiRemoteBreakin");

	if (dbgBreak)
	{
		DWORD old;
		VirtualProtect(dbgBreak, 1, PAGE_EXECUTE_READWRITE, &old);
		*(BYTE *)dbgBreak = 0xC3; // ret
		VirtualProtect(dbgBreak, 1, old, &old);
	}

	dbgBreak ? printf("[+] Fixed Anti-debug.\n") : printf("[-] Failed fixing Anti-debug.\n");

	void *dbgBreakPoint = GetProcAddress(GetModuleHandleA("ntdll.dll"), "DbgBreakPoint");
	if (dbgBreakPoint)
	{
		DWORD old;
		VirtualProtect(dbgBreakPoint, 1, PAGE_EXECUTE_READWRITE, &old);
		*(BYTE *)dbgBreakPoint = 0xC3; // ret
		VirtualProtect(dbgBreakPoint, 1, old, &old);
		printf("[+] Patched DbgBreakPoint\n");
	}
}

HMODULE waitformodule(const char *module_name)
{
	HMODULE hModule = NULL;
	bool printed = false;

	while ((hModule = GetModuleHandleA(module_name)) == NULL)
	{
		if (!printed)
		{
			printf("[INFO] Waiting for module: %s...\n", module_name);
			printed = true;
		}

		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}

	printf("[OK] Found module: %s\n", module_name);
	printf("[INFO] Base address of %s: 0x%p\n", module_name, hModule);
	return hModule;
}

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

Present oPresent;
HWND window = NULL;
WNDPROC oWndProc;
ID3D11Device *pDevice = NULL;
ID3D11DeviceContext *pContext = NULL;
ID3D11RenderTargetView *mainRenderTargetView = NULL;

void CreateConsole()
{
	AllocConsole();
	AttachConsole(GetCurrentProcessId());
	SetConsoleTitle("Combat Master Internal");
	FILE *f;
	freopen_s(&f, "CONOUT$", "w", stdout);
}

void initvars()
{
	if (IL2CPP::Initialize(true))
	{
		printf("[ DEBUG ] Il2Cpp initialized\n");
	}
	else
	{
		printf("[ DEBUG ] Il2Cpp initialize failed, quitting...\n");
		Sleep(300);
		exit(0);
	}
	sdk::Base = (uintptr_t)GetModuleHandleA(NULL);
	printf("[ DEBUG ] Base Address: 0x%llX\n", sdk::Base);
	sdk::GameAssembly = (uintptr_t)GetModuleHandleA("Project.dll");
	printf("[ DEBUG ] Project.dll Base Address: 0x%llX\n", sdk::GameAssembly);
	sdk::UnityPlayer = (uintptr_t)GetModuleHandleA("Engine.dll");
	printf("[ DEBUG ] Engine.dll Base Address: 0x%llX\n", sdk::UnityPlayer);
	printf("\n");
}

void Log(uintptr_t address, const char *name)
{
	printf("[ LOG ] %s: 0x%llX\n", name, address);
}

#define DEBUG

bool find_sigs()
{
	try
	{
		Unity::il2cppClass *PlayerMovementClass = IL2CPP::Class::Find("CombatMaster.Battle.Gameplay.Player.PlayerMovement");

		Offsets::SetTargetRecoil = (uintptr_t)IL2CPP::Class::Utils::GetMethodPointer(PlayerMovementClass, "SetTargetRecoil");

		Unity::il2cppClass *WeaponSwayClass = IL2CPP::Class::Find("CombatMaster.View.Battle.WeaponSway");
		if (WeaponSwayClass)
		{
			Offsets::SwayUpdate = (uintptr_t)IL2CPP::Class::Utils::GetMethodPointer(WeaponSwayClass, "Update");
		}

#ifdef DEBUG
		Log(Offsets::SetTargetRecoil - sdk::GameAssembly, "SetTargetRecoil");

		Log(Offsets::SwayUpdate - sdk::GameAssembly, "WeaponSway.Update");
#endif

		return true;
	}
	catch (...)
	{
		printf("[-] Exception in find_sigs\n");
		return false;
	}
}

void EnableHooks()
{
	try
	{

		if (MH_CreateHook(
				reinterpret_cast<LPVOID>(Offsets::SwayUpdate),
				&Functions::SwayUpdate_hk,
				reinterpret_cast<LPVOID *>(&Functions::oWeaponSwayUpdate)) == MH_OK)
		{
			MH_EnableHook(reinterpret_cast<LPVOID>(Offsets::SwayUpdate));
			printf("[+] WeaponSwayUpdate hook enabled\n");
		}

		if (MH_CreateHook(
				reinterpret_cast<LPVOID>(Offsets::SetTargetRecoil),
				&Functions::SetTargetRecoil_hk,
				reinterpret_cast<LPVOID *>(&Functions::oSetTargetRecoil)) == MH_OK)
		{
			MH_EnableHook(reinterpret_cast<LPVOID>(Offsets::SetTargetRecoil));
			printf("[+] SetTargetRecoil hook enabled\n");
		}
	}
	catch (...)
	{
		printf("[-] Exception in EnableHooks\n");
	}
}

void CleanupImGui()
{
	std::lock_guard<std::mutex> lock(g_StateMutex);

	if (!g_ImGuiInitialized)
		return;

	try
	{
		ImGui_ImplDX11_Shutdown();
		ImGui_ImplWin32_Shutdown();
		ImGui::DestroyContext();
		g_ImGuiInitialized = false;
		printf("[+] ImGui cleaned up\n");
	}
	catch (...)
	{
		printf("[-] Exception during ImGui cleanup\n");
	}
}

void CleanupDirectX()
{
	std::lock_guard<std::mutex> lock(g_StateMutex);

	try
	{
		if (mainRenderTargetView)
		{
			mainRenderTargetView->Release();
			mainRenderTargetView = NULL;
		}

		if (pContext)
		{
			pContext->Release();
			pContext = NULL;
		}

		if (pDevice)
		{
			pDevice->Release();
			pDevice = NULL;
		}

		printf("[+] DirectX cleaned up\n");
	}
	catch (...)
	{
		printf("[-] Exception during DirectX cleanup\n");
	}
}

void InitImGui()
{
	try
	{
		if (g_ImGuiInitialized)
			return;

		ImGui::CreateContext();
		ImGuiIO &io = ImGui::GetIO();
		io.ConfigFlags = ImGuiConfigFlags_NoMouseCursorChange;
		ImGui_ImplWin32_Init(window);
		ImGui_ImplDX11_Init(pDevice, pContext);

		ImFontConfig font_cfg;
		ImGui::GetIO().Fonts->AddFontFromMemoryTTF(
			(void *)NexaHeavy,
			sizeof(NexaHeavy),
			18.5f,
			&font_cfg,
			ImGui::GetIO().Fonts->GetGlyphRangesChineseFull());

		ImGui::GetIO().Fonts->Build();

		g_ImGuiInitialized = true;
		printf("[+] ImGui initialized\n");
	}
	catch (...)
	{
		printf("[-] Exception during ImGui initialization\n");
		g_ImGuiInitialized = false;
	}
}

LRESULT __stdcall WndProc(const HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if (ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam))
		return true;
	return CallWindowProcA(oWndProc, hWnd, uMsg, wParam, lParam);
}

bool init = false;

void EspLoop(IDXGISwapChain *pSwapChain, UINT SyncInterval, UINT Flags)
{
	std::lock_guard<std::mutex> lock(g_StateMutex);

	if (g_IsCleaningUp)
		return;

	if (!vars::esp_enabled && !vars::aimbot_enabled)
		return;

	try
	{
		auto testPlayer = CombatMaster::PlayerRoot::GetMyPlayer();
		if (!IsValidPointer2((void *)testPlayer))
			return;
	}
	catch (...)
	{
		return;
	}
	try
	{
		const auto myPlayerRoot = CombatMaster::PlayerRoot::GetMyPlayer();
		if (!IsValidPointer2((void *)myPlayerRoot))
			return;

		const auto myMainCamera = CombatMaster::PlayerRoot::GetMainCamera(myPlayerRoot);
		if (!myMainCamera || !IsValidPointer2((void *)myMainCamera))
			return;

		const auto myPlayerTeamId = CombatMaster::PlayerRoot::GetTeamId(myPlayerRoot);

		const auto myActiveMobView = CombatMaster::PlayerRoot::GetActiveMobView(myPlayerRoot);
		if (!IsValidPointer2((void *)myActiveMobView))
			return;

		const auto myPlayerControllerTransform = CombatMaster::PlayerMobView::GetHeadTransform(myActiveMobView);
		if (!IsValidPointer2((void *)myPlayerControllerTransform))
			return;

		UnityVector3 myPlayerControllerPosition = CombatMaster::Transform::GetPosition(myPlayerControllerTransform);

		const auto allPlayers = CombatMaster::PlayerRoot::GetAllPlayers();
		roots.clear();
		if (!allPlayers || !allPlayers->items || !allPlayers->items->m_Items)
			return;

		int count = allPlayers->size;
		if (count <= 0 || count > 200)
			return;

		std::vector<uintptr_t> players;
		players.reserve(count);

		for (int i = 0; i < count; i++)
		{
			uintptr_t p = allPlayers->items->m_Items[i];
			if (IsValidPointer2((void *)p))
				players.push_back(p);
		}

		ImDrawList *drawList = ImGui::GetBackgroundDrawList();
		if (!IsValidPointer2(drawList))
			return;

		roots.reserve(players.size());

		for (uintptr_t playerRoot : players)
		{
			if (g_IsCleaningUp)
				break;

			if (playerRoot == (uintptr_t)myPlayerRoot)
				continue;

			uintptr_t playerHealth = CombatMaster::PlayerRoot::GetHealth(playerRoot);
			if (!IsValidPointer2((void *)playerHealth))
				continue;

			uintptr_t activeMobView = CombatMaster::PlayerRoot::GetActiveMobView(playerRoot);
			if (!IsValidPointer2((void *)activeMobView))
				continue;

			float healthPercent = CombatMaster::PlayerHealth::GetPercent(playerHealth);
			if (healthPercent <= 0.f || healthPercent > 1.f)
				continue;

			ImU32 color = IM_COL32(255, 0, 0, 255);

			int teamId = CombatMaster::PlayerRoot::GetTeamId(playerRoot);
			if (teamId == myPlayerTeamId)
				color = IM_COL32(0, 255, 0, 255);

			uintptr_t headTransform = CombatMaster::PlayerMobView::GetHeadTransform(activeMobView);
			if (!IsValidPointer2((void *)headTransform))
				continue;

			UnityVector3 headPosition = CombatMaster::Transform::GetPosition(headTransform);
			headPosition.y += 0.2f;

			UnityVector3 footPosition = headPosition;
			footPosition.y -= 1.6f;

			UnityVector3 headScreenPosition = {};
			UnityVector3 footScreenPosition = {};

			bool w2sHead = CombatMaster::Camera::WorldToScreenPoint(myMainCamera, headPosition, headScreenPosition);
			bool w2sFoot = CombatMaster::Camera::WorldToScreenPoint(myMainCamera, footPosition, footScreenPosition);

			if (!w2sHead || !w2sFoot)
				continue;

			if (headScreenPosition.z < 0 || footScreenPosition.z < 0)
				continue;

			float distance = CombatMaster::Vector3::GetDistance(myPlayerControllerPosition, footPosition);

			if (distance > 150.f)
				continue;

			roots.push_back(headScreenPosition);

			float h = footScreenPosition.y - headScreenPosition.y;
			if (h <= 0)
				continue;

			float w = fabsf(h / 3.8f);

			if (vars::esp_box)
			{
				drawList->AddLine(ImVec2(footScreenPosition.x - w, footScreenPosition.y),
								  ImVec2(footScreenPosition.x + w, footScreenPosition.y), color, 1.5f);
				drawList->AddLine(ImVec2(footScreenPosition.x - w, footScreenPosition.y - h),
								  ImVec2(footScreenPosition.x + w, footScreenPosition.y - h), color, 1.5f);
				drawList->AddLine(ImVec2(footScreenPosition.x - w, footScreenPosition.y),
								  ImVec2(footScreenPosition.x - w, footScreenPosition.y - h), color, 1.5f);
				drawList->AddLine(ImVec2(footScreenPosition.x + w, footScreenPosition.y),
								  ImVec2(footScreenPosition.x + w, footScreenPosition.y - h), color, 1.5f);
			}

			if (vars::esp_distance)
			{
				char distanceString[32] = {};
				sprintf_s(distanceString, "%.1fm", distance);
				drawList->AddText(ImVec2(footScreenPosition.x - 15, footScreenPosition.y + 5),
								  IM_COL32_WHITE, distanceString);
			}

			if (vars::esp_healthbar)
			{
				float barHeight = h;
				float barWidth = 4.0f;
				float healthHeight = barHeight * healthPercent;

				drawList->AddRectFilled(
					ImVec2(footScreenPosition.x - w - barWidth - 2, footScreenPosition.y - h),
					ImVec2(footScreenPosition.x - w - 2, footScreenPosition.y),
					IM_COL32(0, 0, 0, 180));

				drawList->AddRectFilled(
					ImVec2(footScreenPosition.x - w - barWidth - 2, footScreenPosition.y - healthHeight),
					ImVec2(footScreenPosition.x - w - 2, footScreenPosition.y),
					IM_COL32(0, 255, 0, 200));
			}

			if (vars::esp_snaplines)
			{
				drawList->AddLine(
					ImVec2(vars::screen_center.x, vars::screen_size.y),
					ImVec2(footScreenPosition.x, footScreenPosition.y),
					color, 1.0f);
			}
		}

		if (vars::aimbot_enabled && GetAsyncKeyState(VK_LBUTTON))
		{
			float MaxDist = FLT_MAX;
			UnityVector3 screenCenter = {};
			screenCenter.x = vars::screen_center.x;
			screenCenter.y = vars::screen_center.y;

			UnityVector3 closestVec = {};

			for (const auto &head : roots)
			{
				float num = screenCenter.x - head.x;
				float num2 = screenCenter.y - head.y;
				float dist = sqrtf(num * num + num2 * num2);

				if (dist < MaxDist && dist <= vars::aimbot_fov)
				{
					MaxDist = dist;
					closestVec = head;
				}
			}

			if (closestVec.x != 0 && closestVec.y != 0)
			{
				float aimSpeed = vars::aimbot_smooth;
				float targetX = (closestVec.x - screenCenter.x) / aimSpeed;
				float targetY = (closestVec.y - screenCenter.y) / aimSpeed;
				roots.clear();
				mouse_event(MOUSEEVENTF_MOVE, (DWORD)targetX, (DWORD)targetY, NULL, NULL);
			}
		}
	}
	catch (...)
	{
		printf("[-] Exception in Fnc\n");
	}
}

HRESULT __stdcall hkPresent(IDXGISwapChain *pSwapChain, UINT SyncInterval, UINT Flags)
{
	if (g_IsCleaningUp)
		return oPresent(pSwapChain, SyncInterval, Flags);

	thread_local void *il2cppThread = nullptr;

	try
	{
		if (!il2cppThread)
			il2cppThread = IL2CPP::Thread::Attach(IL2CPP::Domain::Get());
	}
	catch (...)
	{
		return oPresent(pSwapChain, SyncInterval, Flags);
	}

	if (!init)
	{
		try
		{
			if (SUCCEEDED(pSwapChain->GetDevice(__uuidof(ID3D11Device), (void **)&pDevice)))
			{
				pDevice->GetImmediateContext(&pContext);
				if (!pContext)
					return oPresent(pSwapChain, SyncInterval, Flags);

				DXGI_SWAP_CHAIN_DESC sd;
				pSwapChain->GetDesc(&sd);
				window = sd.OutputWindow;

				if (!window)
					return oPresent(pSwapChain, SyncInterval, Flags);

				ID3D11Texture2D *pBackBuffer = NULL;
				if (SUCCEEDED(pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID *)&pBackBuffer)))
				{
					if (SUCCEEDED(pDevice->CreateRenderTargetView(pBackBuffer, NULL, &mainRenderTargetView)))
					{
						oWndProc = (WNDPROC)SetWindowLongPtr(window, GWLP_WNDPROC, (LONG_PTR)WndProc);
						InitImGui();
						init = true;
						printf("[+] D3D11 hook initialized successfully\n");
					}
					pBackBuffer->Release();
				}
			}
			else
				return oPresent(pSwapChain, SyncInterval, Flags);
		}
		catch (...)
		{
			printf("[-] Exception during D3D11 initialization\n");
			return oPresent(pSwapChain, SyncInterval, Flags);
		}
	}

	if (sdk::GameAssembly && vars::initil2cpp && g_ImGuiInitialized && !g_IsCleaningUp)
	{
		try
		{
			pContext->RSGetViewports(&vars::vps, &vars::viewport);
			vars::screen_size = {vars::viewport.Width, vars::viewport.Height};
			vars::screen_center = {vars::viewport.Width / 2.0f, vars::viewport.Height / 2.0f};

			ImGui_ImplDX11_NewFrame();
			ImGui_ImplWin32_NewFrame();
			ImGui::NewFrame();

			POINT mousePos;
			GetCursorPos(&mousePos);
			ScreenToClient(window, &mousePos);

			if (show_menu)
			{
				ColorsStlyes();

				const ImVec2 window_size = ImVec2(800, 500);
				ImGui::SetNextWindowSize(window_size, ImGuiCond_Once);
				ImGui::Begin("Cm Internal", nullptr, ImGuiWindowFlags_NoBringToFrontOnFocus);
				ImGui::BeginTabBar("MainTabBar", ImGuiTabBarFlags_None);

				if (ImGui::BeginTabItem("ESP"))
				{
					float full_width = ImGui::GetContentRegionAvail().x;
					ImGui::Spacing();
					float child_width = (full_width - ImGui::GetStyle().ItemSpacing.x) * 0.5f;

					ImGui::BeginChild("ESP_Left", ImVec2(child_width, 0), true);
					{
						ImGui::Checkbox("Enable ESP", &vars::esp_enabled);
						ImGui::Checkbox("Box ESP", &vars::esp_box);
						ImGui::Checkbox("Health Bar", &vars::esp_healthbar);
						ImGui::Checkbox("Snaplines", &vars::esp_snaplines);
						ImGui::Checkbox("Distance", &vars::esp_distance);
						ImGui::Checkbox("Player Names", &vars::esp_names);
					}
					ImGui::EndChild();

					ImGui::SameLine();

					ImGui::BeginChild("ESP_Right", ImVec2(child_width, 0), true);
					{
						ImGui::SliderFloat("Max ESP Distance", &vars::esp_max_distance, 0.0f, 500.0f);
						ImGui::ColorEdit4("Enemy Color", vars::enemy_color);
						ImGui::ColorEdit4("Team Color", vars::team_color);
						ImGui::ColorEdit4("Visible Color", vars::visible_color);
					}
					ImGui::EndChild();

					ImGui::EndTabItem();
				}

				if (ImGui::BeginTabItem("Aimbot"))
				{
					float full_width = ImGui::GetContentRegionAvail().x;
					ImGui::Spacing();
					float child_width = (full_width - ImGui::GetStyle().ItemSpacing.x) * 0.5f;

					ImGui::BeginChild("AIM_Left", ImVec2(child_width, 0), true);
					{
						ImGui::Checkbox("Enable Aimbot", &vars::aimbot_enabled);
						ImGui::Checkbox("Visible Check", &vars::aimbot_visible_check);
						ImGui::Checkbox("Draw FOV", &vars::aimbot_draw_fov);
						ImGui::SliderFloat("Aimbot FOV", &vars::aimbot_fov, 10.0f, 500.0f);
						ImGui::SliderFloat("Aimbot Smooth", &vars::aimbot_smooth, 1.0f, 20.0f);
					}
					ImGui::EndChild();

					ImGui::SameLine();

					ImGui::BeginChild("AIM_Right", ImVec2(child_width, 0), true);
					{
						ImGui::Combo("Bone", &vars::aimbot_bone, "Head\0Neck\0Chest\0Pelvis\0");
						ImGui::Combo("Key", &vars::aimbot_key, "LButton\0RButton\0Shift\0Alt\0");
					}
					ImGui::EndChild();

					ImGui::EndTabItem();
				}

				if (ImGui::BeginTabItem("Misc"))
				{
					float full_width = ImGui::GetContentRegionAvail().x;
					float child_width = (full_width - ImGui::GetStyle().ItemSpacing.x) * 0.5f;

					ImGui::BeginChild("Misc_Left", ImVec2(child_width, 0), true);
					{
						ImGui::Checkbox("No Recoil", &vars::recoileditor);
						if (vars::recoileditor)
						{
							ImGui::SliderFloat("Recoil", &vars::recoiledited, 0.0f, 5.0f);
						}
						ImGui::Checkbox("No Sway", &vars::nosway);
						/*		ImGui::Checkbox("No Spread", &vars::no_spread);
								ImGui::Checkbox("Rapid Fire", &vars::rapid_fire);
								ImGui::Checkbox("Unlimited Ammo", &vars::unlimited_ammo);*/
					}
					ImGui::EndChild();

					ImGui::SameLine();

					ImGui::BeginChild("Misc_Right", ImVec2(child_width, 0), true);
					{
						/*			ImGui::Checkbox("Speed Hack", &vars::speed_hack);
									if (vars::speed_hack)
									{
										ImGui::SliderFloat("Speed Multiplier", &vars::speed_multiplier, 1.0f, 5.0f);
									}
									ImGui::Checkbox("Fly Hack", &vars::fly_hack);
									ImGui::Checkbox("God Mode", &vars::god_mode);*/
					}
					ImGui::EndChild();

					ImGui::EndTabItem();
				}

				if (ImGui::BeginTabItem("Skin Changer"))
				{
					ImGui::Text("Skin Changer (Coming Soon)");
					ImGui::EndTabItem();
				}

				if (ImGui::BeginTabItem("Settings"))
				{
					/*		ImGui::Checkbox("Stream Proof", &vars::stream_proof);
							ImGui::Checkbox("Auto Save Config", &vars::auto_save);

							if (ImGui::Button("Save Config"))
							{
							}
							ImGui::SameLine();
							if (ImGui::Button("Load Config"))
							{
								// Load configuration
							}*/

					ImGui::EndTabItem();
				}

				inspector();

				ImGui::EndTabBar();
				ImGui::End();
			}

			// EspLoop(pSwapChain, SyncInterval, Flags);

			ImGui::Render();

			if (GetAsyncKeyState(VK_INSERT) & 1)
			{
				show_menu = !show_menu;
				ImGui::GetIO().MouseDrawCursor = show_menu;
			}

			pContext->OMSetRenderTargets(1, &mainRenderTargetView, NULL);
			ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
		}
		catch (...)
		{
			printf("[-] Exception in hkPresent render loop\n");
		}
	}

	return oPresent(pSwapChain, SyncInterval, Flags);
}

void initchair()
{

	PatchAntiDebug();
	initvars();

	if (find_sigs())
	{
		EnableHooks();
	}

	kiero::bind(8, (void **)&oPresent, hkPresent);
}

DWORD WINAPI MainThread(LPVOID lpReserved)
{
	CreateConsole();
	system("cls");
	bool init_hook = false;

	while (!init_hook)
	{
		if (kiero::init(kiero::RenderType::D3D11) == kiero::Status::Success)
		{
			initchair();
			vars::initil2cpp = true;
			init_hook = true;
		}
		Sleep(100);
	}

	return 0;
}

void setupmainloop(uint64_t base)
{
	std::thread([base]()
				{
					HMODULE module = waitformodule("Project.dll");

					if (module)
					{
						printf("[DEBUG] Got Module: 0x%llx\n", (uint64_t)module);
						CreateThread(0, 0, MainThread, 0, 0, 0);
					}
					else
					{
						printf("[DEBUG] Failed to get module.\n");
					} })
		.detach();
}

void CleanupAll()
{
	std::lock_guard<std::mutex> lock(g_StateMutex);

	if (g_IsCleaningUp)
		return;

	g_IsCleaningUp = true;
	printf("[!] Starting cleanup...\n");

	try
	{
		if (window && oWndProc)
		{
			SetWindowLongPtr(window, GWLP_WNDPROC, (LONG_PTR)oWndProc);
		}

		if (g_ImGuiInitialized)
		{
			ImGui_ImplDX11_Shutdown();
			ImGui_ImplWin32_Shutdown();
			ImGui::DestroyContext();
			g_ImGuiInitialized = false;
		}

		if (mainRenderTargetView)
		{
			mainRenderTargetView->Release();
			mainRenderTargetView = NULL;
		}

		if (pContext)
		{
			pContext->Release();
			pContext = NULL;
		}

		if (pDevice)
		{
			pDevice->Release();
			pDevice = NULL;
		}

		window = NULL;
		oWndProc = NULL;

		printf("[+] Cleanup completed\n");
	}
	catch (...)
	{
		printf("[-] Exception during cleanup\n");
	}
}

BOOL WINAPI DllMain(HMODULE mod, DWORD reason, LPVOID lpReserved)
{
	if (reason == DLL_PROCESS_ATTACH)
	{
		DisableThreadLibraryCalls(mod);

		SyscallBypass::Initialize();
		setupmainloop((uint64_t)mod);

		HideAllMemoryRegions(mod);
		RemovePeHeader(mod);
		UnlinkModuleFromPEB(mod);
		HideCurrentThread();
	}
	else if (reason == DLL_PROCESS_DETACH)
	{
		CleanupAll();
	}

	return TRUE;
}