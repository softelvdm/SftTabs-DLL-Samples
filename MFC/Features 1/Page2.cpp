/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"
#include "Features1.h"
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
        // NOTE: the ClassWizard will add member initialization here
    //}}AFX_DATA_INIT
}


void CPage2::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsPage::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CPage2)
    DDX_Control(pDX, IDC_STATIC4, m_CtlText4);
    //}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPage2, CSftTabsPage)
    //{{AFX_MSG_MAP(CPage2)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CPage2::OnInitDialog()
{
    SftDarkMode_ApplyToDialog(m_hWnd);
    return CSftTabsPage::OnInitDialog();
}

/////////////////////////////////////////////////////////////////////////////
// CPage2 message handlers

