#include "functions.h"

std::vector<Unity::CGameObject *> PlayerList;
Unity::CGameObject *LocalPlayer = nullptr;

namespace Functions
{
    SetTargetRecoil_t oSetTargetRecoil = nullptr;
    SwayUpdate_t oWeaponSwayUpdate = nullptr; // Changed to match the typedef

    void __fastcall SwayUpdate_hk(void *thisptr)
    {
        if (!vars::nosway)
        {
            if (oWeaponSwayUpdate)
                oWeaponSwayUpdate(thisptr);
        }
        return;
    }

    void __fastcall SetTargetRecoil_hk(void *movement, float recoil)
    {
        if (vars::recoileditor)
            recoil = vars::recoiledited;

        if (oSetTargetRecoil)
            oSetTargetRecoil(movement, recoil);
    }

    Unity::CCamera *GetMainCamera()
    {
        typedef Unity::CCamera *(*GetMainCamera_t)();
        static GetMainCamera_t func = nullptr;

        if (!func)
            func = (GetMainCamera_t)(sdk::GameAssembly + 0x0);

        if (func)
            return func();

        return nullptr;
    }

    Unity::Vector3 WorldToScreenPoint(Unity::CCamera *camera, Unity::Vector3 worldPos)
    {
        typedef Unity::Vector3 (*WorldToScreenPoint_t)(Unity::CCamera *, Unity::Vector3);
        static WorldToScreenPoint_t func = nullptr;

        if (!func)
            func = (WorldToScreenPoint_t)(sdk::GameAssembly + 0x0);

        if (func)
            return func(camera, worldPos);

        return Unity::Vector3{0, 0, 0};
    }

    bool worldtoscreen(Unity::Vector3 world, Vector2 &screen)
    {
        Unity::CCamera *CameraMain = Unity::Camera::GetMain();
        if (!CameraMain)
        {
            return false;
        }

        screen = Vector2(0, 0);

        Unity::Vector3 buffer = CameraMain->CallMethodSafe<Unity::Vector3>("WorldToScreenPoint", world, Unity::eye::mono);

        if (buffer.z <= 0)
        {
            return false;
        }

        if (buffer.x > vars::screen_size.x || buffer.y > vars::screen_size.y || buffer.x < 0 || buffer.y < 0)
        {
            return false;
        }

        screen = Vector2(buffer.x, vars::screen_size.y - buffer.y);
        return true;
    }
}