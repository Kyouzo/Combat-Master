#include "sdk.h"
#include "imgui/imgui.h" // ADD THIS LINE
bool show_menu = true;

namespace sdk
{
    uintptr_t Base = 0;
    uintptr_t GameAssembly = 0;
    uintptr_t UnityPlayer = 0;

    void mousemove(float tarx, float tary, float X, float Y, int smooth)
    {
        float ScreenCenterX = (X / 2);
        float ScreenCenterY = (Y / 2);
        float TargetX = 0;
        float TargetY = 0;

        smooth = smooth + 3;

        if (tarx != 0)
        {
            if (tarx > ScreenCenterX)
            {
                TargetX = -(ScreenCenterX - tarx);
                TargetX /= smooth;
                if (TargetX + ScreenCenterX > ScreenCenterX * 2)
                    TargetX = 0;
            }

            if (tarx < ScreenCenterX)
            {
                TargetX = tarx - ScreenCenterX;
                TargetX /= smooth;
                if (TargetX + ScreenCenterX < 0)
                    TargetX = 0;
            }
        }

        if (tary != 0)
        {
            if (tary > ScreenCenterY)
            {
                TargetY = -(ScreenCenterY - tary);
                TargetY /= smooth;
                if (TargetY + ScreenCenterY > ScreenCenterY * 2)
                    TargetY = 0;
            }

            if (tary < ScreenCenterY)
            {
                TargetY = tary - ScreenCenterY;
                TargetY /= smooth;
                if (TargetY + ScreenCenterY < 0)
                    TargetY = 0;
            }
        }
        mouse_event(MOUSEEVENTF_MOVE, static_cast<DWORD>(TargetX), static_cast<DWORD>(TargetY), NULL, NULL);
    }
}

namespace Offsets
{
    namespace WeaponFire
    {
        uintptr_t Raycast = 0x0;
    }
    uintptr_t SetTargetRecoil = 0x0;
    uintptr_t GetMain = 0x0;
    uintptr_t get_position = 0x0;
    uintptr_t SwayUpdate = 0x0;
    int instance = 0x0;
    uintptr_t get_TeamId = 0x0;
    uintptr_t get_IsDead = 0x0;
    uintptr_t get_Health = 0x0;
    uintptr_t get_MaxHealth = 0x0;
    uintptr_t get_HealthPercent = 0x0;
    uintptr_t w2s = 0x0;
    uintptr_t transform = 0x0;
    uintptr_t get_ActiveMobView = 0x0;
    uintptr_t get_position_injected = 0;
}

namespace vars
{
    UINT vps = 1;
    Vector2 screen_size = {0, 0};
    Vector2 screen_center = {0, 0};
    D3D11_VIEWPORT viewport = {};
    bool initil2cpp = false;

    // ESP
    bool esp_enabled = false;
    bool esp_box = true;
    bool esp_healthbar = true;
    bool esp_snaplines = false;
    bool esp_distance = true;
    bool esp_names = false;
    float esp_max_distance = 150.0f;
    float enemy_color[4] = {1.0f, 0.0f, 0.0f, 1.0f};
    float team_color[4] = {0.0f, 1.0f, 0.0f, 1.0f};
    float visible_color[4] = {1.0f, 1.0f, 0.0f, 1.0f};
    bool bullet_track_enabled = false;
    bool bullet_track_ignore_team = true;
    float bullet_track_fov = 200.0f;
    int bullet_track_bone = 0; // 0=Head, 1=Neck, 2=Chest, 3=Pelvis
    bool bullet_track_add_spread = false;
    // Aimbot
    bool aimbot_enabled = false;
    bool aimbot_visible_check = true;
    bool aimbot_draw_fov = true;
    float aimbot_fov = 150.0f;
    float aimbot_smooth = 5.0f;
    int aimbot_bone = 0;
    int aimbot_key = 0;
    bool recoileditor = false;
    float recoiledited = 0.0f;

    // Misc
    bool no_spread = false;
    bool nosway = false;
    bool rapid_fire = false;
    bool unlimited_ammo = false;
    bool speed_hack = false;
    float speed_multiplier = 1.5f;
    bool fly_hack = false;
    bool god_mode = false;

    // Settings
    bool stream_proof = false;
    bool auto_save = true;
}

namespace CombatMaster
{
    template <typename T>
    T ReadMemory(uintptr_t address)
    {
        return *(T *)(address);
    }

    namespace PlayerRoot
    {
        auto GetStaticFields() -> uintptr_t
        {
            uintptr_t instance = *(uintptr_t *)(sdk::GameAssembly + Offsets::PlayerRoot::Instance);
            if (!instance)
                return NULL;

            uintptr_t staticFields = *(uintptr_t *)(instance + Offsets::PlayerRoot::StaticFields);
            return staticFields;
        }

