# Build and setup

## Windows requirements

- Windows with Visual Studio C++ v143 build tools and Windows SDK.
- ClangCL / LLVM 22 configured in Visual Studio for Release builds.
- Git with submodule support.
- An N64 emulator that supports the N-Rage/Zilmar input plugin interface.

The supported solution is `nrage/Build/MSVC12/NRage_Input_V2.sln`. Debug uses MSVC v143; Release uses ClangCL/LLVM 22. Both **Win32/x86** and **x64** configurations are available. The x64 build is intended for 64-bit Project64; the plugin architecture must match the emulator process.

## Windows build

Clone the repository and initialize its dependencies:

```sh
git clone --recurse-submodules https://github.com/TheCraZyDuDee/N-Rage-Input-Next.git
cd N-Rage-Input-Next
git submodule update --init --recursive
```

Open the solution, select Win32 or x64, and build Debug or Release. SDL headers are supplied by the `nrage/SDL` submodule. The CI workflow builds SDL3 separately for each architecture.

## Windows installation

Place the plugin DLL in the emulator's plugin directory. SDL support requires `SDL3.dll` version 3.2.0 or newer beside the plugin. The SDL runtime architecture must match the plugin and emulator: use the x86 runtime with Win32 and the x64 runtime with x64. The provider checks this directory first, then the normal Windows DLL search path.

The controller database is optional. If needed, place `gamecontrollerdb.txt` beside the plugin or in an `SDL_GameControllerDB` subdirectory.

For distribution, name the plugin DLL `NRage_Input_Next.dll`; the build output names differ by configuration.

## Linux x64 for Luna-Project64

The Linux plugin uses the [dows SDK](https://github.com/aglab2/dows) from [Luna's Linux build](https://github.com/Luna-Project64/Luna-Project64_Linux). Use Clang, CMake 3.24 or newer, and a matching `dows-release` directory. CI uses dows revision `5cb7833cd24b61208dd6c8809040a6707eba4822`.

To build the SDK with Docker, run these commands from the plugin repository:

```sh
git clone https://github.com/aglab2/dows.git ../dows
git -C ../dows checkout --detach 5cb7833cd24b61208dd6c8809040a6707eba4822
git -C ../dows -c url.https://github.com/.insteadOf=git@github.com: submodule update --init --recursive
docker build -t nrage-dows ../dows
docker run --rm --user "$(id -u):$(id -g)" -v "$PWD/../dows:/workspace" \
  nrage-dows bash scripts/bundle-release.sh
```

Build both packages from the repository root with the SDK above, or set `DOWS` to an existing SDK path and run the loop directly on a Linux host with Clang.

```sh
docker run --rm --user "$(id -u):$(id -g)" \
  -v "$PWD:/workspace" -v "$PWD/../dows/dows-release:/opt/dows:ro" \
  -e DOWS=/opt/dows nrage-dows bash -eu -c '
    for config in Debug Release; do
      cmake -S linux -B "build-linux-$config" -DCMAKE_BUILD_TYPE="$config" \
        -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
      cmake --build "build-linux-$config" --parallel
      cmake --install "build-linux-$config" --prefix "package/Linux-x64-$config"
    done'
```

### Linux installation

Copy `libNRage_Input_Next.so` and `NRage_Input_Next.res` from one package into Luna's `Plugin64/Input` directory. Keep the two files together. The resource file contains the configuration dialogs, default profile, and shortcuts. The shared library resolves dows and SDL3 in Luna's `rt` directory. Select **N-Rage Input Next** in Luna's plugin settings.

The plugin stores `N-Rage Input Next.ini` in the configuration directory supplied by Luna. Relative Memory Pak, Game Boy ROM, and save paths use that directory. To add SDL mappings, place `gamecontrollerdb.txt` alongside the plugin.

## Controller setup

DirectInput, SDL gamepad, and XInput providers are enabled automatically. If multiple providers expose a physical controller, each appears as a separate entry so you can choose the provider per N64 port.

Assign a device on each Controller tab, then configure its controls through the standard Controls tab regardless of provider. Use Refresh after connecting or disconnecting controllers; no backend-mode selection or restart is needed.

## Troubleshooting

- **SDL does not initialize on Windows:** confirm the plugin and SDL3.dll have matching architecture (both x86 or both x64) and SDL3.dll is version 3.2.0 or newer.
- **Linux plugin missing or configuration dialog unavailable:** check for both files in `Plugin64/Input` and Luna's shared libraries under `rt`.
- **Controller is not listed:** confirm the controller is recognized as an SDL gamepad and use Refresh.
- **Mapping database is missing:** this is optional; SDL built-in mappings remain available.
