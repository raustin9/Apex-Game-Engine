#include "detail.h"

namespace apx::sys::win32
{
    Key::Code
    translate_key(const WPARAM w_param, const LPARAM l_param) noexcept
    {
        // Extract extended key flag from lParam
        const bool isExtended = (l_param & (1 << 24)) != 0;

        switch ( w_param )
            {
            case 'A':
                return Key::Code::A;
            case 'B':
                return Key::Code::B;
            case 'C':
                return Key::Code::C;
            case 'D':
                return Key::Code::D;
            case 'E':
                return Key::Code::E;
            case 'F':
                return Key::Code::F;
            case 'G':
                return Key::Code::G;
            case 'H':
                return Key::Code::H;
            case 'I':
                return Key::Code::I;
            case 'J':
                return Key::Code::J;
            case 'K':
                return Key::Code::K;
            case 'L':
                return Key::Code::L;
            case 'M':
                return Key::Code::M;
            case 'N':
                return Key::Code::N;
            case 'O':
                return Key::Code::O;
            case 'P':
                return Key::Code::P;
            case 'Q':
                return Key::Code::Q;
            case 'R':
                return Key::Code::R;
            case 'S':
                return Key::Code::S;
            case 'T':
                return Key::Code::T;
            case 'U':
                return Key::Code::U;
            case 'V':
                return Key::Code::V;
            case 'W':
                return Key::Code::W;
            case 'X':
                return Key::Code::X;
            case 'Y':
                return Key::Code::Y;
            case 'Z':
                return Key::Code::Z;

            case '1':
                return Key::Code::Num1;
            case '2':
                return Key::Code::Num2;
            case '3':
                return Key::Code::Num3;
            case '4':
                return Key::Code::Num4;
            case '5':
                return Key::Code::Num5;
            case '6':
                return Key::Code::Num6;
            case '7':
                return Key::Code::Num7;
            case '8':
                return Key::Code::Num8;
            case '9':
                return Key::Code::Num9;
            case '0':
                return Key::Code::Num0;

            case VK_ESCAPE:
                return Key::Code::Esc;
            case VK_SPACE:
                return Key::Code::Space;
            case VK_RETURN:
                return Key::Code::Enter;
            case VK_BACK:
                return Key::Code::Backspace;
            case VK_TAB:
                return Key::Code::Tab;
            case VK_PAUSE:
                return Key::Code::Pause;

            // Left/Right disambiguated keys — requires checking scan code + extended bit
            case VK_CONTROL:
                // TODO: check VK_RCONTROL & VK_LCONTROl
                return isExtended ? Key::Code::RightCtrl : Key::Code::LeftCtrl;
            case VK_LSHIFT:
                return Key::Code::LeftShift;
            case VK_RSHIFT:
                return Key::Code::RightShift;
            case VK_MENU:
                return isExtended ? Key::Code::Menu : Key::Code::Menu; // Both map to Menu (Alt)
            case VK_LWIN:
                return Key::Code::LeftSystem;
            case VK_RWIN:
                return Key::Code::RightSystem;

            case VK_OEM_4:
                return Key::Code::LeftBracket; // [
            case VK_OEM_6:
                return Key::Code::RightBracket; // ]
            case VK_OEM_1:
                return Key::Code::Semicolon; // ;
            case VK_OEM_7:
                return Key::Code::Apostrophe; // '
            case VK_OEM_COMMA:
                return Key::Code::Comma; // ,
            case VK_OEM_PERIOD:
                return Key::Code::Period; // .
            case VK_OEM_2:
                return Key::Code::ForwardSlash; // /
            case VK_OEM_5:
                return Key::Code::BackSlash; /* \ */
            case VK_OEM_3:
                return Key::Code::Grave; // `
            case VK_OEM_PLUS:
                return Key::Code::Equal; // =
            case VK_OEM_MINUS:
                return Key::Code::Hyphen; // -

            case VK_PRIOR:
                return Key::Code::PageUp;
            case VK_NEXT:
                return Key::Code::PageDown;
            case VK_END:
                return Key::Code::End;
            case VK_HOME:
                return Key::Code::Home;
            case VK_INSERT:
                return Key::Code::Insert;
            case VK_DELETE:
                return Key::Code::Delete;

            case VK_ADD:
                return Key::Code::Add;
            case VK_SUBTRACT:
                return Key::Code::Subtract;
            case VK_MULTIPLY:
                return Key::Code::Multiply;
            case VK_DIVIDE:
                return Key::Code::Divide;

            case VK_LEFT:
                return Key::Code::ArrowLeft;
            case VK_RIGHT:
                return Key::Code::ArrowRight;
            case VK_UP:
                return Key::Code::ArrowUp;
            case VK_DOWN:
                return Key::Code::ArrowDown;

            case VK_F1:
                return Key::Code::Fn1;
            case VK_F2:
                return Key::Code::Fn2;
            case VK_F3:
                return Key::Code::Fn3;
            case VK_F4:
                return Key::Code::Fn4;
            case VK_F5:
                return Key::Code::Fn5;
            case VK_F6:
                return Key::Code::Fn6;
            case VK_F7:
                return Key::Code::Fn7;
            case VK_F8:
                return Key::Code::Fn8;
            case VK_F9:
                return Key::Code::Fn9;
            case VK_F10:
                return Key::Code::Fn10;
            case VK_F11:
                return Key::Code::Fn11;
            case VK_F12:
                return Key::Code::Fn12;
            case VK_F13:
                return Key::Code::Fn13;
            case VK_F14:
                return Key::Code::Fn14;
            case VK_F15:
                return Key::Code::Fn15;

            default:
                return Key::Code::Unknown;
            }
    }
} // namespace apx::sys::win32
