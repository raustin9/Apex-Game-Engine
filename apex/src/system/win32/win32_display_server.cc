#include "apex/system/system.h"

namespace apx::sys
{
    struct DisplayServer::NativeData
    {
    };

    DisplayServer::DisplayServer() noexcept {}

    DisplayServer::~DisplayServer() noexcept {}

    expected<std::shared_ptr<DisplayServer>, SystemError>
    DisplayServer::create() noexcept
    {
        std::shared_ptr<DisplayServer> server{ new DisplayServer{} };

        return server;
    }

    expected<std::shared_ptr<Display>, SystemError>
    DisplayServer::spawn_display(const Display::CreateOptions &options) noexcept
    {
        expected<std::shared_ptr<Display>, SystemError> exp_display
            = Display::create(options, this);

        if ( !exp_display )
            {
                return unexpected(exp_display.error());
            }

        std::shared_ptr<Display> display{ exp_display.value() };
        m_displays.insert({ display->handle(), display });

        return display;
    }

    void
    DisplayServer::pump_events() noexcept
    {
        MSG msg;
        const HWND h_wnd = nullptr;
        constexpr UINT w_msg_filter_min = 0;
        constexpr UINT w_msg_filter_max = 0;
        constexpr UINT remove_message = PM_REMOVE;

        while (PeekMessageA(&msg, h_wnd, w_msg_filter_min, w_msg_filter_max, remove_message))
            {
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            }
    }

    void
    DisplayServer::native_shutdown() noexcept
    {
    }
}