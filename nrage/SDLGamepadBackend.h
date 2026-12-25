/*
 * SDL3 Gamepad provider for the N-Rage integration experiment.
 * Copyright (c) 2026 TheCraZyDuDee.
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * This file is part of an experimental integration layer. SDL remains a
 * runtime dependency; load SDL3.dll beside the plugin or on the DLL search path.
 */
#pragma once

#include <windows.h>
#include <dinput.h>
#include <stddef.h>

namespace SDLGamepadBackend
{
    // Shared provider capacity. The N-Rage device list has a shared capacity of 96 total entries,
    // so actual SDL slots are limited by space left after other providers are registered.
    static const int MAX_GAMEPADS = 32;

    // Initializes SDL and makes indexed gamepad slots available up to MAX_GAMEPADS.
    // mappingDatabase may be NULL; when provided, it is loaded before enumeration.
    bool Initialize(const char* mappingDatabase);
    void Shutdown();

    // Pumps SDL's event queue on the UI thread and refreshes connected-device discovery.
    void RefreshDevices();

    // Polls the indexed SDL gamepad into a DirectInput-shaped snapshot.
    // Indices 0..MAX_GAMEPADS-1 map to stable virtual SDL slots; N64 assignments still use four ports.
    bool ReadState(int index, DIJOYSTATE* state, char* deviceName, size_t deviceNameCapacity);

    // Stable identity is serial-based when available, otherwise path-based; ambiguous fallback identities are rejected.
    bool GetDeviceIdentity(int index, char* identity, size_t identityCapacity);
    bool GetDeviceVendorProduct(int index, unsigned short* vendor, unsigned short* product);
    int FindDeviceByIdentity(const char* identity);

    // Controls both rumble motors for the indexed device's Rumble Pak protocol.
    bool SetRumble(int index, bool enabled, unsigned char strength = 100);
    bool SetRumbleByIdentity(const char* identity, bool enabled, unsigned char strength = 100);

    bool IsInitialized();
    const char* LastError();
}
