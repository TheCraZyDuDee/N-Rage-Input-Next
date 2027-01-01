# N-Rage Input Next

Fork of N-Rage Input V2 for Project64. It preserves N-Rage's configuration interface while adding more features.

## Features

- DirectInput, SDL gamepad, and XInput providers are enabled together; devices exposed by multiple APIs appear as separate entries.
- Per-port physical controller assignment across all four N64 ports, using the standard control-mapping interface for every provider.
- Existing keyboard, mouse, profiles, bindings, and rumble paths retained.
- Windows Win32/x86 and x64 support, plus Linux x64 for [Luna-Project64 Linux](https://github.com/Luna-Project64/Luna-Project64_Linux).

## Build and setup

See the [build guide](docs/BUILDING.md) for Windows and Linux. Initialize dependencies with:

```sh
git submodule update --init --recursive
```

Choose a plugin build that matches the emulator process: Win32/x86 for 32-bit Project64 or x64 for 64-bit Project64. SDL support also requires an architecture-matched `SDL3.dll` (version 3.2.0 or newer) beside the plugin or on the Windows DLL search path. Do not mix the x86 and x64 plugin/runtime files. The controller mapping database is optional. DirectInput remains available if SDL initialization fails.

For Luna on Linux, extract `libNRage_Input_Next.so` and `NRage_Input_Next.res` from the Linux x64 package into `Plugin64/Input` in the Luna installation. Select **N-Rage Input Next** in the controller plugin settings. The plugin uses Luna's dows and SDL3 libraries from `rt`.

GitHub Actions builds Debug and Release packages for Windows Win32, Windows x64, and Linux x64. Download them from the Actions run or the [nightly release](https://github.com/TheCraZyDuDee/N-Rage-Input-Next/releases/tag/nightly).

## AI Disclosure

This project uses AI assistance for development, testing, and documentation.

## Upstream

- [N-Rage Input](https://github.com/Luna-Project64/nrage-input)
- [Octomino SDL Input](https://github.com/Luna-Project64/octomino-sdl-input)
