#pragma once

#include <cstdint>

enum class EMouseButton : uint8_t
{
    Left,
    Right,
    Middle,
    XButton1, // 前進鍵或第一側鍵
    XButton2, // 後退鍵或第二側鍵
};

class MouseInput
{
public:
    static void Press(EMouseButton MouseButton);

    static void Release(EMouseButton MouseButton);

    static void Click(EMouseButton MouseButton);
};
