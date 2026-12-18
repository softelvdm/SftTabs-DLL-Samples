/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"
#include "dialog.h"
#include "page4.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPage4 dialog


CPage4::CPage4(CWnd* pParent /*=NULL*/)
    : CSftTabsPage(CPage4::IDD, pParent)
{
    //{{AFX_DATA_INIT(CPage4)
        // NOTE: the ClassWizard will add member initialization here
    //}}AFX_DATA_INIT
}

void CPage4::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsPage::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CPage4)
        // NOTE: the ClassWizard will add DDX and DDV calls here
    //}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CPage4, CSftTabsPage)
    //{{AFX_MSG_MAP(CPage4)
    ON_BN_CLICKED(IDC_P4_NEXT, OnNext)
    ON_BN_CLICKED(IDC_P4_OK, OnOK)
    ON_BN_CLICKED(IDC_P4_PREVIOUS, OnPrevious)
    ON_BN_CLICKED(IDC_P4_CANCEL, OnCancel)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPage4 message handlers

BOOL CPage4::OnInitDialog()
{
    SftDarkMode_ApplyToDialog(m_hWnd);
    return CSftTabsPage::OnInitDialog();
}

void CPage4::OnOK()
{
    // Send OK to parent
    GetParentDialog()->OnOK();
}

void CPage4::OnCancel()
{
    // Send Cancel to parent
    GetParentDialog()->OnCancel();
}

void CPage4::OnNext()
{
    int iTab = m_pTabCtl->GetCurrentTab();
    m_pTabCtl->SetCurrentTab(iTab+1);
}

void CPage4::OnPrevious()
{
    int iTab = m_pTabCtl->GetCurrentTab();
    m_pTabCtl->SetCurrentTab(iTab-1);
}
