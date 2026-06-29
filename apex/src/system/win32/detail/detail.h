#pragma once
#include "apex/system/system.h"

namespace apx::sys::win32
{
    /// @brief The window class name used for Win32 window creation
    constexpr inline std::string_view APEX_WINDOW_CLASS_NAME = "APEX_WINDOW_CLASS";

    /// @brief The default window class styling
    constexpr UINT                    DEFAULT_WINDOW_CLASS_STYLE = CS_DBLCLKS;

    /// @brief The default window styling
    constexpr DWORD                   DEFAULT_WINDOW_STYLE
        = WS_OVERLAPPED | WS_SYSMENU | WS_CAPTION | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_THICKFRAME;

    /// @brief The default EX styling for windows
    constexpr DWORD            DEFAULT_WINDOW_EX_STYLE = WS_EX_APPWINDOW;

    /// @brief Get a std::wstring from a std::string_view
    [[nodiscard]] std::wstring to_lpcwstr(std::string_view str, DWORD flags = 0) noexcept;

    /// @brief Utility to analog to WNDCLASSEX
    struct WindowClass
    {
        /// @note This must always be set to sizeof(WNDCLASSEXW)
        static constexpr UINT CB_SIZE = sizeof(WNDCLASSEXW);

        [[nodiscard]] explicit WindowClass(const HINSTANCE h_instance,
                                           const WNDPROC   window_procedure) noexcept
            : h_instance{ h_instance }, window_procedure{ window_procedure }
        {
        }

        HINSTANCE    h_instance       = nullptr;
        WNDPROC      window_procedure = nullptr;
        UINT         style            = DEFAULT_WINDOW_CLASS_STYLE;
        HICON        icon             = LoadIcon(nullptr, IDI_APPLICATION);
        HCURSOR      cursor           = LoadCursor(nullptr, IDC_ARROW);
        HBRUSH       background       = nullptr;
        LPCWSTR      menu_name        = nullptr;
        std::wstring class_name       = to_lpcwstr(APEX_WINDOW_CLASS_NAME);
        int          cb_cls_extra     = 0;
        int          cb_wnd_extra     = 0;

        /// @brief Get the WNDCLASSEX analog of this struct
        [[nodiscard]] WNDCLASSEXW
        make() const noexcept
        {
            return WNDCLASSEXW{
                .cbSize        = CB_SIZE,
                .style         = style,
                .lpfnWndProc   = window_procedure,
                .cbClsExtra    = cb_cls_extra,
                .cbWndExtra    = cb_wnd_extra,
                .hInstance     = h_instance,
                .hIcon         = icon,
                .hCursor       = cursor,
                .hbrBackground = background,
                .lpszMenuName  = menu_name,
                .lpszClassName = class_name.c_str(),
                .hIconSm       = icon,
            };
        }

        /// @brief Attempt to register the window class
        [[nodiscard]] bool
        try_register() const noexcept
        {
            std::cout << "here\n";
            WNDCLASSEXW wc{ make() };

            return RegisterClassExW(std::addressof(wc));
        }
    };

    [[nodiscard]] Key::Code translate_key(WPARAM w_param, LPARAM l_param) noexcept;

    /// @brief Attempt to show the window
    /// @param h_wnd The HWND window to show
    /// @param flags The flags used to open with. Defaults to SW_SHOW
    /// @return true on success false otherwise
    [[nodiscard]] bool      show_window(HWND h_wnd, int flags = SW_SHOW) noexcept;

    [[nodiscard]] bool      update_window(HWND h_wnd) noexcept;

    /// @brief Wrapper for GetWindowRect
    [[nodiscard]] RECT      get_window_rect(HWND h_wnd) noexcept;

    /// @brief Wrapper for GetClientRect
    [[nodiscard]] RECT      get_client_rect(HWND h_wnd) noexcept;

    /// @brief Set the title of a window
    [[nodiscard]] bool      set_window_title(HWND h_wnd, LPCWSTR title, WPARAM wparam = 0) noexcept;

