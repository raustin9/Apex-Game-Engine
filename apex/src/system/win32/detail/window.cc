#include "detail.h"

namespace apx::sys::win32
{
    bool
    show_window(const HWND h_wnd, const int flags) noexcept
    {
        return SUCCEEDED(ShowWindow(h_wnd, flags));
    }

    bool
    update_window(const HWND h_wnd) noexcept
    {
        return UpdateWindow(h_wnd);
    }

    RECT
    get_window_rect(const HWND h_wnd) noexcept
    {
        RECT window_rect;
        GetWindowRect(h_wnd, std::addressof(window_rect));

        return window_rect;
    }

    RECT
    get_client_rect(const HWND h_wnd) noexcept
    {
        RECT window_rect;
        GetClientRect(h_wnd, std::addressof(window_rect));

        return window_rect;
    }

    bool
    paint_rect(const HWND h_wnd, RECT &rect, const HBRUSH brush) noexcept
    {
        PAINTSTRUCT ps{};
        const HDC   hdc = BeginPaint(h_wnd, std::addressof(ps));
        FillRect(hdc, std::addressof(rect), brush);

        return EndPaint(h_wnd, std::addressof(ps));
    }

    bool
    set_window_title(const HWND h_wnd, const LPCWSTR title, WPARAM wparam) noexcept
    {
        return SetWindowTextW(h_wnd, title);
    }

    Point2D_u32
    get_position_from_lparam(LPARAM l_param) noexcept
    {
        return Point2D(static_cast<std::uint32_t>(static_cast<int>(LOWORD(l_param))),
                       static_cast<std::uint32_t>(static_cast<int>(HIWORD(l_param))));
    }

    bool
    resize_window(const HWND h_wnd, const int new_width, const int new_height,
                  const int flags) noexcept
    {
        constexpr int x = 0;
        constexpr int y = 0;

        return SetWindowPos(h_wnd, HWND_TOP, x, y, new_width, new_height, flags);
    }

    bool
    reposition_window(const HWND h_wnd, const int new_x, const int new_y, const int flags) noexcept
    {
        constexpr HWND insert_after = nullptr;
        constexpr int  width        = 0;
        constexpr int  height       = 0;

        return SetWindowPos(h_wnd, insert_after, new_x, new_y, width, height, flags);
    }
} // namespace apx::sys::win32