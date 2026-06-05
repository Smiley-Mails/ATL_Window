#include "MyMainWindow.h"
#include <tchar.h>

static int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE /*hPrevInstance*/, LPTSTR /*lpCmdLine*/, int nCmdShow)
{
    // Вместо _AtlWinModule.Init() инициализируем стандартные контролы Windows
    INITCOMMONCONTROLSEX icce;
    icce.dwSize = sizeof(icce);
    icce.dwICC = ICC_WIN95_CLASSES; // Загружает стандартные контролы (включая Edit и Button)
    InitCommonControlsEx(&icce);

    CMyMainWindow wnd;

    // Создаем окно
    if (!wnd.Create(NULL, ATL::CWindow::rcDefault, _T("ATL Window"),
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX))
    {
        return 0;
    }

    // Задаем точный размер клиентской области 400x300 и показываем
    wnd.ResizeClient(400, 300);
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