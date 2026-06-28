#include "detail.h"
#include <iostream>

namespace apx::sys::win32
{
    template <typename T>
    T *
    get_userdata(const HWND h_wnd, const UINT message, const LPARAM l_param) noexcept
    {
        T *userdata = nullptr;

        if ( message == WM_NCCREATE )
            {
                const CREATESTRUCT *create = reinterpret_cast<CREATESTRUCT *>(l_param);
                userdata                   = reinterpret_cast<T *>(create->lpCreateParams);
                SetWindowLongPtr(h_wnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(userdata));
            }
        else
            {
                userdata = reinterpret_cast<T *>(GetWindowLongPtr(h_wnd, GWLP_USERDATA));
            }

        return userdata;
    }

    LRESULT CALLBACK
    window_procedure(const HWND h_wnd, const UINT message, const WPARAM w_param,
                     const LPARAM l_param)
    {
        Display *display = get_userdata<Display>(h_wnd, message, l_param);

        switch ( message )
            {
            case WM_NCCREATE:
                // no-op: this should be handled by get_userdata(...)
                break;

            // This notifies the OS that erasing the screen is handled by our application
            case WM_ERASEBKGND:
                return TRUE;

            case WM_CLOSE:
                display->__dispatch_event<DisplayClose>({});
                return TRUE;

            // TODO: ensure correct behavior for this
            case WM_DESTROY:
                {
                    constexpr int exit_code = 0;
                    PostQuitMessage(exit_code);
                    return FALSE;
                }

            case WM_SIZE:
                {
                    const RECT         client_bounds = get_client_rect(h_wnd);
                    const Extent2D_u32 extent{
                        .width  = Width_u32(client_bounds.right - client_bounds.left),
                        .height = Height_u32(client_bounds.bottom - client_bounds.top)
                    };

                    display->__dispatch_event<DisplayResized>({ .extent = extent });
                }
                break;

            case WM_PAINT:
                {
                    RECT client_rect = get_client_rect(h_wnd);
                    (void)paint_rect(h_wnd, client_rect,
                                     reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1));
                }
                break;

            case WM_KEYDOWN:
            case WM_KEYUP:
            case WM_SYSKEYDOWN:
            case WM_SYSKEYUP:
                {
                    Key::Code key_code = translate_key(w_param, l_param);
                    if ( WM_KEYDOWN == message || WM_SYSKEYDOWN == message )
                        {
                            display->__dispatch_event<KeyDown>({ .key = key_code });
                        }
                    else
                        {
                            display->__dispatch_event<KeyUp>({ .key = key_code });
                        }
                }
                break;

                // TODO: mouse move
                // TODO: mouse buttons

            default:
                break;
            }

        return DefWindowProcW(h_wnd, message, w_param, l_param);
    }
} // namespace apx::sys::win32