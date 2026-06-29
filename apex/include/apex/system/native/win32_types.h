#pragma once
#include "apex/system/system_detection.h"

#ifdef APEX_PLATFORM_WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <winuser.h>

#endif // APEX_PLATFORM_WIN32