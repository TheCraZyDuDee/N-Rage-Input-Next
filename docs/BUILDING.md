# Build and setup

## Requirements

- Windows with Visual Studio C++ v143 build tools and Windows SDK.
- ClangCL / LLVM 22 configured in Visual Studio for Release builds.
- Git with submodule support.
- An N64 emulator that supports the N-Rage/Zilmar input plugin interface.

The supported solution is `nrage/Build/MSVC12/NRage_Input_V2.sln`. Debug uses MSVC v143; Release uses ClangCL/LLVM 22. Both **Win32/x86** and **x64** configurations are available. The x64 build is intended for 64-bit Project64; the plugin architecture must match the emulator process.

## Build

Clone the repository and initialize its dependencies:

```sh
git clone --recurse-submodules https://github.com/TheCraZyDuDee/N-Rage-Input-Next.git
cd N-Rage-Input-Next
git submodule update --init --recursive
```

Open the solution, select Win32 or x64, and build Debug or Release. SDL headers are supplied by the `nrage/SDL` submodule. The CI workflow builds SDL3 separately for each architecture.

## Install

Place the plugin DLL in the emulator's plugin directory. SDL support requires `SDL3.dll` version 3.2.0 or newer beside the plugin. The SDL runtime architecture must match the plugin and emulator: use the x86 runtime with Win32 and the x64 runtime with x64. The provider checks this directory first, then the normal Windows DLL search path.

The controller database is optional. If needed, place `gamecontrollerdb.txt` beside the plugin or in an `SDL_GameControllerDB` subdirectory.

For distribution, name the plugin DLL `NRage_Input_Next.dll`; the build output names differ by configuration.

## Controller setup

DirectInput and SDL gamepad providers are enabled automatically. If a physical controller is exposed through both APIs, it appears as two separate entries so you can choose the provider per N64 port.

Assign a device on each Controller tab, then configure its controls through the standard Controls tab regardless of provider. Use Refresh after connecting or disconnecting controllers; no backend-mode selection or restart is needed.

## Troubleshooting

- **SDL does not initialize:** confirm the plugin and SDL3.dll have matching architecture (both x86 or both x64) and SDL3.dll is version 3.2.0 or newer; check the plugin diagnostic.
- **Controller is not listed:** confirm the controller is recognized as an SDL gamepad and use Refresh.
- **Mapping database is missing:** this is optional; SDL built-in mappings remain available.

See [Known issues and constraints](KNOWN_ISSUES.md) and [Architecture](SDL_BACKEND_DESIGN.md).
