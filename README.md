# Combat-Master

## Overview

Windows C++ project centered on `kyouxplrcm.sln`. Its source combines Unity/IL2CPP support code, a native module, inspection components, and a Win32/Direct3D 11 user interface.

## Project behavior

The project has three main layers. `Il2cpp_Resolver/` supplies Unity and IL2CPP runtime abstractions. Game-specific callbacks, data types, and dumper components connect those abstractions to the project’s inspection code. The overlay layer presents the resulting interface through Win32, Direct3D 11, and ImGui.

## Main components

- `kyouxplrcm/core/` contains startup, field-finding, inspection, and SDK support components.
- `kyouxplrcm/game/` contains game-specific data types and resolver/dumper components.
- `kyouxplrcm/overlay/` contains window and rendering UI code.
- `kyouxplrcm/imgui/` supplies ImGui and Win32/Direct3D 11 backends.
- `kyouxplrcm/kiero/` contains rendering integration and MinHook sources.
- `kyouxplrcm/x64/Release/` contains generated build artifacts; these are not source files.

## Build metadata

`kyouxplrcm/kyouxplrcm.vcxproj` defines Debug and Release configurations for Win32 and x64. The project is configured as a dynamic library and references Windows SDK 10.0 and platform toolset v145. The solution and project files are authoritative.

## Compatibility and status

No supported application version, verified runtime build, or tested compiler installation is declared. Compatibility remains unverified.