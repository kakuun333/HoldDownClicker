#include "MainWindowUi.h"
#include "Resource.h"

MainWindowUi Ui{
    { .Width = 280, .Height = 250 }
};

LRESULT CALLBACK WindowProc(HWND Hwnd, UINT Msg, WPARAM WParam, LPARAM LParam)
{
    switch (Msg)
    {
        case WM_CREATE:
        {
            if (!Ui.CreateControls(Hwnd))
            {
                return -1;
            }

            return 0;
        }

        case WM_SIZE:
        {
            Ui.LayoutControls(Hwnd);
            return 0;
        }

        case WM_TIMER:
        {
            if (Ui.HandleTimer(WParam))
            {
                return 0;
            }

            break;
        }

        case WM_INPUT:
        {
            if (Ui.HandleRawInput(LParam))
            {
                return 0;
            }

            break;
        }

        case WM_CTLCOLORSTATIC:
        {
            LRESULT Result = 0;

            if (Ui.HandleControlColorStatic(WParam, LParam, Result))
            {
                return Result;
            }

            break;
        }

        case WM_CTLCOLOREDIT:
        {
            LRESULT Result = 0;

            if (Ui.HandleControlColorEdit(WParam, LParam, Result))
            {
                return Result;
            }

            break;
        }

        case WM_DRAWITEM:
        {
            if (Ui.HandleDrawItem(LParam))
            {
                return TRUE;
            }

            break;
        }

        case WM_COMMAND:
        {
            if (Ui.HandleCommand(WParam))
            {
                return 0;
            }

            break;
        }

        case WM_DESTROY:
        {
            PostQuitMessage(0);
            return 0;
        }

        default:
            return DefWindowProcW(Hwnd, Msg, WParam, LParam);
    }

    return DefWindowProcW(Hwnd, Msg, WParam, LParam);
}

int WINAPI wWinMain(
    HINSTANCE HInstance,
    [[maybe_unused]] HINSTANCE HPrevInstance,
    [[maybe_unused]] PWSTR PCmdLine,
    int NCmdShow)
{
    const wchar_t ClassName[] = L"HoldDownClickerWindowClass";

    if (!Ui.InitializeResources(HInstance))
    {
        MessageBoxW(nullptr, L"InitializeResources failed", L"Error", MB_OK);
        return 1;
    }

    HBRUSH WindowBackgroundBrush = CreateSolidBrush(RGB(30, 30, 30));

    WNDCLASSEXW WindowClassExW{};
    WindowClassExW.cbSize = sizeof(WNDCLASSEXW);
    WindowClassExW.lpfnWndProc = WindowProc;
    WindowClassExW.hInstance = HInstance;
    WindowClassExW.lpszClassName = ClassName;
    WindowClassExW.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    WindowClassExW.hbrBackground = WindowBackgroundBrush;
    WindowClassExW.hIcon = LoadIconW(HInstance, MAKEINTRESOURCEW(IDI_APP_ICON));
    WindowClassExW.hIconSm = reinterpret_cast<HICON>(
        LoadImageW(HInstance, MAKEINTRESOURCEW(IDI_APP_ICON), IMAGE_ICON, 16, 16, LR_DEFAULTCOLOR));

    if (!RegisterClassExW(&WindowClassExW))
    {
        Ui.DestroyResources();
        DeleteObject(WindowBackgroundBrush);

        MessageBoxW(nullptr, L"RegisterClassExW failed", L"Error", MB_OK);
        return 1;
    }

    DWORD WindowStyle =
        WS_OVERLAPPEDWINDOW &
        ~WS_MAXIMIZEBOX &
        ~WS_THICKFRAME;

    int WindowWidth = Ui.GetSize().Width;
    int WindowHeight = Ui.GetSize().Height;

    RECT WorkArea{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &WorkArea, 0);

    int WorkAreaWidth = WorkArea.right - WorkArea.left;
    int WorkAreaHeight = WorkArea.bottom - WorkArea.top;

    int WindowX = WorkArea.left + (WorkAreaWidth - WindowWidth) / 2;
    int WindowY = WorkArea.top + (WorkAreaHeight - WindowHeight) / 2;

    HWND Hwnd = CreateWindowExW(
        0,
        ClassName,
        L"HoldDownClicker",
        WindowStyle,
        WindowX,
        WindowY,
        WindowWidth,
        WindowHeight,
        nullptr,
        nullptr,
        HInstance,
        nullptr);

    if (!Hwnd)
    {
        Ui.DestroyResources();
        DeleteObject(WindowBackgroundBrush);

        MessageBoxW(nullptr, L"CreateWindowExW failed", L"Error", MB_OK);
        return 1;
    }

    ShowWindow(Hwnd, NCmdShow);
    UpdateWindow(Hwnd);

    MSG Message{};

    while (GetMessageW(&Message, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&Message);
        DispatchMessageW(&Message);
    }

    Ui.DestroyResources();
    DeleteObject(WindowBackgroundBrush);

    return static_cast<int>(Message.wParam);
}
