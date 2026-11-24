#pragma once

#include <Windows.h>
#include <d3d11.h>
#include <cstdint>
#include "game/il2cpp.h"
#include "game/vec.h"
#include "game/vec2.h"

struct List;
class PlayerRoot;

extern bool show_menu;

namespace mem
{

    inline bool IsReadablePointer(const void *ptr) noexcept
    {
        if (!ptr)
            return false;

        MEMORY_BASIC_INFORMATION mbi{};
        if (!VirtualQuery(ptr, &mbi, sizeof(mbi)))
            return false;

        if (mbi.State != MEM_COMMIT)
            return false;

        DWORD prot = mbi.Protect & 0xFF;

        return !(prot & (PAGE_NOACCESS | PAGE_GUARD));
    }

    inline bool IsValidPointer(void *ptr)
    {
        if (ptr == nullptr || ptr == (void *)-1 || ptr == (void *)0xFFFFFFFFFFFFFFFF)
            return false;

        MEMORY_BASIC_INFORMATION mbi;
        if (VirtualQuery(ptr, &mbi, sizeof(mbi)) == 0)
            return false;

        if (mbi.State != MEM_COMMIT)
            return false;

        if (mbi.Protect == PAGE_NOACCESS || mbi.Protect == 0)
            return false;

        return true;
    }

    inline bool IsProbablyValidPtr(uintptr_t ptr)
    {
        if (!ptr || ptr < 0x10000)
            return false;

        MEMORY_BASIC_INFORMATION mbi{};
        if (!VirtualQuery((void *)ptr, &mbi, sizeof(mbi)))
            return false;

        if (mbi.State != MEM_COMMIT)
            return false;

        if (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD))
            return false;

        return true;
    }

    template <typename T>
    __forceinline bool SafeRead(uintptr_t addr, T &out)
    {
        if (!addr)
            return false;

        __try
        {
            out = *(volatile T *)addr;
            return true;
        }
        __except (EXCEPTION_EXECUTE_HANDLER)
        {
            return false;
        }
    }

    template <typename T>
    bool SafeGet(uintptr_t ptr, T &out)
    {
        if (!IsProbablyValidPtr(ptr))
            return false;
        if (!IsReadablePointer((void *)ptr))
            return false;
        if (!IsValidPointer((void *)ptr))
            return false;

        return SafeRead(ptr, out);
    }

    template <typename T>
    T read(uintptr_t address)
    {
        __try
        {
            return *(T *)address;
        }
        __except (EXCEPTION_EXECUTE_HANDLER)
        {
            return T();
        }
    }

    template <typename T>
    void write(uintptr_t address, T value)
    {
        __try
        {
            *(T *)address = value;
        }
        __except (EXCEPTION_EXECUTE_HANDLER)
        {
            return;
        }
    }
}

namespace sdk
{
    extern uintptr_t Base;
    extern uintptr_t GameAssembly;
    extern uintptr_t UnityPlayer;

    void mousemove(float tarx, float tary, float X, float Y, int smooth);
}

namespace Offsets
{
    namespace WeaponFire
    {
        extern uintptr_t Raycast;
    }
    extern uintptr_t SetTargetRecoil;
    extern uintptr_t GetMain;
    extern uintptr_t get_position;
    extern int instance;
    extern uintptr_t get_TeamId;
    extern uintptr_t get_IsDead;
    extern uintptr_t get_Health;
    extern uintptr_t get_MaxHealth;
    extern uintptr_t get_HealthPercent;
    extern uintptr_t w2s;
    extern uintptr_t transform;
    extern uintptr_t get_ActiveMobView;
    extern uintptr_t get_position_injected;
    extern uintptr_t SwayUpdate;

    namespace PlayerRoot
    {
        constexpr auto Instance = 0x46F5F08;
        constexpr auto StaticFields = 0xB8;
        constexpr auto MyPlayer = 0x8;
        constexpr auto AllPlayers = 0x18;
        constexpr auto GetActiveMobView = 0x33D2910;
        constexpr auto GetMainCamera = 0x33D3000;
        constexpr auto IsRealPlayer = 0x33D2F20;
        constexpr auto PlayerController = 0xA0;
        constexpr auto PlayerHealth = 0xb8;
        constexpr auto GetTeamId = 0x33D3320;
    }

