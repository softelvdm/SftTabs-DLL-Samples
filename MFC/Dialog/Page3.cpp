/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"
#include "dialog.h"
#include "page3.h"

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
    m_Edit1 = "";
    //}}AFX_DATA_INIT
}

void CPage3::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsPage::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CPage3)
    DDX_Text(pDX, IDC_P3_EDIT1, m_Edit1);
    //}}AFX_DATA_MAP
}


BOOL CPage3::AllowDestroy()
{
    return TRUE;                        // Allow window to be destroyed when switching
}

BEGIN_MESSAGE_MAP(CPage3, CSftTabsPage)
    //{{AFX_MSG_MAP(CPage3)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPage3 message handlers

BOOL CPage3::OnInitDialog()
{
    SftDarkMode_ApplyToDialog(m_hWnd);
    m_Edit1 = "Type Here";

    return CSftTabsPage::OnInitDialog();
}
