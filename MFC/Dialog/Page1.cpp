/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"
#include "dialog.h"
#include "page1.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPage1 dialog


CPage1::CPage1(CWnd* pParent /*=NULL*/)
    : CSftTabsPage(CPage1::IDD, pParent)
{
    //{{AFX_DATA_INIT(CPage1)
    m_Check1 = TRUE;
    m_Edit1 = "Click another tab";
    //}}AFX_DATA_INIT
}

void CPage1::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsPage::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CPage1)
    DDX_Check(pDX, IDC_P1_CHECK1, m_Check1);
    DDX_Text(pDX, IDC_P1_EDIT1, m_Edit1);
    //}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CPage1, CSftTabsPage)
    //{{AFX_MSG_MAP(CPage1)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPage1 message handlers

BOOL CPage1::OnInitDialog()
{
    SftDarkMode_ApplyToDialog(m_hWnd);
    return CSftTabsPage::OnInitDialog();
}
