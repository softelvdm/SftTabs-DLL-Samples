/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"
#include "Wizard2.h"

#include "WizDlg.h"

#include "Page2.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPage2 dialog


CPage2::CPage2(CWnd* pParent /*=NULL*/)
    : CSftTabsPage(CPage2::IDD, pParent)
{
    //{{AFX_DATA_INIT(CPage2)
    m_Check = FALSE;
    //}}AFX_DATA_INIT
}


void CPage2::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsPage::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CPage2)
    DDX_Check(pDX, IDC_PAGE2_CHECK, m_Check);
    //}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPage2, CSftTabsPage)
    //{{AFX_MSG_MAP(CPage2)
    ON_WM_SHOWWINDOW()
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPage2 message handlers

BOOL CPage2::OnInitDialog()
{
    // unitialize check box to be off
    m_Check = FALSE;

    SftDarkMode_ApplyToDialog(m_hWnd);
    CSftTabsPage::OnInitDialog();

    return FALSE;
}

void CPage2::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CSftTabsPage::OnShowWindow(bShow, nStatus);

    // Get the main dialog
    CWizDlg* pWizDlg = GetMainDialog();

    // enable the "Next" button
    pWizDlg->m_NextButton.EnableWindow(TRUE);
    // enable the "Previous" button
    pWizDlg->m_PreviousButton.EnableWindow(TRUE);
}

BOOL CPage2::AllowSwitch()
{
    // Determine if we're going back (using previous button)
    // Get the main dialog
    CWizDlg* pWizDlg = GetMainDialog();
    if (pWizDlg->m_Tab.GetNextTab() < pWizDlg->m_Tab.GetCurrentTab())
        return TRUE;

    if (!UpdateData())
        return FALSE;

    if (m_Check == FALSE) {
        AfxMessageBox(_T("Before you can continue, please select the checkbox shown."));
        return FALSE;
    }
    return TRUE;
}

