#pragma once

#define _ATL_NO_AUTOMATIC_NAMESPACE
#include <atlbase.h>
#include <atlwin.h>
#include <atlstr.h>
#include <atlapp.h>
#include <atlgdi.h>
#include "resource.h"

// Идентификаторы контролов
#define IDC_MAIN_EDIT   101
#define IDC_BUTTON_1    102
#define IDC_BUTTON_2    103
#define IDC_BUTTON_3    104

class CMyMainWindow : public ATL::CWindowImpl<CMyMainWindow>
{
protected:
    ATL::CWindow m_wndEdit;
    ATL::CWindow m_wndBtn1;
    ATL::CWindow m_wndBtn2;
    ATL::CWindow m_wndBtn3;
    WTL::CFont   m_font;

public:
    DECLARE_WND_CLASS(_T("ATL_Main_Window_Class"))

    // Карта сообщений макросами разворачивается в функцию внутри класса,
    // поэтому она всегда остается в заголовочном файле.
    BEGIN_MSG_MAP(CMyMainWindow)
        MESSAGE_HANDLER(WM_CREATE, OnCreate)
        MESSAGE_HANDLER(WM_DESTROY, OnDestroy)

        COMMAND_HANDLER(IDC_BUTTON_1, BN_CLICKED, OnButtonClick1)
        COMMAND_HANDLER(IDC_BUTTON_2, BN_CLICKED, OnButtonClick2)
        COMMAND_HANDLER(IDC_BUTTON_3, BN_CLICKED, OnButtonClick3)
    END_MSG_MAP()

    // Только объявляем методы (прототипы)
    LRESULT OnCreate(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
    LRESULT OnDestroy(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);

    LRESULT OnButtonClick1(WORD wNotifyCode, WORD wID, HWND hWndCtl, BOOL& bHandled);
    LRESULT OnButtonClick2(WORD wNotifyCode, WORD wID, HWND hWndCtl, BOOL& bHandled);
    LRESULT OnButtonClick3(WORD wNotifyCode, WORD wID, HWND hWndCtl, BOOL& bHandled);
};