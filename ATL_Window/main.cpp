#include "MyMainWindow.h"

int WINAPI _tWinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE /*hPrevInstance*/,
    _In_ LPTSTR /*lpCmdLine*/,
    _In_ int nCmdShow)
{
    // Вместо _AtlWinModule.Init() инициализируем стандартные контролы Windows
    INITCOMMONCONTROLSEX icce;
    icce.dwSize = sizeof(icce);
    icce.dwICC = ICC_WIN95_CLASSES; // Загружает стандартные контролы (включая Edit и Button)
    InitCommonControlsEx(&icce);

    CMyMainWindow wnd;

    // Создаем окно
    if (!wnd.Create(NULL, ATL::CWindow::rcDefault, _T("ATL Window"),
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX /*| WS_MAXIMIZEBOX | WS_THICKFRAME*/))
    {
        return 0;
    }

    // Задаем точный размер клиентской области 400x300 и показываем
    wnd.ResizeClient(400, 200);
    wnd.CenterWindow();                // Центрируем окно на экране!
    wnd.ShowWindow(nCmdShow);
    wnd.UpdateWindow();

    // Цикл сообщений
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}