        auto GetMyPlayer() -> uintptr_t
        {
            uintptr_t staticFields = GetStaticFields();
            if (!staticFields)
                return NULL;

            return ReadMemory<uintptr_t>(staticFields + Offsets::PlayerRoot::MyPlayer);
        }

        auto GetAllPlayers() -> List *
        {
            uintptr_t staticFields = GetStaticFields();
            if (!staticFields)
                return NULL;

            return ReadMemory<List *>(staticFields + Offsets::PlayerRoot::AllPlayers);
        }

        auto GetActiveMobView(uintptr_t playerRoot) -> uintptr_t
        {
            return reinterpret_cast<uintptr_t(__fastcall *)(uintptr_t)>(sdk::GameAssembly + Offsets::PlayerRoot::GetActiveMobView)(playerRoot);
        }

        auto GetMainCamera(uintptr_t playerRoot) -> uintptr_t
        {
            return reinterpret_cast<uintptr_t(__fastcall *)(uintptr_t)>(sdk::GameAssembly + Offsets::PlayerRoot::GetMainCamera)(playerRoot);
        }

        auto IsRealPlayer(uintptr_t playerRoot) -> bool
        {
            return reinterpret_cast<bool(__fastcall *)(uintptr_t)>(sdk::GameAssembly + Offsets::PlayerRoot::IsRealPlayer)(playerRoot);
        }

        auto GetHealth(uintptr_t playerRoot) -> uintptr_t
        {
            return *(uintptr_t *)(playerRoot + Offsets::PlayerRoot::PlayerHealth);
        }

        auto GetController(uintptr_t playerRoot) -> uintptr_t
        {
            return *(uintptr_t *)(playerRoot + Offsets::PlayerRoot::PlayerController);
        }

        auto GetTeamId(uintptr_t playerRoot) -> int32_t
        {
            return reinterpret_cast<int32_t(__fastcall *)(uintptr_t)>(sdk::GameAssembly + Offsets::PlayerRoot::GetTeamId)(playerRoot);
        }
    }

    namespace PlayerMobView
    {
        auto GetHeadTransform(uintptr_t playerMobView) -> uintptr_t
        {
            return reinterpret_cast<uintptr_t(__fastcall *)(uintptr_t)>(sdk::GameAssembly + Offsets::PlayerMobView::GetHeadTransform)(playerMobView);
        }
    }

    namespace PlayerHealth
    {
        auto GetPercent(uintptr_t playerHealth) -> float
        {
            return reinterpret_cast<float(__fastcall *)(uintptr_t)>(sdk::GameAssembly + Offsets::PlayerHealth::GetHealthPercent)(playerHealth);
        }
    }

    namespace Transform
    {
        auto GetPosition(uintptr_t transform) -> UnityVector3
        {
            return reinterpret_cast<UnityVector3(__fastcall *)(uintptr_t)>(
                sdk::GameAssembly + Offsets::Transform::GetPosition)(transform);
        }

        auto GetRight(uintptr_t transform) -> UnityVector3
        {
            if (!transform)
                return {};

            return reinterpret_cast<UnityVector3(__fastcall *)(uintptr_t)>(
                sdk::GameAssembly + Offsets::Transform::get_right)(transform);
        }

        auto GetUp(uintptr_t transform) -> UnityVector3
        {
            if (!transform)
                return {};

            return reinterpret_cast<UnityVector3(__fastcall *)(uintptr_t)>(
                sdk::GameAssembly + Offsets::Transform::get_up)(transform);
        }

        auto GetForward(uintptr_t transform) -> UnityVector3
        {
            if (!transform)
                return {};

            return reinterpret_cast<UnityVector3(__fastcall *)(uintptr_t)>(
                sdk::GameAssembly + Offsets::Transform::get_forward)(transform);
        }
    }
    namespace Camera
    {

        auto WorldToScreenPoint(uintptr_t camera, const UnityVector3 &world, UnityVector3 &screen) -> bool
        {
            UnityVector3 result = reinterpret_cast<UnityVector3(__fastcall *)(uintptr_t, UnityVector3)>(sdk::GameAssembly + Offsets::Camera::WorldToScreenPoint)(camera, world);

            ImVec2 screenSize = ImGui::GetIO().DisplaySize;
            screen.x = result.x;
            screen.y = (screenSize.y - result.y);

            if (result.z < 0.1f)
                return false;

            return true;
        }
    }

    namespace Component
    {
        auto GetTransform(uintptr_t component) -> uintptr_t
        {
            return reinterpret_cast<uintptr_t(__fastcall *)(uintptr_t)>(sdk::GameAssembly + Offsets::Component::GetTransform)(component);
        }
    }

    namespace Vector3
    {
        auto GetDistance(const UnityVector3 &a, const UnityVector3 &b) -> float
        {
            return reinterpret_cast<float(__fastcall *)(const UnityVector3 &, const UnityVector3 &)>(sdk::GameAssembly + Offsets::Vector3::GetDistance)(a, b);
        }
    }
}