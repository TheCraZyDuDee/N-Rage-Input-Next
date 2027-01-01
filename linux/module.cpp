// SPDX-License-Identifier: GPL-2.0-or-later
#include <windows.h>
#include <dlfcn.h>
#include <cstdlib>

// dows invokes DllMain and loads the matching .res when Luna loads this module.
extern BOOL WINAPI DllMain(HINSTANCE, DWORD, LPVOID);
extern "C" void dows_dll_register(const char*, decltype(&DllMain), HMODULE);

__attribute__((constructor)) static void RegisterPlugin()
{
    static IMAGE_DOS_HEADER imageBase;
    Dl_info info;
    if (!dladdr(reinterpret_cast<void*>(&RegisterPlugin), &info))
        std::abort();
    dows_dll_register(info.dli_fname, DllMain, reinterpret_cast<HMODULE>(&imageBase));
}
