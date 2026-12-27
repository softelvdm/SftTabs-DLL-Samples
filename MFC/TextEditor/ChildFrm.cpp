/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/
/* SftTabs/DLL 7.0 sample. Guide: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0.txt, API reference: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0-reference.txt - see AGENTS.md. */

#include "stdafx.h"
#include "MainFrm.h"
#include "ChildFrm.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CChildFrame

IMPLEMENT_DYNCREATE(CChildFrame, CMDIChildWnd)

BEGIN_MESSAGE_MAP(CChildFrame, CMDIChildWnd)
    ON_WM_MDIACTIVATE()
    ON_WM_DESTROY()
END_MESSAGE_MAP()

BOOL CChildFrame::PreCreateWindow(CREATESTRUCT& cs)
{
    if (!CMDIChildWnd::PreCreateWindow(cs))
        return FALSE;
    cs.style &= ~(WS_CAPTION | WS_THICKFRAME | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX);
    cs.dwExStyle &= ~WS_EX_CLIENTEDGE;
    return TRUE;
}

// The window text of an edit control is what the user types, so screen readers use the hidden label in front of it.
BOOL CChildFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
    return m_Label.Create(_T("Text"), WS_CHILD, CRect(0, 0, 0, 0), this) && CMDIChildWnd::OnCreateClient(lpcs, pContext);
}

void CChildFrame::ActivateFrame(int nCmdShow)
{
    CRect rect;
    GetParent()->GetClientRect(&rect);
    MoveWindow(&rect);
    CMDIChildWnd::ActivateFrame(nCmdShow);
}

// Called when the name of the document changes and when it is modified or saved
void CChildFrame::OnUpdateFrameTitle(BOOL bAddToTitle)
{
    CMDIChildWnd::OnUpdateFrameTitle(bAddToTitle);
    ((CMainFrame*) GetMDIFrame())->UpdateTab(this);
}

void CChildFrame::OnMDIActivate(BOOL bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd)
{
    CMDIChildWnd::OnMDIActivate(bActivate, pActivateWnd, pDeactivateWnd);
    if (bActivate)
        ((CMainFrame*) GetMDIFrame())->SelectTab(this);
}

void CChildFrame::OnDestroy()
{
    ((CMainFrame*) GetMDIFrame())->RemoveTab(this);
    CMDIChildWnd::OnDestroy();
}

LRESULT CChildFrame::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    LRESULT result;
    if (SftDarkMode_HandleWindowMessage(m_hWnd, message, wParam, lParam, &result))
        return result;                  // the colors of the edit control
    return CMDIChildWnd::WindowProc(message, wParam, lParam);
}
