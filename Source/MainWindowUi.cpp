#include "MainWindowUi.h"

#include "MouseInput.h"
#include <chrono>
#include <thread>
#include <timeapi.h>

namespace
{

int GetFontHeightPixels(HFONT Font)
{
    HDC ScreenDC = GetDC(nullptr);

    if (!ScreenDC)
    {
        return 18;
    }

    HGDIOBJ OldFont = nullptr;

    if (Font)
    {
        OldFont = SelectObject(ScreenDC, Font);
    }

    TEXTMETRICW TextMetric{};

    if (!GetTextMetricsW(ScreenDC, &TextMetric))
    {
        if (OldFont)
        {
            SelectObject(ScreenDC, OldFont);
        }

        ReleaseDC(nullptr, ScreenDC);
        return 18;
    }

    if (OldFont)
    {
        SelectObject(ScreenDC, OldFont);
    }

    ReleaseDC(nullptr, ScreenDC);

    return TextMetric.tmHeight;
}

} // namespace

bool MainWindowUi::InitializeResources(HINSTANCE InInstance)
{
    HInstance = InInstance;

    timeBeginPeriod(1);

    BackgroundBrush = CreateSolidBrush(RGB(30, 30, 30));
    ButtonBackgroundBrush = CreateSolidBrush(RGB(50, 50, 50));
    EditBackgroundBrush = CreateSolidBrush(RGB(50, 50, 50));

    TextLabelFont = CreateUiFont(18);
    ButtonFont = CreateUiFont(10);

    if (!BackgroundBrush || !ButtonBackgroundBrush || !EditBackgroundBrush || !TextLabelFont || !ButtonFont)
    {
        DestroyResources();
        return false;
    }

    return true;
}

void MainWindowUi::DestroyResources()
{
    StopAutoClickThread();

    if (OwnerHwnd)
    {
        OwnerHwnd = nullptr;
    }

    if (TextLabelFont)
    {
        DeleteObject(TextLabelFont);
        TextLabelFont = nullptr;
    }

    if (ButtonFont)
    {
        DeleteObject(ButtonFont);
        ButtonFont = nullptr;
    }

    if (EditBackgroundBrush)
    {
        DeleteObject(EditBackgroundBrush);
        EditBackgroundBrush = nullptr;
    }

    if (ButtonBackgroundBrush)
    {
        DeleteObject(ButtonBackgroundBrush);
        ButtonBackgroundBrush = nullptr;
    }

    if (BackgroundBrush)
    {
        DeleteObject(BackgroundBrush);
        BackgroundBrush = nullptr;
    }

    timeEndPeriod(1);
}

bool MainWindowUi::CreateControls(HWND Hwnd)
{
    OwnerHwnd = Hwnd;

    TextLabel = CreateWindowExW(
        0,
        L"STATIC",
        L"滑鼠連點：停用",
        WS_CHILD | WS_VISIBLE | SS_CENTER,
        0,
        0,
        100,
        40,
        Hwnd,
        nullptr,
        HInstance,
        nullptr);

    if (!TextLabel)
    {
        return false;
    }

    IntervalLabel = CreateWindowExW(
        0,
        L"STATIC",
        L"間隔(毫秒)",
        WS_CHILD | WS_VISIBLE | SS_CENTERIMAGE,
        0,
        0,
        100,
        30,
        Hwnd,
        nullptr,
        HInstance,
        nullptr);

    if (!IntervalLabel)
    {
        return false;
    }

    IntervalEdit = CreateWindowExW(
        0,
        L"EDIT",
        L"1",
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_NUMBER | ES_CENTER | ES_AUTOHSCROLL,
        0,
        0,
        80,
        30,
        Hwnd,
        reinterpret_cast<HMENU>(IntervalEditId),
        HInstance,
        nullptr);

    if (!IntervalEdit)
    {
        return false;
    }

    LONG_PTR IntervalEditStyle = GetWindowLongPtrW(IntervalEdit, GWL_STYLE);
    SetWindowLongPtrW(IntervalEdit, GWL_STYLE, IntervalEditStyle & ~WS_BORDER);

    LONG_PTR IntervalEditExStyle = GetWindowLongPtrW(IntervalEdit, GWL_EXSTYLE);
    SetWindowLongPtrW(IntervalEdit, GWL_EXSTYLE, IntervalEditExStyle & ~WS_EX_CLIENTEDGE);

    SetWindowPos(
        IntervalEdit,
        nullptr,
        0,
        0,
        0,
        0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);

    ClickButton = CreateWindowExW(
        0,
        L"BUTTON",
        L"啟動",
        WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
        0,
        0,
        100,
        40,
        Hwnd,
        reinterpret_cast<HMENU>(ButtonClickId),
        HInstance,
        nullptr);

    if (!ClickButton)
    {
        return false;
    }

    SendMessageW(
        TextLabel,
        WM_SETFONT,
        reinterpret_cast<WPARAM>(TextLabelFont),
        TRUE);

    SendMessageW(
        IntervalLabel,
        WM_SETFONT,
        reinterpret_cast<WPARAM>(ButtonFont),
        TRUE);

    SendMessageW(
        IntervalEdit,
        WM_SETFONT,
        reinterpret_cast<WPARAM>(ButtonFont),
        TRUE);

    SendMessageW(
        ClickButton,
        WM_SETFONT,
        reinterpret_cast<WPARAM>(ButtonFont),
        TRUE);

    if (!RegisterRawMouseInput(Hwnd))
    {
        return false;
    }

    UpdateIntervalFromEdit();
    StartAutoClickThread();

    LayoutControls(Hwnd);

    return true;
}

