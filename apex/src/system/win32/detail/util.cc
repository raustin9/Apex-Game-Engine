#include "detail.h"

#include <codecvt>

namespace apx::sys::win32
{
    std::wstring
    to_lpcwstr(const std::string_view str, const DWORD flags) noexcept
    {
        try
            {
                constexpr int cch_w_char = 0;
                const LPWSTR  lp_w_str   = nullptr;

                if ( str.empty() )
                    {
                        return std::wstring();
                    }

                const int size_needed = MultiByteToWideChar(
                    CP_UTF8, flags, str.data(), static_cast<int>(str.size()), lp_w_str, cch_w_char);

                std::wstring w_str(size_needed, 0);

                (void)MultiByteToWideChar(CP_UTF8, flags, str.data(), static_cast<int>(str.size()),
                                          w_str.data(), size_needed);

                return w_str;
            }
        catch ( std::exception &e )
            {
                (void)e;
                return std::wstring();
            }
    }
} // namespace apx::sys::win32