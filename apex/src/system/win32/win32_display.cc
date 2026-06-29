#include "apex/system/system.h"
#include "detail/detail.h"

namespace apx::sys
{
    struct Display::NativeData
    {
        HINSTANCE h_instance = GetModuleHandle(nullptr);
        HWND      h_wnd      = nullptr;
        bool      is_open    = false;
    };

    Display::Display(const CreateOptions &options, DisplayServer *server) noexcept
        : m_title(options.title), m_max_aspect_ratio(options.max_aspect_ratio),
          m_min_aspect_ratio(options.min_aspect_ratio), m_current_extent(options.extent),
          m_handle{ Handle_u32::make() }, m_server{ server },
          m_native_data{ std::make_unique<NativeData>() }
    {
    }

    Display::~Display() noexcept {}

    expected<std::shared_ptr<Display>, SystemError>
    Display::create(const CreateOptions &options, DisplayServer *server) noexcept
    {
        std::shared_ptr<Display> display{
            new Display{ options, server }
        };

        const win32::WindowClass wc(display->m_native_data->h_instance, Display::window_procedure);
        if ( !wc.try_register() )
            {
                return unexpected(
                    SystemError(ErrorCode::DisplayInitFailed, "Failed to register window class"));
            }

        display->m_native_data->h_wnd
            = win32::WindowBuilder(display->m_native_data->h_instance, display->title())
                  .class_name(wc.class_name)
                  .width(options.extent.width)
                  .height(options.extent.height)
                  .lp_param(display.get())
                  .build();

        if ( display->m_native_data->h_wnd == nullptr )
            {
                return unexpected(
                    SystemError(ErrorCode::DisplayInitFailed, "Failed to create hwnd"));
            }

        display->m_native_data->is_open = win32::show_window(display->m_native_data->h_wnd);
        if ( !win32::update_window(display->m_native_data->h_wnd) )
            {
                return unexpected(
                    SystemError(ErrorCode::DisplayInitFailed, "Failed to update hwnd"));
            }

        return display;
    }

    bool
    Display::set_title(const std::string_view title) noexcept
    {
        const std::wstring converted_title = win32::to_lpcwstr(title);
        const bool result = win32::set_window_title(m_native_data->h_wnd, converted_title.c_str());
        if ( result )
            {
                m_title = title;
            }

        return result;
    }

    bool
    Display::request_close() noexcept
    {
        if ( m_native_data->is_open )
            {
                return SUCCEEDED(SendMessageW(m_native_data->h_wnd, WM_CLOSE, 0, 0));
            }

        return false;
    }

    bool
    Display::resize(const Extent2D_u32 extent) noexcept
    {
        const bool result = win32::resize_window(m_native_data->h_wnd, extent.width, extent.height);
        if ( result )
            {
                m_current_extent = extent;
            }

        return result;
    }

    bool
    Display::reposition(const Point2D_u32 origin) noexcept
    {
        return win32::reposition_window(m_native_data->h_wnd, origin.x, origin.y);
    }

    Width_u32
    Display::inner_width() const noexcept
    {
        return m_current_extent.width;
    }

    Height_u32
    Display::inner_height() const noexcept
    {
        return m_current_extent.height;
    }

    bool
    Display::is_open() const noexcept
    {
        return m_native_data->is_open;
    }

    Point2D_u32
    Display::origin() const noexcept
    {
        const RECT window_rect = win32::get_window_rect(m_native_data->h_wnd);

        return Point2D_u32{ static_cast<std::uint32_t>(window_rect.left),
                            static_cast<std::uint32_t>(window_rect.top) };
    }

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
    Display::window_procedure(HWND h_wnd, const UINT message, const WPARAM w_param,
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
                std::cout << "CLOSING WINDOW\n";
                display->m_native_data->is_open = false;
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
                    const RECT client_bounds = win32::get_client_rect(h_wnd);
                    display->__handle_resize(Width_u32(client_bounds.right - client_bounds.left),
                                             Height_u32(client_bounds.bottom - client_bounds.top));
                }
                break;

            case WM_PAINT:
                {
                    RECT client_rect = win32::get_client_rect(h_wnd);
                    (void)win32::paint_rect(h_wnd, client_rect,
                                            reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1));
                }
                break;

            case WM_MOVE:
                {
                    display->__dispatch_event<DisplayMoved>(
                        { .new_origin = win32::get_position_from_lparam(l_param) });
                }
                break;

            case WM_MOUSEMOVE:
                {
                    Point2D_u32 position = win32::get_position_from_lparam(l_param);
                    display->__dispatch_event<MouseMoved>(
                        { .position = Vec2u(position.x, position.y) });
                }
                break;

            case WM_KEYDOWN:
            case WM_KEYUP:
            case WM_SYSKEYDOWN:
            case WM_SYSKEYUP:
                {
                    const bool pressed = WM_KEYDOWN == message || WM_SYSKEYDOWN == message;
                    display->__handle_key(win32::translate_key(w_param, l_param),
                                          pressed ? KeyState::DOWN : KeyState::UP);
                }
                break;

                // TODO: mouse move
                // TODO: mouse buttons

            default:
                break;
            }

        return DefWindowProcW(h_wnd, message, w_param, l_param);
    }
} // namespace apx::sys