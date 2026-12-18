/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"
#include "dialog.h"
#include "subpg6.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSubPg6 dialog


CSubPg6::CSubPg6(CWnd* pParent /*=NULL*/)
    : CSftTabsPage(CSubPg6::IDD, pParent)
{
    //{{AFX_DATA_INIT(CSubPg6)
    m_Edit1 = "";
    //}}AFX_DATA_INIT
}

void CSubPg6::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsPage::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CSubPg6)
    DDX_Text(pDX, IDC_PAGE6_PAGE_EDIT1, m_Edit1);
    //}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CSubPg6, CSftTabsPage)
    //{{AFX_MSG_MAP(CSubPg6)
    ON_BN_CLICKED(IDC_PAGE6_PAGE_BUTTON1, OnButtonClick)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CSubPg6 message handlers

void CSubPg6::OnButtonClick()
{
    AfxMessageBox(_T("The test button has been clicked."), MB_OK);
}


BOOL CSubPg6::OnInitDialog()
{
    SftDarkMode_ApplyToDialog(m_hWnd);

    CString rString;

    // set edit control text
    m_pTabCtl->GetTabLabel(m_pTabCtl->GetCurrentTab(), rString);
    rString = "This page's tab label reads \"" + rString + "\"";
    m_Edit1 = rString;

    // call base class
    return CSftTabsPage::OnInitDialog();
}

BOOL CSubPg6::AllowDestroy()        // Allow window to be destroyed
{
    return TRUE;
}
