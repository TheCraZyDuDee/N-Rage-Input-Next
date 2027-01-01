/*
 * SDL3 Gamepad provider for the N-Rage integration experiment.
 * Copyright (c) 2026 TheCraZyDuDee.
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Windows loads SDL3.dll dynamically. Luna Linux links to the host SDL3 runtime.
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dinput.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_gamepad.h>
#include <string.h>
#include <stdio.h>
#include "SDLGamepadBackend.h"
#ifdef DOWS
#include <strings.h>
#define _stricmp strcasecmp
#endif

namespace
{
#ifdef DOWS
    bool g_sdl = false;
#else
    HMODULE g_sdl = NULL;
#endif
    // Match the provider's shared slot capacity; N-Rage's device-list capacity
    // determines how many virtual SDL slots can actually be registered.
    SDL_Gamepad* g_gamepads[SDLGamepadBackend::MAX_GAMEPADS] = { 0 };
    char g_gamepadIdentities[SDLGamepadBackend::MAX_GAMEPADS][MAX_PATH] = { { 0 } };
    bool g_subsystemInitialized = false;
    char g_error[256] = { 0 };

#define SDL_API(name) decltype(&name) p_##name = NULL
    SDL_API(SDL_InitSubSystem);
    SDL_API(SDL_QuitSubSystem);
    SDL_API(SDL_GetError);
    SDL_API(SDL_PumpEvents);
    SDL_API(SDL_UpdateGamepads);
    SDL_API(SDL_GetGamepads);
    SDL_API(SDL_free);
    SDL_API(SDL_IsGamepad);
    SDL_API(SDL_OpenGamepad);
    SDL_API(SDL_CloseGamepad);
    SDL_API(SDL_GamepadConnected);
    SDL_API(SDL_GetGamepadName);
    SDL_API(SDL_GetGamepadPath);
    SDL_API(SDL_GetGamepadSerial);
    SDL_API(SDL_GetGamepadVendor);
    SDL_API(SDL_GetGamepadProduct);
    SDL_API(SDL_GetGamepadID);
    SDL_API(SDL_GetGamepadButton);
    SDL_API(SDL_GetGamepadAxis);
    SDL_API(SDL_RumbleGamepad);
    SDL_API(SDL_AddGamepadMappingsFromFile);
#undef SDL_API

#ifndef DOWS
    template <typename T>
    bool LoadProc(T& proc, const char* name)
    {
        proc = reinterpret_cast<T>(GetProcAddress(g_sdl, name));
        if (!proc) {
            snprintf(g_error, sizeof(g_error), "%s is missing from SDL3.dll", name);
            return false;
        }
        return true;
    }
#endif

    bool LoadSDL()
    {
#ifdef DOWS
        // Use the same SDL instance as the host's XInput provider.
        g_sdl = true;
#define LOAD(name) p_##name = &name
#else
        // Prefer the runtime beside the plugin DLL; the emulator's working directory
        // is not necessarily the plugin directory.
        HMODULE pluginModule = NULL;
        if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCSTR>(&LoadSDL), &pluginModule))
        {
            char modulePath[MAX_PATH] = { 0 };
            if (GetModuleFileNameA(pluginModule, modulePath, ARRAYSIZE(modulePath)))
            {
                char* separator = strrchr(modulePath, '\\');
                if (separator)
                {
                    *separator = '\0';
                    strcat_s(modulePath, "\\SDL3.dll");
                    g_sdl = LoadLibraryA(modulePath);
                }
            }
        }
        if (!g_sdl)
            g_sdl = LoadLibraryA("SDL3.dll");
        if (!g_sdl) {
            snprintf(g_error, sizeof(g_error), "%s", "SDL3.dll was not found beside the plugin or on the DLL search path");
            return false;
        }
#define LOAD(name) if (!LoadProc(p_##name, #name)) return false
#endif
        LOAD(SDL_InitSubSystem);
        LOAD(SDL_QuitSubSystem);
        LOAD(SDL_GetError);
        LOAD(SDL_PumpEvents);
        LOAD(SDL_UpdateGamepads);
        LOAD(SDL_GetGamepads);
        LOAD(SDL_free);
        LOAD(SDL_IsGamepad);
        LOAD(SDL_OpenGamepad);
        LOAD(SDL_CloseGamepad);
        LOAD(SDL_GamepadConnected);
        LOAD(SDL_GetGamepadName);
        LOAD(SDL_GetGamepadPath);
        LOAD(SDL_GetGamepadSerial);
        LOAD(SDL_GetGamepadVendor);
        LOAD(SDL_GetGamepadProduct);
        LOAD(SDL_GetGamepadID);
        LOAD(SDL_GetGamepadButton);
        LOAD(SDL_GetGamepadAxis);
        LOAD(SDL_RumbleGamepad);
        LOAD(SDL_AddGamepadMappingsFromFile);
#undef LOAD
        return true;
    }

    bool BuildDeviceIdentity(SDL_Gamepad* gamepad, char* identity, size_t identityCapacity);

    void CloseGamepad(int index)
    {
        if (index < 0 || index >= SDLGamepadBackend::MAX_GAMEPADS)
            return;

        if (g_gamepads[index] && p_SDL_CloseGamepad)
            p_SDL_CloseGamepad(g_gamepads[index]);

        g_gamepads[index] = NULL;
        g_gamepadIdentities[index][0] = '\0';
    }

    void SyncGamepads()
    {
        if (!g_sdl || !g_subsystemInitialized)
            return;
        p_SDL_UpdateGamepads();

        // Enumerate the current device set before reconciling open handles. Some
        // hot-unplug paths (notably USB hubs) can leave an open handle reporting
        // connected briefly even though its ID has disappeared from enumeration.
        int count = 0;
        SDL_JoystickID* ids = p_SDL_GetGamepads(&count);
        if (count < 0)
            count = 0;
        for (int i = 0; i < SDLGamepadBackend::MAX_GAMEPADS; ++i)
        {
            if (!g_gamepads[i])
                continue;
            bool stillEnumerated = false;
            if (p_SDL_GamepadConnected(g_gamepads[i]) && ids)
            {
                const SDL_JoystickID openID = p_SDL_GetGamepadID(g_gamepads[i]);
                for (int n = 0; n < count; ++n)
                    if (ids[n] == openID)
                    {
                        stillEnumerated = true;
                        break;
                    }
            }
            if (!stillEnumerated)
                CloseGamepad(i);
        }
        if (!ids)
            return;
        for (int n = 0; n < count; ++n)
        {
            if (!p_SDL_IsGamepad(ids[n]))
                continue;
            bool alreadyOpen = false;
            for (int i = 0; i < SDLGamepadBackend::MAX_GAMEPADS; ++i)
                if (g_gamepads[i] && p_SDL_GamepadConnected(g_gamepads[i]) &&
                    p_SDL_GetGamepadID(g_gamepads[i]) == ids[n])
                    alreadyOpen = true;
            if (alreadyOpen)
                continue;
            for (int i = 0; i < SDLGamepadBackend::MAX_GAMEPADS; ++i)
            {
                if (!g_gamepads[i])
                {
                    g_gamepads[i] = p_SDL_OpenGamepad(ids[n]);
                    if (g_gamepads[i]) {
                        BuildDeviceIdentity(g_gamepads[i], g_gamepadIdentities[i], sizeof(g_gamepadIdentities[i]));
                        break;
                    }
                }
            }
        }
        p_SDL_free(ids);
    }

    bool BuildDeviceIdentity(SDL_Gamepad* gamepad, char* identity, size_t identityCapacity)
    {
        if (!gamepad || !identity || identityCapacity == 0)
            return false;
        identity[0] = '\0';
        const char* serial = p_SDL_GetGamepadSerial ? p_SDL_GetGamepadSerial(gamepad) : NULL;
        const char* path = p_SDL_GetGamepadPath ? p_SDL_GetGamepadPath(gamepad) : NULL;
        if (serial && *serial)
            snprintf(identity, identityCapacity, "serial:%s", serial);
        else if (path && *path)
            snprintf(identity, identityCapacity, "path:%s", path);
        else
        {
            const char* name = p_SDL_GetGamepadName ? p_SDL_GetGamepadName(gamepad) : NULL;
            snprintf(identity, identityCapacity, "fallback:%04x:%04x:%s",
                (unsigned int)(p_SDL_GetGamepadVendor ? p_SDL_GetGamepadVendor(gamepad) : 0),
                (unsigned int)(p_SDL_GetGamepadProduct ? p_SDL_GetGamepadProduct(gamepad) : 0),
                name ? name : "unknown");
        }
        return identity[0] != '\0';
    }

    void SetButton(DIJOYSTATE* state, int index, SDL_Gamepad* gamepad, SDL_GamepadButton button)
    {
        if (index >= 0 && index < static_cast<int>(ARRAYSIZE(state->rgbButtons)) && p_SDL_GetGamepadButton(gamepad, button))
            state->rgbButtons[index] = 0x80;
    }

    struct ButtonMapping
    {
        int index;
        SDL_GamepadButton button;
    };

    const ButtonMapping kButtonMappings[] =
    {
        { 0, SDL_GAMEPAD_BUTTON_SOUTH },
        { 1, SDL_GAMEPAD_BUTTON_EAST },
        { 2, SDL_GAMEPAD_BUTTON_WEST },
        { 3, SDL_GAMEPAD_BUTTON_NORTH },
        { 4, SDL_GAMEPAD_BUTTON_BACK },
        { 5, SDL_GAMEPAD_BUTTON_GUIDE },
        { 6, SDL_GAMEPAD_BUTTON_START },
        { 7, SDL_GAMEPAD_BUTTON_LEFT_STICK },
        { 8, SDL_GAMEPAD_BUTTON_RIGHT_STICK },
        { 9, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER },
        { 10, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER },
        { 11, SDL_GAMEPAD_BUTTON_DPAD_UP },
        { 12, SDL_GAMEPAD_BUTTON_DPAD_DOWN },
        { 13, SDL_GAMEPAD_BUTTON_DPAD_LEFT },
        { 14, SDL_GAMEPAD_BUTTON_DPAD_RIGHT }
    };

    void ResetState(DIJOYSTATE* state)
    {
        ZeroMemory(state, sizeof(*state));
        for (size_t i = 0; i < ARRAYSIZE(state->rgdwPOV); ++i)
            state->rgdwPOV[i] = 0xFFFFFFFF;
    }
}

namespace SDLGamepadBackend
{
    bool Initialize(const char* mappingDatabase)
    {
        if (g_sdl && g_subsystemInitialized)
            return true;
        if (!g_sdl && !LoadSDL()) {
            Shutdown();
            return false;
        }
        if (!g_subsystemInitialized && !p_SDL_InitSubSystem(SDL_INIT_GAMEPAD)) {
            const char* error = p_SDL_GetError();
            snprintf(g_error, sizeof(g_error), "%s", error ? error : "SDL initialization failed");
            Shutdown();
            return false;
        }
        g_subsystemInitialized = true;
        if (mappingDatabase && *mappingDatabase)
            p_SDL_AddGamepadMappingsFromFile(mappingDatabase);
        // Keep the provider alive with zero to MAX_GAMEPADS connected gamepads; polling
        // fills available slots as devices connect. Discover any already-connected
        // pads now as well, so the configuration dialog's Test Rumble works before
        // the first gameplay input poll.
        SyncGamepads();
        g_error[0] = '\0';
        return true;
    }

    void RefreshDevices()
    {
        if (!g_sdl || !g_subsystemInitialized || !p_SDL_PumpEvents)
            return;
        // SDL requires event pumping on the main thread; this explicit refresh is
        // initiated by the configuration dialog rather than the input polling path.
        p_SDL_PumpEvents();
        SyncGamepads();
    }

    void Shutdown()
    {
        for (int i = 0; i < SDLGamepadBackend::MAX_GAMEPADS; ++i)
            CloseGamepad(i);
        if (g_sdl && g_subsystemInitialized && p_SDL_QuitSubSystem)
            p_SDL_QuitSubSystem(SDL_INIT_GAMEPAD);
        g_subsystemInitialized = false;
        if (g_sdl) {
#ifndef DOWS
            FreeLibrary(g_sdl);
#endif
            g_sdl = {};
        }
#define CLEAR(name) p_##name = NULL
        CLEAR(SDL_InitSubSystem); CLEAR(SDL_QuitSubSystem); CLEAR(SDL_GetError); CLEAR(SDL_PumpEvents); CLEAR(SDL_UpdateGamepads);
        CLEAR(SDL_GetGamepads); CLEAR(SDL_free); CLEAR(SDL_IsGamepad);
        CLEAR(SDL_OpenGamepad); CLEAR(SDL_CloseGamepad); CLEAR(SDL_GamepadConnected);
        CLEAR(SDL_GetGamepadName); CLEAR(SDL_GetGamepadPath); CLEAR(SDL_GetGamepadSerial);
        CLEAR(SDL_GetGamepadVendor); CLEAR(SDL_GetGamepadProduct); CLEAR(SDL_GetGamepadID);
        CLEAR(SDL_GetGamepadButton); CLEAR(SDL_GetGamepadAxis); CLEAR(SDL_RumbleGamepad); CLEAR(SDL_AddGamepadMappingsFromFile);
#undef CLEAR
    }

    bool ReadState(int index, DIJOYSTATE* state, char* deviceName, size_t deviceNameCapacity)
    {
        if (!state || index < 0 || index >= SDLGamepadBackend::MAX_GAMEPADS || !g_sdl || !g_subsystemInitialized)
            return false;

        SyncGamepads();
        SDL_Gamepad* gamepad = g_gamepads[index];
        if (!gamepad) {
            ResetState(state);
            if (deviceName && deviceNameCapacity)
                snprintf(deviceName, deviceNameCapacity, "%s", "SDL Gamepad (not connected)");
            return false;
        }

        ResetState(state);
        state->lX = static_cast<LONG>(p_SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFTX));
        state->lY = static_cast<LONG>(p_SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFTY));
        state->lRx = static_cast<LONG>(p_SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_RIGHTX));
        state->lRy = static_cast<LONG>(p_SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_RIGHTY));
        state->lZ = static_cast<LONG>(p_SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER)) * 2;
        state->lRz = static_cast<LONG>(p_SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)) * 2;

        for (size_t i = 0; i < ARRAYSIZE(kButtonMappings); ++i)
            SetButton(state, kButtonMappings[i].index, gamepad, kButtonMappings[i].button);

        if (deviceName && deviceNameCapacity) {
            const char* name = p_SDL_GetGamepadName(gamepad);
            snprintf(deviceName, deviceNameCapacity, "%s", name ? name : "SDL Gamepad");
        }
        return true;
    }

    bool GetDeviceIdentity(int index, char* identity, size_t identityCapacity)
    {
        if (!identity || identityCapacity == 0 || index < 0 || index >= SDLGamepadBackend::MAX_GAMEPADS ||
            !g_sdl || !g_subsystemInitialized)
            return false;
        identity[0] = '\0';
        SyncGamepads();
        SDL_Gamepad* gamepad = g_gamepads[index];
        if (!gamepad || !p_SDL_GamepadConnected(gamepad) || !g_gamepadIdentities[index][0])
            return false;
        snprintf(identity, identityCapacity, "%s", g_gamepadIdentities[index]);
        return identity[0] != '\0';
    }

    bool GetDeviceVendorProduct(int index, unsigned short* vendor, unsigned short* product)
    {
        if (!vendor || !product || index < 0 || index >= SDLGamepadBackend::MAX_GAMEPADS ||
            !g_sdl || !g_subsystemInitialized)
            return false;
        SyncGamepads();
        SDL_Gamepad* gamepad = g_gamepads[index];
        if (!gamepad || !p_SDL_GamepadConnected(gamepad))
            return false;
        *vendor = p_SDL_GetGamepadVendor ? p_SDL_GetGamepadVendor(gamepad) : 0;
        *product = p_SDL_GetGamepadProduct ? p_SDL_GetGamepadProduct(gamepad) : 0;
        return *vendor != 0 || *product != 0;
    }

    int FindDeviceByIdentity(const char* identity)
    {
        if (!identity || !*identity || !g_sdl || !g_subsystemInitialized)
            return -1;
        int match = -1;
        for (int i = 0; i < SDLGamepadBackend::MAX_GAMEPADS; ++i)
        {
            SDL_Gamepad* gamepad = g_gamepads[i];
            if (!gamepad || !p_SDL_GamepadConnected(gamepad) || !g_gamepadIdentities[i][0])
                continue;
            if (_stricmp(g_gamepadIdentities[i], identity) == 0)
            {
                if (match >= 0)
                    return -1; // indistinguishable devices: fail closed instead of misrouting input
                match = i;
            }
        }
        return match;
    }

    bool SetRumbleByIdentity(const char* identity, bool enabled, unsigned char strength)
    {
        SyncGamepads();
        const int index = FindDeviceByIdentity(identity);
        return index >= 0 && SetRumble(index, enabled, strength);
    }

    bool SetRumble(int index, bool enabled, unsigned char strength)
    {
        if (index < 0 || index >= SDLGamepadBackend::MAX_GAMEPADS || !g_sdl || !g_subsystemInitialized ||
            !p_SDL_RumbleGamepad)
            return false;
        SyncGamepads();
        if (!g_gamepads[index])
            return false;
        SDL_Gamepad* gamepad = g_gamepads[index];
        if (!p_SDL_GamepadConnected(gamepad)) {
            CloseGamepad(index);
            return false;
        }
        const Uint16 motorStrength = enabled
            ? static_cast<Uint16>((static_cast<unsigned long>(strength > 100 ? 100 : strength) * 65535UL) / 100UL)
            : 0;
        return p_SDL_RumbleGamepad(gamepad, motorStrength, motorStrength, enabled ? 0xFFFFFFFFu : 0u);
    }

    bool IsInitialized()
    {
        return g_sdl;
    }

    const char* LastError()
    {
        return g_error;
    }
}
