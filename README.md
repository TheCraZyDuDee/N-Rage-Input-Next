# N-Rage Input Next

Fork of N-Rage Input V2 for Project64. It preserves N-Rage's configuration interface while adding more features.

## Features

- DirectInput, SDL gamepad, and XInput providers are enabled together; devices exposed by multiple APIs appear as separate entries.
- Per-port physical controller assignment across all four N64 ports, using the standard control-mapping interface for every provider.
- Existing keyboard, mouse, profiles, bindings, and rumble paths retained.
- Windows Win32/x86 and x64 support.

## Build and setup

See [Build guide](docs/BUILDING.md). The supported solution is `nrage/Build/MSVC12/NRage_Input_V2.sln`. Initialize dependencies with:

```sh
git submodule update --init --recursive
```

Choose a plugin build that matches the emulator process: Win32/x86 for 32-bit Project64 or x64 for 64-bit Project64. SDL support also requires an architecture-matched `SDL3.dll` (version 3.2.0 or newer) beside the plugin or on the Windows DLL search path. Do not mix the x86 and x64 plugin/runtime files. The controller mapping database is optional. DirectInput remains available if SDL initialization fails.

GitHub Actions builds four packages: Win32 Debug, Win32 Release, x64 Debug, and x64 Release. CI artifacts are temporary build outputs; see the Actions run for the available downloads.

## AI Disclosure

This project uses AI assistance for development, testing, and documentation.

## Upstream

- [N-Rage Input](https://github.com/Luna-Project64/nrage-input)
- [Octomino SDL Input](https://github.com/Luna-Project64/octomino-sdl-input)