void MainWindowUi::LayoutControls(HWND Hwnd)
{
    if (!TextLabel || !IntervalLabel || !IntervalEdit || !ClickButton)
    {
        return;
    }

    RECT ClientRect{};
    GetClientRect(Hwnd, &ClientRect);

    int ClientWidth = ClientRect.right - ClientRect.left;
    int ClientHeight = ClientRect.bottom - ClientRect.top;

    constexpr int TextLabelHeight = 40;
    constexpr int ButtonHeight = 70;
    constexpr int TextToIntervalGap = 12;
    constexpr int IntervalToButtonGap = 18;
    constexpr int IntervalLabelWidth = 95;
    constexpr int IntervalEditWidth = 80;
    constexpr int IntervalInnerGap = 8;

    int IntervalEditHeight = GetFontHeightPixels(ButtonFont) + 6;

    if (IntervalEditHeight < 24)
    {
        IntervalEditHeight = 24;
    }

    int IntervalRowHeight = IntervalEditHeight;

    if (IntervalRowHeight < 30)
    {
        IntervalRowHeight = 30;
    }

    int TotalControlsHeight =
        TextLabelHeight +
        TextToIntervalGap +
        IntervalRowHeight +
        IntervalToButtonGap +
        ButtonHeight;

    int StartY = (ClientHeight - TotalControlsHeight) / 2;

    if (StartY < 0)
    {
        StartY = 0;
    }

    int TextLabelWidth = ClientWidth;
    int TextLabelX = 0;
    int TextLabelY = StartY;

    MoveWindow(
        TextLabel,
        TextLabelX,
        TextLabelY,
        TextLabelWidth,
        TextLabelHeight,
        true);

    int IntervalRowWidth = IntervalLabelWidth + IntervalInnerGap + IntervalEditWidth;
    int IntervalRowX = (ClientWidth - IntervalRowWidth) / 2;
    int IntervalRowY = TextLabelY + TextLabelHeight + TextToIntervalGap;

    MoveWindow(
        IntervalLabel,
        IntervalRowX,
        IntervalRowY,
        IntervalLabelWidth,
        IntervalRowHeight,
        true);

    int IntervalEditY = IntervalRowY + (IntervalRowHeight - IntervalEditHeight) / 2;

    MoveWindow(
        IntervalEdit,
        IntervalRowX + IntervalLabelWidth + IntervalInnerGap,
        IntervalEditY,
        IntervalEditWidth,
        IntervalEditHeight,
        true);

    int ButtonWidth = ClientWidth * 8 / 10;
    int ButtonX = (ClientWidth - ButtonWidth) / 2;
    int ButtonY = IntervalRowY + IntervalRowHeight + IntervalToButtonGap;

    MoveWindow(
        ClickButton,
        ButtonX,
        ButtonY,
        ButtonWidth,
        ButtonHeight,
        true);
}

bool MainWindowUi::HandleControlColorStatic(WPARAM WParam, LPARAM LParam, LRESULT& Result)
{
    HDC Hdc = reinterpret_cast<HDC>(WParam);
    HWND ControlHwnd = reinterpret_cast<HWND>(LParam);

    if (ControlHwnd != TextLabel && ControlHwnd != IntervalLabel)
    {
        return false;
    }

    SetBkMode(Hdc, TRANSPARENT);
    SetTextColor(Hdc, RGB(224, 224, 224));

    Result = reinterpret_cast<LRESULT>(BackgroundBrush);
    return true;
}

