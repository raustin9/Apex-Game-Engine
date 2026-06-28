#include "detail.h"
#include <iostream>

namespace apx::sys::win32
{
    LRESULT CALLBACK
    window_procedure(const HWND hWnd, const UINT message, const WPARAM wParam, const LPARAM lPram)
    {
        return DefWindowProc(hWnd, message, wParam, lPram);
    }
} // namespace apx::sys::win32