/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"
#include "dialog.h"
#include "page2.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPage2 dialog


void CALLBACK Page2_DrawBackground(HDC hDC, HWND hwndDlg, HWND hwndTab, SFTTABS_DWORD_PTR UserData)
{
    CPage2* pThis = (CPage2*)UserData;
    HBITMAP hbm = SftDarkMode_IsActive() ? (HBITMAP)pThis->m_BackgroundBitmapDark.m_hObject : (HBITMAP)pThis->m_BackgroundBitmap.m_hObject;
    RECT rect;
    GetClientRect(hwndDlg, &rect);
    SftTabs_PaintTiledBitmap(hDC, hbm, 0, 0, &rect);
}

CPage2::CPage2(CWnd* pParent /*=NULL*/)
    : CSftTabsPage(CPage2::IDD, pParent)
{
    //{{AFX_DATA_INIT(CPage2)
    m_Check1 = FALSE;
    //}}AFX_DATA_INIT

    m_lpfnDrawBackground = Page2_DrawBackground;
    m_flagDrawBackground = SFTTABS_DRAWBG_OVERRIDETHEME;
    m_UserDataBackground = (SFTTABS_DWORD_PTR)this;

    m_BackgroundBitmap.LoadBitmap(IDB_BACKGROUND_LIGHT);
    m_BackgroundBitmapDark.LoadBitmap(IDB_BACKGROUND_DARK);
}

void CPage2::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsPage::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CPage2)
    DDX_Check(pDX, IDC_P2_CHECK1, m_Check1);
    //}}AFX_DATA_MAP
}

BOOL CPage2::AllowSwitch()
{
    if (!UpdateData(TRUE) || m_Check1 == 0) {
        AfxMessageBox(_T("Please check the checkbox on the dialog to be able to switch to another tab."), MB_OK);

        return FALSE;
    }
    return TRUE;                        // Allow switching away from this page
}

BEGIN_MESSAGE_MAP(CPage2, CSftTabsPage)
    //{{AFX_MSG_MAP(CPage2)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPage2 message handlers

BOOL CPage2::OnInitDialog()
{
    SftDarkMode_ApplyToDialog(m_hWnd);
    return CSftTabsPage::OnInitDialog();
}