bool MainWindowUi::HandleControlColorEdit(WPARAM WParam, LPARAM LParam, LRESULT& Result)
{
    HDC Hdc = reinterpret_cast<HDC>(WParam);
    HWND ControlHwnd = reinterpret_cast<HWND>(LParam);

    if (ControlHwnd != IntervalEdit)
    {
        return false;
    }

    SetBkMode(Hdc, OPAQUE);
    SetBkColor(Hdc, RGB(50, 50, 50));
    SetTextColor(Hdc, RGB(224, 224, 224));

    Result = reinterpret_cast<LRESULT>(EditBackgroundBrush);
    return true;
}

bool MainWindowUi::HandleDrawItem(LPARAM LParam)
{
    auto* DrawItem = reinterpret_cast<DRAWITEMSTRUCT*>(LParam);

    if (!DrawItem || DrawItem->CtlID != ButtonClickId)
    {
        return false;
    }

    DrawButton(*DrawItem);
    return true;
}

bool MainWindowUi::HandleCommand(WPARAM WParam)
{
    int ControlId = LOWORD(WParam);
    int EventCode = HIWORD(WParam);

    if (ControlId == ButtonClickId && EventCode == BN_CLICKED)
    {
        bool NewEnabled = !bIsHoldClickEnabled.load(std::memory_order_relaxed);
        bIsHoldClickEnabled.store(NewEnabled, std::memory_order_relaxed);

        SetWindowTextW(
            ClickButton,
            NewEnabled ? L"停用" : L"啟動");

        SetWindowTextW(
            TextLabel,
            NewEnabled ? L"滑鼠連點：啟動" : L"滑鼠連點：停用");

        if (!NewEnabled)
        {
            SetXButton2Down(false);
        }

        InvalidateRect(ClickButton, nullptr, TRUE);
        InvalidateRect(TextLabel, nullptr, TRUE);

        return true;
    }

    if (ControlId == IntervalEditId && EventCode == EN_CHANGE)
    {
        UpdateIntervalFromEdit();
        return true;
    }

    return false;
}

bool MainWindowUi::HandleTimer([[maybe_unused]] WPARAM WParam)
{
    // 連點已改由 AutoClickThread 處理，避免 WM_TIMER 在 1ms 間隔下不穩定。
    return false;
}

bool MainWindowUi::HandleRawInput(LPARAM LParam)
{
    UINT DataSize = 0;

    if (GetRawInputData(
            reinterpret_cast<HRAWINPUT>(LParam),
            RID_INPUT,
            nullptr,
            &DataSize,
            sizeof(RAWINPUTHEADER)) != 0)
    {
        return false;
    }

    if (DataSize == 0)
    {
        return false;
    }

    BYTE Buffer[sizeof(RAWINPUT)]{};

    if (DataSize > sizeof(Buffer))
    {
        return false;
    }

    UINT ReadSize = GetRawInputData(
        reinterpret_cast<HRAWINPUT>(LParam),
        RID_INPUT,
        Buffer,
        &DataSize,
        sizeof(RAWINPUTHEADER));

    if (ReadSize == static_cast<UINT>(-1))
    {
        return false;
    }

    auto* RawInput = reinterpret_cast<RAWINPUT*>(Buffer);

    if (RawInput->header.dwType != RIM_TYPEMOUSE)
    {
        return true;
    }

    USHORT ButtonFlags = RawInput->data.mouse.usButtonFlags;

    if (ButtonFlags & RI_MOUSE_BUTTON_5_DOWN)
    {
        SetXButton2Down(true);
    }

    if (ButtonFlags & RI_MOUSE_BUTTON_5_UP)
    {
        SetXButton2Down(false);
    }

    return true;
}

HFONT MainWindowUi::CreateUiFont(int PointSize)
{
    HDC ScreenDC = GetDC(nullptr);

    int FontHeight = -MulDiv(
        PointSize,
        GetDeviceCaps(ScreenDC, LOGPIXELSY),
        72);

    ReleaseDC(nullptr, ScreenDC);

    return CreateFontW(
        FontHeight,
        0,
        0,
        0,
        FW_NORMAL,
        false,
        false,
        false,
        DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE,
        L"Microsoft YaHei");
}

