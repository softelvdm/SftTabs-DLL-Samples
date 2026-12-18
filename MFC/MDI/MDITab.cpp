/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"
#include "MDI.h"
#include "MDITab.h"

#include <AFXPRIV.H> // for WM_SIZEPARENT

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMDITab

CMDITab::CMDITab()
{
}

CMDITab::~CMDITab()
{
}


BEGIN_MESSAGE_MAP(CMDITab, CSftTabs)
    //{{AFX_MSG_MAP(CMDITab)
        // NOTE - the ClassWizard will add and remove mapping macros here.
    //}}AFX_MSG_MAP
    ON_MESSAGE(WM_SIZEPARENT, OnSizeParent)
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CMDITab message handlers

LRESULT CMDITab::OnSizeParent(WPARAM, LPARAM lParam)
{
    if (IsWindowVisible()) {
        AFX_SIZEPARENTPARAMS* lpLayout = (AFX_SIZEPARENTPARAMS*)lParam;

        int width = lpLayout->rect.right - lpLayout->rect.left;

        // use the best height for the tab control
        SFTTABS_CONTROL CtlInfo;
        GetControlInfo(&CtlInfo);
        int tabHeight = CtlInfo.naturalSize;

        // Calculate the tab control size and save in lpLayout->sizeTotal
        lpLayout->sizeTotal.cx = width;
        lpLayout->sizeTotal.cy = tabHeight;

        // Calculate remaining client area and save in lpLayout->rect
        //lpLayout->rect.bottom -= tabHeight;
        lpLayout->rect.top += tabHeight;

        // Calculate tab control position and save in rect
        CRect rect(&lpLayout->rect);
        //rect.top = lpLayout->rect.bottom;
        rect.top = lpLayout->rect.top - tabHeight;
        rect.bottom = rect.top + tabHeight;

        if (lpLayout->hDWP != NULL)
            AfxRepositionWindow(lpLayout, m_hWnd, &rect);
    }
    return 0;
}

