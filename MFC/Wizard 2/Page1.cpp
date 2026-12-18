/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"
#include "Wizard2.h"

#include "WizDlg.h"

#include "Page1.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPage1 dialog


CPage1::CPage1(CWnd* pParent /*=NULL*/)
    : CSftTabsPage(CPage1::IDD, pParent)
{
    //{{AFX_DATA_INIT(CPage1)
    //}}AFX_DATA_INIT
}

void CPage1::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsPage::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CPage1)
    DDX_Control(pDX, IDC_PAGE1_CHECK, m_CheckBox);
    //}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CPage1, CSftTabsPage)
    //{{AFX_MSG_MAP(CPage1)
    ON_BN_CLICKED(IDC_PAGE1_CHECK, OnPage1Check)
    ON_WM_SHOWWINDOW()
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPage1 message handlers

BOOL CPage1::OnInitDialog()
{
    SftDarkMode_ApplyToDialog(m_hWnd);
    CSftTabsPage::OnInitDialog();

    // unitialize check box to be off
    m_CheckBox.SetCheck(0);

    return FALSE;
}

void CPage1::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CSftTabsPage::OnShowWindow(bShow, nStatus);

    // Get the main dialog
    CWizDlg* pWizDlg = GetMainDialog();

    // enable/disable the "Next" button
    pWizDlg->m_NextButton.EnableWindow(m_CheckBox.GetCheck());

    // disable the "Previous" button
    pWizDlg->m_PreviousButton.EnableWindow(FALSE);
}

void CPage1::OnPage1Check()
{
    // Get the main dialog
    CWizDlg* pWizDlg = GetMainDialog();

    // enable/disable the "Next" button
    pWizDlg->m_NextButton.EnableWindow(m_CheckBox.GetCheck());
}