    namespace PlayerMobView
    {
        constexpr auto GetHeadTransform = 0x54DA60;
    }

    namespace PlayerHealth
    {
        constexpr auto GetHealthPercent = 0x34BAEE0;
    }

    namespace Transform
    {
        inline uintptr_t get_right = 0x2FA9920;
        inline uintptr_t get_up = 0x2FA9B10;
        inline uintptr_t get_forward = 0x2FA8FA0;
        constexpr auto GetPosition = 0x2FA9880;
    }

    namespace Camera
    {
        constexpr auto WorldToScreenPoint = 0x2EE3280;
    }

    namespace Component
    {
        constexpr auto GetTransform = 0x2F71B00;
    }

    namespace Vector3
    {
        constexpr auto GetDistance = 0x2F695C0;
    }
}

namespace vars
{
    extern UINT vps;
    extern Vector2 screen_size;
    extern Vector2 screen_center;
    extern D3D11_VIEWPORT viewport;
    extern bool initil2cpp;
    extern bool nosway;

    // ESP extern bool chams_enabled;
    extern float chams_color_visible[4];
    extern float chams_color_hidden[4];
    extern bool chams_team_check;
    extern bool esp_enabled;
    extern bool esp_box;
    extern bool esp_healthbar;
    extern bool esp_snaplines;
    extern bool esp_distance;
    extern bool esp_names;
    extern float esp_max_distance;
    extern float enemy_color[4];
    extern float team_color[4];
    extern float visible_color[4];

    // Aimbot
    extern bool bullet_track_enabled;
    extern bool bullet_track_ignore_team;
    extern float bullet_track_fov;
    extern int bullet_track_bone;
    extern bool bullet_track_add_spread;
    extern bool aimbot_enabled;
    extern bool aimbot_visible_check;
    extern bool aimbot_draw_fov;
    extern float aimbot_fov;
    extern float aimbot_smooth;
    extern int aimbot_bone;
    extern int aimbot_key;
    extern bool recoileditor;
    extern float recoiledited;

    // Misc
    extern bool no_spread;
    extern bool rapid_fire;
    extern bool unlimited_ammo;
    extern bool speed_hack;
    extern float speed_multiplier;
    extern bool fly_hack;
    extern bool god_mode;

    // Settings
    extern bool stream_proof;
    extern bool auto_save;
}

namespace CombatMaster
{
    template <typename T>
    T ReadMemory(uintptr_t address);

    namespace PlayerRoot
    {
        auto GetStaticFields() -> uintptr_t;
        auto GetMyPlayer() -> uintptr_t;
        auto GetAllPlayers() -> List *;
        auto GetActiveMobView(uintptr_t playerRoot) -> uintptr_t;
        auto GetMainCamera(uintptr_t playerRoot) -> uintptr_t;
        auto IsRealPlayer(uintptr_t playerRoot) -> bool;
        auto GetHealth(uintptr_t playerRoot) -> uintptr_t;
        auto GetController(uintptr_t playerRoot) -> uintptr_t;
        auto GetTeamId(uintptr_t playerRoot) -> int32_t;
    }

    namespace PlayerMobView
    {
        auto GetHeadTransform(uintptr_t playerMobView) -> uintptr_t;
    }

    namespace PlayerHealth
    {
        auto GetPercent(uintptr_t playerHealth) -> float;
    }

    namespace Transform
    {
        auto GetRight(uintptr_t transform) -> UnityVector3;
        auto GetUp(uintptr_t transform) -> UnityVector3;
        auto GetForward(uintptr_t transform) -> UnityVector3;
        auto GetPosition(uintptr_t transform) -> UnityVector3;
    }

    namespace Camera
    {
        auto WorldToScreenPoint(uintptr_t camera, const UnityVector3 &world, UnityVector3 &screen) -> bool;
    }

    namespace Component
    {
        auto GetTransform(uintptr_t component) -> uintptr_t;
    }

    namespace Vector3
    {
        auto GetDistance(const UnityVector3 &a, const UnityVector3 &b) -> float;
    }
}