/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"

IMPLEMENT_DYNCREATE(CChildFrame, CMDIChildWnd)

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CChildFrame

BEGIN_MESSAGE_MAP(CChildFrame, CMDIChildWnd)
    //{{AFX_MSG_MAP(CChildFrame)
    ON_WM_MDIACTIVATE()
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CChildFrame construction/destruction

CChildFrame::CChildFrame()
{
    // TODO: add member initialization code here

}

CChildFrame::~CChildFrame()
{
}

BOOL CChildFrame::PreCreateWindow(CREATESTRUCT& cs)
{
    // Extract class info
    WNDCLASS cls;

    // Allow MFC to register its frame class
    if( !CMDIChildWnd::PreCreateWindow(cs) )
        return FALSE;
    VERIFY(GetClassInfo(AfxGetInstanceHandle(), cs.lpszClass, &cls));
    // Turn CS_VREDRAW and CS_HREDRAW off to avoid flicker when resizing the window
    cls.style &= ~(CS_VREDRAW|CS_HREDRAW);
    // Use our own class name to register replacement class
    cs.lpszClass = cls.lpszClassName = _T("SoftelChildFrame");
    return AfxRegisterClass(&cls);
}

/////////////////////////////////////////////////////////////////////////////
// CChildFrame diagnostics

#ifdef _DEBUG
void CChildFrame::AssertValid() const
{
    CMDIChildWnd::AssertValid();
}

void CChildFrame::Dump(CDumpContext& dc) const
{
    CMDIChildWnd::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CChildFrame message handlers

/*virtual*/ BOOL CChildFrame::DestroyWindow()
{
    GetMDIFrame()->RemoveTab(this);

    return CMDIChildWnd::DestroyWindow();
}

void CChildFrame::OnMDIActivate(BOOL bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd)
{
    CMDIChildWnd::OnMDIActivate(bActivate, pActivateWnd, pDeactivateWnd);

    if (bActivate)
        GetMDIFrame()->AddTab(this);
}

