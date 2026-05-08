#include "MouseInput.h"

#include "Definitions.h"

namespace
{

bool FillMouseInput(INPUT& Input, EMouseButton MouseButton, bool IsDown)
{
    Input = INPUT{};
    Input.type = INPUT_MOUSE;

    switch (MouseButton)
    {
        case EMouseButton::Left:
        {
            Input.mi.dwFlags = IsDown ? MOUSEEVENTF_LEFTDOWN : MOUSEEVENTF_LEFTUP;
            return true;
        }
        case EMouseButton::Right:
        {
            Input.mi.dwFlags = IsDown ? MOUSEEVENTF_RIGHTDOWN : MOUSEEVENTF_RIGHTUP;
            return true;
        }
        case EMouseButton::Middle:
        {
            Input.mi.dwFlags = IsDown ? MOUSEEVENTF_MIDDLEDOWN : MOUSEEVENTF_MIDDLEUP;
            return true;
        }
        case EMouseButton::XButton1:
        {
            Input.mi.dwFlags = IsDown ? MOUSEEVENTF_XDOWN : MOUSEEVENTF_XUP;
            Input.mi.mouseData = XBUTTON1;
            return true;
        }
        case EMouseButton::XButton2:
        {
            Input.mi.dwFlags = IsDown ? MOUSEEVENTF_XDOWN : MOUSEEVENTF_XUP;
            Input.mi.mouseData = XBUTTON2;
            return true;
        }
    }

    return false;
}

} // namespace

void MouseInput::Press(EMouseButton MouseButton)
{
    INPUT Input{};

    if (!FillMouseInput(Input, MouseButton, true))
    {
        return;
    }

    SendInput(1, &Input, sizeof(INPUT));
}

void MouseInput::Release(EMouseButton MouseButton)
{
    INPUT Input{};

    if (!FillMouseInput(Input, MouseButton, false))
    {
        return;
    }

    SendInput(1, &Input, sizeof(INPUT));
}

void MouseInput::Click(EMouseButton MouseButton)
{
    INPUT Inputs[2]{};

    if (!FillMouseInput(Inputs[0], MouseButton, true))
    {
        return;
    }

    if (!FillMouseInput(Inputs[1], MouseButton, false))
    {
        return;
    }

    SendInput(2, Inputs, sizeof(INPUT));
}
