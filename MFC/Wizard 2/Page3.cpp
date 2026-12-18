/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"
#include "Wizard2.h"

#include "WizDlg.h"

#include "Page3.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPage3 dialog


CPage3::CPage3(CWnd* pParent /*=NULL*/)
    : CSftTabsPage(CPage3::IDD, pParent)
{
    //{{AFX_DATA_INIT(CPage3)
        // NOTE: the ClassWizard will add member initialization here
    //}}AFX_DATA_INIT
}


void CPage3::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsPage::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CPage3)
        // NOTE: the ClassWizard will add DDX and DDV calls here
    //}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPage3, CSftTabsPage)
    //{{AFX_MSG_MAP(CPage3)
    ON_BN_CLICKED(IDC_PAGE3_ACTION, OnPage3Action)
    ON_WM_SHOWWINDOW()
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPage3 message handlers

void CPage3::OnPage3Action()
{
    AfxMessageBox(_T("You have clicked the \"Some Action\" button"));
}

BOOL CPage3::OnInitDialog()
{
    SftDarkMode_ApplyToDialog(m_hWnd);
    CSftTabsPage::OnInitDialog();

    return FALSE;
}

void CPage3::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CSftTabsPage::OnShowWindow(bShow, nStatus);

    // Get the main dialog
    CWizDlg* pWizDlg = GetMainDialog();

    // disable the "Next" button
    pWizDlg->m_NextButton.EnableWindow(FALSE);
    // enable the "Previous" button
    pWizDlg->m_PreviousButton.EnableWindow(TRUE);

    // enable the "Finish" button
    pWizDlg->m_OKButton.EnableWindow(TRUE);
}
