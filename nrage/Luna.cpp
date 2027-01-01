#include "Luna.h"

namespace Luna
{
	HWND gMainWindow;
#ifdef DOWS
	LunaWinEscapeApi gWinEscape{};
#endif
	LunaExCommandFn gExCommandHandler = nullptr;
}

