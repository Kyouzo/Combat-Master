# Combat-Master

## Overview

Windows C++ project centered on `kyouxplrcm.sln`. Its source combines Unity/IL2CPP support code, a native module, inspection components, and a Win32/Direct3D 11 user interface.

## Main components

- `Il2cpp_Resolver/` contains IL2CPP runtime helpers, Unity-facing structures, and wrappers for common Unity APIs.
- `kyouxplrcm/core/` contains startup, field-finding, inspection, and SDK support components.
- `kyouxplrcm/game/` contains game-specific data types and resolver/dumper components.
- `kyouxplrcm/overlay/` contains window and rendering UI code.
- `kyouxplrcm/imgui/` supplies ImGui and Win32/Direct3D 11 backends.
- `kyouxplrcm/kiero/` contains rendering integration and MinHook sources.

At a high level, the resolver and game modules provide data to the inspection and UI components. Rendering is handled through the Windows/Direct3D 11 interface layer.

## Build metadata

`kyouxplrcm/kyouxplrcm.vcxproj` defines Debug and Release configurations for Win32 and x64. The project is configured as a dynamic library and references Windows SDK 10.0 and platform toolset v145. The solution and project files are authoritative; checked-in executable/object outputs are not source files.

## Compatibility

No supported application version, verified runtime build, or tested compiler installation is declared. Compatibility remains unverified.