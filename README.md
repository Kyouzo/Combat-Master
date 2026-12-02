# Combat-Master

Windows C++ solution organized around `kyouxplrcm.sln`. Tracked sources include an IL2CPP resolver, core and game modules, an ImGui interface, and Win32/Direct3D 11 support.

## Repository layout

- `Il2cpp_Resolver/` contains IL2CPP and Unity API support code.
- `kyouxplrcm/core/` and `kyouxplrcm/game/` contain the main project modules.
- `kyouxplrcm/overlay/` and `kyouxplrcm/imgui/` contain interface and rendering code.
- `kyouxplrcm/kiero/` contains rendering and hook dependencies.
- `kyouxplrcm/kyouxplrcm.vcxproj` is the Visual Studio project file.

The repository does not document verified toolchain requirements or supported application versions.