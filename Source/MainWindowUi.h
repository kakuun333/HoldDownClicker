#pragma once

#include "Definitions.h"
#include <atomic>
#include <thread>

struct WindowSize
{
    int Width{ 0 };
    int Height{ 0 };
};

class MainWindowUi
{
public:
    explicit MainWindowUi(WindowSize InSize) { Size = InSize; }

    WindowSize GetSize() const { return Size; }

    bool InitializeResources(HINSTANCE InInstance);

    void DestroyResources();

    bool CreateControls(HWND Hwnd);

    void LayoutControls(HWND Hwnd);

    bool HandleControlColorStatic(WPARAM WParam, LPARAM LParam, LRESULT& Result);

    bool HandleControlColorEdit(WPARAM WParam, LPARAM LParam, LRESULT& Result);

    bool HandleDrawItem(LPARAM LParam);

    bool HandleCommand(WPARAM WParam);

    bool HandleTimer(WPARAM WParam);

    bool HandleRawInput(LPARAM LParam);

private:
    static HFONT CreateUiFont(int PointSize);

    void DrawButton(const DRAWITEMSTRUCT& DrawItem);

    bool RegisterRawMouseInput(HWND Hwnd);

    bool IsTriggerButtonDown() const;

    bool ShouldSkipAutoClickBecauseCursorIsOnClickButton() const;

    void SetXButton2Down(bool bIsDown);

    void UpdateIntervalFromEdit();

    void StartAutoClickThread();

    void StopAutoClickThread();

    void AutoClickLoop(std::stop_token StopToken);

    static constexpr int ButtonClickId{ 1001 };
    static constexpr int IntervalEditId{ 1002 };

    // 預設 1ms 連點間隔。實際精度仍會受到 Windows 排程器與目標程式處理速度影響。
    static constexpr UINT DefaultAutoClickIntervalMs{ 1 };
    static constexpr UINT MinAutoClickIntervalMs{ 1 };

    WindowSize Size{ .Width = 500, .Height = 500 };

    HINSTANCE HInstance{ nullptr };
    HWND OwnerHwnd{ nullptr };

    HWND TextLabel{ nullptr };
    HWND IntervalLabel{ nullptr };
    HWND IntervalEdit{ nullptr };
    HWND ClickButton{ nullptr };

    HBRUSH BackgroundBrush{ nullptr };
    HBRUSH ButtonBackgroundBrush{ nullptr };
    HBRUSH EditBackgroundBrush{ nullptr };

    HFONT TextLabelFont{ nullptr };
    HFONT ButtonFont{ nullptr };

    std::jthread AutoClickThread{};

    std::atomic_bool bIsHoldClickEnabled{ false };
    std::atomic_bool bIsXButton2Down{ false };
    std::atomic_uint AutoClickIntervalMs{ DefaultAutoClickIntervalMs };
};
