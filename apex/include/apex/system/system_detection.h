#pragma once

#if defined(__APPLE__)
#include <TargetConditionals.h>

#if TARGET_OS_OSX
#define APEX_PLATFORM_APPLE
#endif // TARGET_OS_X

#elif defined(WIN32) || defined(_WIN32) || defined(__WIN32__)
#define APEX_PLATFORM_WIN32

#else // TODO: put more platforms here

#endif // __APPLE__