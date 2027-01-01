#pragma once

#include <Windows.h>
#ifdef DOWS
#include "LunaWinEscapeApi.h"
#endif
#include "ControllerSpecs/Controller #1.1.h"

enum LunaExCommand
{
	LUNA_EXCMD_LOAD_STATE,
	LUNA_EXCMD_SAVE_STATE,
	LUNA_EXCMD_UNLOCK_FPS,
	LUNA_EXCMD_LOCK_FPS,
};

typedef void(CALL* LunaExCommandFn)(HWND, LunaExCommand);

namespace Luna
{
	extern HWND gMainWindow;
#ifdef DOWS
	extern LunaWinEscapeApi gWinEscape;
#endif
	extern LunaExCommandFn gExCommandHandler;
}
