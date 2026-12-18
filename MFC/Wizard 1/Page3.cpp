/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"
#include "Wizard1.h"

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
    DDX_Control(pDX, IDC_PAGE3_HEADER_TITLE_TEXT, m_CtlTitle1);
    //}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPage3, CSftTabsPage)
    //{{AFX_MSG_MAP(CPage3)
    ON_WM_SHOWWINDOW()
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPage3 message handlers

BOOL CPage3::OnInitDialog()
{
    SftDarkMode_ApplyToDialog(m_hWnd);
    CSftTabsPage::OnInitDialog();

    // set title font
    m_CtlTitle1.SetFont(GetMainDialog()->GetInteriorTitleFont());

    return FALSE;
}

void CPage3::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CSftTabsPage::OnShowWindow(bShow, nStatus);

    // Get the main dialog
    CWizDlg* pWizDlg = GetMainDialog();

    // enable the "Next" button
    pWizDlg->m_NextButton.EnableWindow(TRUE);
    // enable the "Back" button
    pWizDlg->m_BackButton.EnableWindow(TRUE);
}


