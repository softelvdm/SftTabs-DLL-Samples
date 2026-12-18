/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPage3 dialog


CPage3::CPage3(CWnd* pParent /*=NULL*/)
    : CSftTabsPage(CPage3::IDD, pParent)
{
    //{{AFX_DATA_INIT(CPage3)
    //}}AFX_DATA_INIT
}

void CPage3::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsPage::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CPage3)
    //}}AFX_DATA_MAP
}


BOOL CPage3::AllowDestroy()
{
    return TRUE;                        // Allow window to be destroyed when switching
}

BEGIN_MESSAGE_MAP(CPage3, CSftTabsPage)
    //{{AFX_MSG_MAP(CPage3)
    ON_BN_CLICKED(IDC_SWITCHTAB, OnSwitchStyle)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPage3 message handlers

BOOL CPage3::OnInitDialog()
{
    SftDarkMode_ApplyToDialog(m_hWnd);
    return CSftTabsPage::OnInitDialog();
}

void CPage3::OnSwitchStyle()
{
    CMainDlg* pMain = GetMainDialog();

    // change the tab control style
    SFTTABS_CONTROL Ctl;
    pMain->m_Tab.GetControlInfo(&Ctl);
    if (Ctl.style == SFTTABSSTYLE_MODERN_I)
        Ctl.style = SFTTABSSTYLE_BUTTONS;
    else
        Ctl.style = SFTTABSSTYLE_MODERN_I;
    pMain->m_Tab.SetControlInfo(&Ctl);
}