void MainWindowUi::DrawButton(const DRAWITEMSTRUCT& DrawItem)
{
    HDC Hdc = DrawItem.hDC;
    RECT Rect = DrawItem.rcItem;

    FillRect(Hdc, &Rect, ButtonBackgroundBrush);

    if (DrawItem.itemState & ODS_SELECTED)
    {
        OffsetRect(&Rect, 1, 1);
    }

    wchar_t ButtonText[256]{};
    GetWindowTextW(DrawItem.hwndItem, ButtonText, 256);

    SetBkMode(Hdc, TRANSPARENT);
    SetTextColor(Hdc, RGB(224, 224, 224));

    auto OldFont = reinterpret_cast<HFONT>(
        SelectObject(Hdc, ButtonFont));

    DrawTextW(
        Hdc,
        ButtonText,
        -1,
        &Rect,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    SelectObject(Hdc, OldFont);
}

bool MainWindowUi::RegisterRawMouseInput(HWND Hwnd)
{
    RAWINPUTDEVICE RawInputDevice{};
    RawInputDevice.usUsagePage = 0x01;
    RawInputDevice.usUsage = 0x02;
    RawInputDevice.dwFlags = RIDEV_INPUTSINK;
    RawInputDevice.hwndTarget = Hwnd;

    return RegisterRawInputDevices(
               &RawInputDevice,
               1,
               sizeof(RAWINPUTDEVICE)) == TRUE;
}

bool MainWindowUi::IsTriggerButtonDown() const
{
    return bIsXButton2Down.load(std::memory_order_relaxed) ||
           ((GetAsyncKeyState(VK_XBUTTON2) & 0x8000) != 0) ||
           ((GetAsyncKeyState(VK_BROWSER_FORWARD) & 0x8000) != 0);
}

bool MainWindowUi::ShouldSkipAutoClickBecauseCursorIsOnClickButton() const
{
    if (!ClickButton)
    {
        return false;
    }

    POINT CursorPosition{};

    if (!GetCursorPos(&CursorPosition))
    {
        return false;
    }

    HWND HwndAtCursor = WindowFromPoint(CursorPosition);

    if (!HwndAtCursor)
    {
        return false;
    }

    return HwndAtCursor == ClickButton || IsChild(ClickButton, HwndAtCursor);
}

void MainWindowUi::SetXButton2Down(bool bIsDown)
{
    bIsXButton2Down.store(bIsDown, std::memory_order_relaxed);
}

void MainWindowUi::UpdateIntervalFromEdit()
{
    if (!IntervalEdit)
    {
        return;
    }

    wchar_t Buffer[32]{};
    GetWindowTextW(IntervalEdit, Buffer, 32);

    if (Buffer[0] == L'\0')
    {
        return;
    }

    wchar_t* End = nullptr;
    unsigned long ParsedValue = std::wcstoul(Buffer, &End, 10);

    if (End == Buffer)
    {
        return;
    }

    if (ParsedValue < MinAutoClickIntervalMs)
    {
        ParsedValue = MinAutoClickIntervalMs;
    }

    AutoClickIntervalMs.store(static_cast<UINT>(ParsedValue), std::memory_order_relaxed);
}

void MainWindowUi::StartAutoClickThread()
{
    if (AutoClickThread.joinable())
    {
        return;
    }

    AutoClickThread = std::jthread(
        [this](std::stop_token StopToken)
    {
        AutoClickLoop(StopToken);
    });
}

void MainWindowUi::StopAutoClickThread()
{
    if (AutoClickThread.joinable())
    {
        AutoClickThread.request_stop();
        AutoClickThread.join();
    }
}

void MainWindowUi::AutoClickLoop(std::stop_token StopToken)
{
    while (!StopToken.stop_requested())
    {
        if (bIsHoldClickEnabled.load(std::memory_order_relaxed) &&
            IsTriggerButtonDown() &&
            !ShouldSkipAutoClickBecauseCursorIsOnClickButton())
        {
            MouseInput::Click(EMouseButton::Left);
        }

        UINT CurrentIntervalMs = AutoClickIntervalMs.load(std::memory_order_relaxed);

        if (CurrentIntervalMs < MinAutoClickIntervalMs)
        {
            CurrentIntervalMs = MinAutoClickIntervalMs;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(CurrentIntervalMs));
    }
}