    [[nodiscard]] bool      resize_window(HWND h_wnd, int new_width, int new_height,
                                          int flags = SWP_NOMOVE | SWP_NOZORDER) noexcept;

    /// @brief Attempt to reposition the window to new x and y position
    [[nodiscard]] bool      reposition_window(HWND h_wnd, int new_x, int new_y,
                                              int flags
                                              = SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE) noexcept;

    /// @brief Get the position from an LPARAM
    [[nodiscard]] Point2D_u32 get_position_from_lparam(LPARAM l_param) noexcept;

    /// @brief Paint a rect with a specified brush
    [[nodiscard]] bool        paint_rect(HWND h_wnd, RECT &rect, HBRUSH brush) noexcept;

    /// @brief Utility for building Win32 windows
    class WindowBuilder
    {
      public:
        [[nodiscard]] WindowBuilder(HINSTANCE             &h_instance,
                                    const std::string_view window_name) noexcept
            : m_h_instance{ h_instance }, m_window_name{ to_lpcwstr(window_name) }
        {
        }

        /// @brief Build the configured window into an HWND
        HWND
        build() noexcept
        {
            {
                RECT border_rect = { .left = 0, .top = 0, .right = 0, .bottom = 0 };
                AdjustWindowRectEx(std::addressof(border_rect), m_window_style, FALSE, m_ex_style);

                m_width += border_rect.right - border_rect.left;
                m_height += border_rect.bottom - border_rect.top;
            }

            // TODO: probably a better way to guard this.
            // The lp_param should always be set because this is how we get the display
            // object in the
            if ( !m_lp_param )
                {
                    return nullptr;
                }

            return CreateWindowExW(m_ex_style, m_class_name.c_str(), m_window_name.c_str(),
                                   m_window_style, m_at_x, m_at_y, m_width, m_height, m_parent,
                                   m_menu, m_h_instance, m_lp_param);
        }

        [[nodiscard]] WindowBuilder &
        class_name(const std::wstring cn) noexcept
        {
            m_class_name = cn;
            return *this;
        }

        [[nodiscard]] WindowBuilder &
        style(const DWORD style) noexcept
        {
            m_window_style = style;
            return *this;
        }

        [[nodiscard]] WindowBuilder &
        at_x(const int x) noexcept
        {
            m_at_x = x;
            return *this;
        }

        [[nodiscard]] WindowBuilder &
        at_y(const int y) noexcept
        {
            m_at_y = y;
            return *this;
        }

        [[nodiscard]] WindowBuilder &
        height(const int height) noexcept
        {
            m_height = height;
            return *this;
        }

        [[nodiscard]] WindowBuilder &
        width(const int width) noexcept
        {
            m_width = width;
            return *this;
        }

        [[nodiscard]] WindowBuilder &
        parent(const HWND parent) noexcept
        {
            m_parent = parent;
            return *this;
        }

        [[nodiscard]] WindowBuilder &
        menu(const HMENU menu) noexcept
        {
            m_menu = menu;
            return *this;
        }

        [[nodiscard]] WindowBuilder &
        lp_param(const LPVOID lp_param) noexcept
        {
            m_lp_param = lp_param;
            return *this;
        }

      private:
        HINSTANCE   &m_h_instance;
        std::wstring m_window_name;
        std::wstring m_class_name   = to_lpcwstr(APEX_WINDOW_CLASS_NAME);
        DWORD        m_ex_style     = DEFAULT_WINDOW_EX_STYLE;
        DWORD        m_window_style = DEFAULT_WINDOW_STYLE;
        int          m_at_x         = 0;
        int          m_at_y         = 0;
        int          m_height       = 0;
        int          m_width        = 0;
        HWND         m_parent       = nullptr;
        HMENU        m_menu         = nullptr;
        LPVOID       m_lp_param     = nullptr;
    };
} // namespace apx::sys::win32