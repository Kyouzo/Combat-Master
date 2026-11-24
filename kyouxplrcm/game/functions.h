#pragma once
#include "vec.h"
#include "vec2.h"
#include <string>
#include "il2cpp_resolver.hpp"
#include "Lists.hpp"
#include <intrin.h>
#include "../core/sdk.h"

namespace Functions
{
#pragma region Hooks
    typedef void(__fastcall *SetTargetRecoil_t)(void *, float);
    extern SetTargetRecoil_t oSetTargetRecoil;
    void __fastcall SetTargetRecoil_hk(void *movement, float recoil);

    typedef void(__fastcall *SwayUpdate_t)(void *);
    extern SwayUpdate_t oWeaponSwayUpdate;
    void __fastcall SwayUpdate_hk(void *_this);
#pragma endregion

#pragma region Game Functions
    Unity::CCamera *GetMainCamera();
#pragma endregion

#pragma region Custom Functions
    Unity::Vector3 WorldToScreenPoint(Unity::CCamera *camera, Unity::Vector3 worldPos);
    bool worldtoscreen(Unity::Vector3 world, Vector2 &screen);
#pragma endregion
}