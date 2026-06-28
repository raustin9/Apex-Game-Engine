#pragma once
#include "apex/system/system.h"

namespace apx::sys::win32
{
    /// @brief The callback function that handles events sent by the window
    LRESULT CALLBACK window_procedure(HWND hWnd, UINT message, WPARAM wParam, LPARAM lPram);

    /// @brief The window class name used for Win32 window creation
    constexpr inline std::string_view APEX_WINDOW_CLASS_NAME = "APEX_WINDOW_CLASS";

    constexpr UINT                    DEFAULT_WINDOW_CLASS_STYLE = CS_DBLCLKS;

    constexpr DWORD                   DEFAULT_WINDOW_STYLE
        = WS_OVERLAPPED | WS_SYSMENU | WS_CAPTION | WS_MINIMIZEBOX | WS_MAXIMIZEBOX;

    constexpr DWORD            DEFAULT_WINDOW_EX_STYLE = WS_EX_APPWINDOW;

    /// @brief Get a std::wstring from a std::string_view
    [[nodiscard]] std::wstring to_lpcwstr(std::string_view str, const int flags = 0) noexcept;

    /// @brief Utility to analog to WNDCLASSEX
    struct WindowClass
    {
        static constexpr UINT CB_SIZE = sizeof(WNDCLASSEXW);

        [[nodiscard]] explicit WindowClass(const HINSTANCE h_instance) noexcept
            : h_instance{ h_instance }
        {
        }

        HINSTANCE    h_instance;
        UINT         style      = DEFAULT_WINDOW_CLASS_STYLE;
        HICON        icon       = LoadIcon(nullptr, IDI_APPLICATION);
        HCURSOR      cursor     = LoadCursor(nullptr, IDC_ARROW);
        HBRUSH       background = nullptr;
        LPCWSTR      menu_name  = nullptr;
        std::wstring class_name = to_lpcwstr(APEX_WINDOW_CLASS_NAME);
        // WNDPROC   window_procedure = window_procedure;

        int          cb_cls_extra = 0;
        int          cb_wnd_extra = 0;

        /// @brief Get the WNDCLASSEX analog of this struct
        [[nodiscard]] WNDCLASSEXW
        make() const noexcept
        {
            return WNDCLASSEXW{
                .cbSize        = CB_SIZE,
                .style         = style,
                .lpfnWndProc   = ::apx::sys::win32::window_procedure,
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

            if ( !RegisterClassExW(std::addressof(wc)) )
                {
                    return false;
                }
            return true;
        }
    };

    /// @brief Attempt to show the window
    /// @param h_wnd The HWND window to show
    /// @param flags The flags used to open with. Defaults to SW_SHOW
    /// @return true on success false otherwise
    [[nodiscard]] bool show_window(const HWND h_wnd, const int flags = SW_SHOW) noexcept;

    /// @brief Wrapper for GetWindowRect
    [[nodiscard]] RECT get_window_rect(const HWND h_wnd) noexcept;

    /// @brief Set the title of a window
    [[nodiscard]] bool set_window_title(const HWND h_wnd, LPCSTR const title,
                                        WPARAM wparam = 0) noexcept;

    [[nodiscard]] bool resize_window(const HWND h_wnd, const int new_width, const int new_height,
                                     const int flags = SWP_NOMOVE | SWP_NOZORDER) noexcept;

    /// @brief Attempt to reposition the window to new x and y position
    [[nodiscard]] bool reposition_window(const HWND h_wnd, const int new_x, const int new_y,
                                         const int flags
                                         = SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE) noexcept;

    /// @brief Utility for building Win32 windows
    class WindowBuilder
    {
      public:
        [[nodiscard]] WindowBuilder(HINSTANCE &h_instance, const LPCSTR window_name) noexcept
            : m_h_instance{ h_instance }, m_window_name{ window_name }
        {
        }

        /// @brief Build the configured window into an HWND
        HWND
        build() noexcept
        {
            {
                RECT border_rect = { .left = 0, .top = 0, .right = 0, .bottom = 0 };
                AdjustWindowRectEx(std::addressof(border_rect), m_window_style, FALSE, m_ex_style);

                m_at_x += border_rect.left;
                m_at_y += border_rect.left;

                m_width += border_rect.right - border_rect.left;
                m_height += border_rect.bottom - border_rect.top;
            }

            return CreateWindowExW(
                m_ex_style, m_class_name.c_str(), to_lpcwstr(m_window_name).c_str(), m_window_style,
                m_at_x, m_at_y, m_width, m_height, m_parent, m_menu, m_h_instance, m_lp_param);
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
        LPCSTR       m_window_name;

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