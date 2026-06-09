#include "MyMainWindow.h"

using namespace ATL;
using namespace WTL;

LRESULT CMyMainWindow::OnCreate(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
    HINSTANCE hInstance = ModuleHelper::GetModuleInstance();
    HICON hIcon = ::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICON1));

    if (hIcon)
    {
        SetIcon(hIcon, TRUE);
        SetIcon(hIcon, FALSE);
    }

    RECT rcEdit = { 10, 10, 390, 34 };
    DWORD dwEditStyle = WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL;

    m_wndEdit.Create(_T("EDIT"), m_hWnd, rcEdit, NULL, dwEditStyle, 0, IDC_MAIN_EDIT);

    if (!m_wndEdit.IsWindow())
    {
        MessageBox(_T("Не удалось создать Edit Control"), _T("Ошибка"), MB_ICONERROR);
        return -1;
    }

    m_wndEdit.SetWindowText(_T("Введите текст здесь..."));

    DWORD dwBtnStyle = WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON;
    int btnY = 160;
    int btnW = 120;
    int btnH = 30;

    RECT rcBtn1 = { 10, btnY, 10 + btnW, btnY + btnH };
    m_wndBtn1.Create(_T("BUTTON"), m_hWnd, rcBtn1, _T("Кнопка 1"), dwBtnStyle, 0, IDC_BUTTON_1);

    RECT rcBtn2 = { 140, btnY, 140 + btnW, btnY + btnH };
    m_wndBtn2.Create(_T("BUTTON"), m_hWnd, rcBtn2, _T("Кнопка 2"), dwBtnStyle, 0, IDC_BUTTON_2);

    RECT rcBtn3 = { 270, btnY, 270 + btnW, btnY + btnH };
    m_wndBtn3.Create(_T("BUTTON"), m_hWnd, rcBtn3, _T("Кнопка 3"), dwBtnStyle, 0, IDC_BUTTON_3);

    m_font.CreatePointFont(100, _T("Segoe UI"));
    HFONT hFont = m_font.m_hFont;

    m_wndEdit.SendMessage(WM_SETFONT, (WPARAM)hFont, TRUE);
    m_wndBtn1.SendMessage(WM_SETFONT, (WPARAM)hFont, TRUE);
    m_wndBtn2.SendMessage(WM_SETFONT, (WPARAM)hFont, TRUE);
    m_wndBtn3.SendMessage(WM_SETFONT, (WPARAM)hFont, TRUE);

    return 0;
}

LRESULT CMyMainWindow::OnButtonClick1(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
    MessageBox(_T("Нажата Кнопка 1"), _T("Событие"), MB_OK | MB_ICONINFORMATION);
    return 0;
}

LRESULT CMyMainWindow::OnButtonClick2(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
    m_wndEdit.SetWindowText(_T(""));
    return 0;
}

LRESULT CMyMainWindow::OnButtonClick3(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
    CString strText;
    m_wndEdit.GetWindowText(strText);
    MessageBox(strText, _T("Текст из поля ввода"), MB_OK);
    return 0;
}

LRESULT CMyMainWindow::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
    PostQuitMessage(0);
    return 0;
}