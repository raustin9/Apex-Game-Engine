#pragma once
#include "apex/system/system_detection.h"
#include "apex/system/system_type.h"

#include <string_view>

#ifdef APEX_PLATFORM_WIN32

namespace apx::sys
{
    struct SystemTraits
    {
        constexpr static std::string_view system_name        = "Win32";
        constexpr static SystemType       system_type        = SystemType::WINDOWS;
        constexpr static bool             mouse_available    = true;
        constexpr static bool             keyboard_available = true;
    };
}

#endif // APEX_PLATFORM_WIN32
