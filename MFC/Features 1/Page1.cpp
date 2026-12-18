/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"
#include "Features1.h"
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
    //}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CPage1, CSftTabsPage)
    //{{AFX_MSG_MAP(CPage1)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CPage1::OnInitDialog()
{
    SftDarkMode_ApplyToDialog(m_hWnd);
    return CSftTabsPage::OnInitDialog();
}

