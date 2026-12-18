/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLogo

CLogo::CLogo()
{
    m_LogoBitmap.LoadBitmap(IDB_LOGO);
    m_LogoBitmapDark.LoadBitmap(IDB_LOGO_DARK);
}

CLogo::~CLogo()
{
}

BOOL CLogo::ActivatePage(CWnd* pParent, CSftTabs* pTabCtl)
{
    // This is called when the user switches to a page
    if (!m_hWnd) {
        // The window doesn't exist, create it now. Make sure it's NOT VISIBLE
        // You can modify this to create another type of window instead.
        // The exact syntax of the Create function used depends on the base
        // class used.
        if (!Create(NULL, NULL,
                WS_CHILD,
                CRect(0,0,0,0),          // location
                pParent,                 // Parent Window
                IDC_LOGO,                // control ID
                NULL))
                // make sure the above control ID does not collide with
                // IDs used by other pages or by the tab control itself
            return FALSE;
        // Additional initialization if desired
    } else {
        // The user switched back to this page
    }

    // This page is now active
    SftTabs_SetPageActive(m_hWnd, pTabCtl->m_hWnd, NULL);
    // Enable + show it, its size is 0,0,0,0, it will be resized by the tab control
    EnableWindow(TRUE);
    ShowWindow(SW_SHOW);

    return TRUE;
}

void CLogo::DeactivatePage(CWnd* pParent, CSftTabs* pTabCtl, BOOL fFinal)
{
    if (fFinal) {
        // You must destroy the window, the tabbed window (parent) is going away
        DestroyWindow();
    } else {
        // Hide the page. If you want, you could use DestroyWindow here too.
        // In that case you save resources and the window will be recreated
        // when the user switches back to this page
        ShowWindow(SW_HIDE);
        EnableWindow(FALSE);
    }
    // clear associated page in tab's control structure
    SftTabs_SetPageInactive(pTabCtl->m_hWnd);
}

BEGIN_MESSAGE_MAP(CLogo, CWnd)
    //{{AFX_MSG_MAP(CLogo)
    ON_WM_PAINT()
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CLogo message handlers

void CLogo::OnPaint()
{
    CPaintDC dc(this); // device context for painting

    CBitmap& bmp = SftDarkMode_IsActive() ? m_LogoBitmapDark : m_LogoBitmap;

    BITMAP bm;
    CRect ClRect;
    // get bitmap dimensions
    bmp.GetObject(sizeof(BITMAP), &bm);
    // Get window size
    GetClientRect(&ClRect);

    for (int y = 0 ; y < ClRect.bottom ; y += bm.bmHeight) {
        int x = 0;

        if ((y / bm.bmHeight) % 2 == 1)
            x = -bm.bmWidth/2;
        for ( ; x < ClRect.right ; x += bm.bmWidth) {
            CRect rect(x, y, x+bm.bmWidth, y+bm.bmHeight);
            SftTabs_PaintBitmap(dc.m_hDC, &rect, FALSE, (HBITMAP) bmp.m_hObject, SFTTABS_NOCOLOR);
        }
    }
}
