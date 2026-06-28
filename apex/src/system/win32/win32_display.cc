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

        win32::WindowClass wc(display->m_native_data->h_instance);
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
} // namespace apx::sys