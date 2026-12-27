/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/
/* SftTabs/DLL 7.0 sample. Guide: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0.txt, API reference: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0-reference.txt - see AGENTS.md. */

#include "stdafx.h"
#include <afxpriv.h>        // WM_SIZEPARENT
#include "MainFrm.h"
#include "resource.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDocumentTabs tab control

BEGIN_MESSAGE_MAP(CDocumentTabs, CSftTabs)
    ON_MESSAGE(WM_SIZEPARENT, OnSizeParent)
END_MESSAGE_MAP()

// Sent by CFrameWnd::RecalcLayout. The tab control takes the height of its tabs from the top of the window.
LRESULT CDocumentTabs::OnSizeParent(WPARAM wParam, LPARAM lParam)
{
    AFX_SIZEPARENTPARAMS* lpLayout = (AFX_SIZEPARENTPARAMS*) lParam;
    SFTTABS_CONTROL Ctl;
    CRect rect(lpLayout->rect);

    if (GetCount() == 0)
        rect.bottom = rect.top;
    else {
        GetControlInfo(&Ctl);
        rect.bottom = rect.top + Ctl.naturalSize;
    }
    lpLayout->rect.top = rect.bottom;
    lpLayout->sizeTotal.cy += rect.Height();
    if (lpLayout->hDWP)
        AfxRepositionWindow(lpLayout, m_hWnd, &rect);
    return 0;
}

/////////////////////////////////////////////////////////////////////////////
// CMDIClient

BEGIN_MESSAGE_MAP(CMDIClient, CWnd)
    ON_WM_ERASEBKGND()
    ON_WM_SIZE()
    ON_WM_STYLECHANGING()
END_MESSAGE_MAP()

BOOL CMDIClient::OnEraseBkgnd(CDC* pDC)
{
    CRect rect;
    GetClientRect(&rect);
    pDC->FillSolidRect(&rect, SftDarkMode_IsActive() ? SFTDARKMODE_BG_COLOR : GetSysColor(COLOR_APPWORKSPACE));
    return TRUE;
}

// All child windows have the size of this window.
void CMDIClient::OnSize(UINT nType, int cx, int cy)
{
    for (CWnd* pChild = GetWindow(GW_CHILD); pChild; pChild = pChild->GetNextWindow())
        pChild->SetWindowPos(NULL, 0, 0, cx, cy, SWP_NOZORDER | SWP_NOACTIVATE);
}

// MFC adds a sunken edge when the child windows are not maximized.
void CMDIClient::OnStyleChanging(int nStyleType, LPSTYLESTRUCT lpStyleStruct)
{
    if (nStyleType == GWL_EXSTYLE)
        lpStyleStruct->styleNew &= ~WS_EX_CLIENTEDGE;
}

/////////////////////////////////////////////////////////////////////////////
// CMainFrame

IMPLEMENT_DYNCREATE(CMainFrame, CMDIFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CMDIFrameWnd)
    ON_WM_CREATE()
    ON_MESSAGE(WM_DPICHANGED, OnDpiChanged)
    ON_SFTTABSN_SWITCHED(IDC_TAB, OnTabSwitched)
    ON_SFTTABSN_LBUTTONDBLCLK(IDC_TAB, OnTabDoubleClick)
    ON_SFTTABSN_LBUTTONDOWN_IMAGE2(IDC_TAB, OnTabCloseButton)
    ON_SFTTABSN_LBUTTONDBLCLK_IMAGE2(IDC_TAB, OnTabCloseButton)
    ON_SFTTABSN_MBUTTONDOWN(IDC_TAB, OnTabMiddleButton)
    ON_SFTTABSN_DRAGDROP(IDC_TAB, OnTabDragDrop)
    ON_SFTTABSN_DPI_CHANGED(IDC_TAB, OnTabDpiChanged)
    ON_COMMAND_RANGE(ID_NEXTTAB, ID_PREVIOUSTAB, OnNextTab)
    ON_COMMAND(ID_SELECTTABS, OnSelectTabs)
    ON_COMMAND_RANGE(ID_MOVELEFT, ID_MOVERIGHT, OnMoveTab)
    ON_UPDATE_COMMAND_UI_RANGE(ID_NEXTTAB, ID_MOVERIGHT, OnUpdateTabCommand)
END_MESSAGE_MAP()

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
    if (!CMDIFrameWnd::PreCreateWindow(cs))
        return FALSE;
    cs.style &= ~FWS_PREFIXTITLE;       // the name of the document is at the end of the title
    return TRUE;
}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CMDIFrameWnd::OnCreate(lpCreateStruct) == -1)
        return -1;
    m_Client.SubclassWindow(m_hWndMDIClient);
    m_Client.ModifyStyleEx(WS_EX_CLIENTEDGE, 0, SWP_FRAMECHANGED);
    if (!m_Tab.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_CLIPSIBLINGS, CRect(0, 0, 0, 0), this, IDC_TAB))
        return -1;
    InitTabs();
    SetFonts();
    SftDarkMode_ApplyToWindow(m_hWnd);

    int dpi = m_Tab.GetDPI();
    SetWindowPos(NULL, 0, 0, MulDiv(760, dpi, 96), MulDiv(500, dpi, 96), SWP_NOMOVE | SWP_NOACTIVATE | SWP_NOZORDER);
    return 0;
}

LRESULT CMainFrame::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    LRESULT result;
    if (SftDarkMode_HandleWindowMessage(m_hWnd, message, wParam, lParam, &result))
        return result;
    if (SftDarkMode_HandleMenuMessage(m_hWnd, message, wParam, lParam, &result))
        return result;                  // the menu bar was drawn in dark mode
    return CMDIFrameWnd::WindowProc(message, wParam, lParam);
}

// Uses the size and position Windows suggests for the new monitor.
LRESULT CMainFrame::OnDpiChanged(WPARAM wParam, LPARAM lParam)
{
    CRect rect((LPCRECT) lParam);
    SetWindowPos(NULL, rect.left, rect.top, rect.Width(), rect.Height(), SWP_NOACTIVATE | SWP_NOZORDER);
    return 0;
}

/////////////////////////////////////////////////////////////////////////////
// Tab control

void CMainFrame::InitTabs()
{
    SFTTABS_CONTROL Ctl;

    m_Tab.SetVersion(SFTTABS_7_0);
    m_Tab.SetImageScaling(SFTTABS_IMAGESCALING_STRETCH);
    m_Tab.SetAccessibleName(_T("Documents"));
    m_Tab.SetTabMenu();
    m_Tab.GetControlInfo(&Ctl);
    Ctl.style = SFTTABSSTYLE_MODERN_I;
    Ctl.nRows = 1;
    Ctl.fClientArea = FALSE;            // the MDI child windows are the pages
    Ctl.fScrollable = TRUE;
    Ctl.fCondScrollButtons = TRUE;
    Ctl.buttonStyle = BMBUTTONSTYLE_THEME_SCROLL;
    Ctl.fAllowThemes = TRUE;
    Ctl.fNoTruncatePattern = TRUE;
    Ctl.fToolTips = TRUE;
    Ctl.fFlyby = TRUE;
    Ctl.fShowFocusRectangle = TRUE;
    Ctl.fReorder = TRUE;
    Ctl.nDarkMode = SFTTABS_DARKMODE_AUTO;
    Ctl.nHighContrastMode = SFTTABS_HIGHCONTRAST_AUTO;
    m_Tab.SetControlInfo(&Ctl);
}

// Creates the fonts for the DPI of the monitor that shows the window.
void CMainFrame::SetFonts()
{
    NONCLIENTMETRICS ncm = { sizeof(ncm) };
    CWindowDC dc(NULL);
    CFont oldTabFont, oldEditFont;      // deleted when no control uses them any more

    oldTabFont.Attach(m_TabFont.Detach());
    oldEditFont.Attach(m_EditFont.Detach());
    SystemParametersInfo(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0);
    ncm.lfMessageFont.lfHeight = MulDiv(ncm.lfMessageFont.lfHeight, m_Tab.GetDPI(), dc.GetDeviceCaps(LOGPIXELSY));
    m_TabFont.CreateFontIndirect(&ncm.lfMessageFont);
    m_EditFont.CreateFont(-MulDiv(11, m_Tab.GetDPI(), 72), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, 0, FIXED_PITCH | FF_MODERN, _T("Consolas"));
    m_Tab.SetFont(&m_TabFont);
    for (int i = 0; i < m_Tab.GetCount(); ++i)
        GetChild(i)->GetActiveView()->SetFont(&m_EditFont);
}

CMDIChildWnd* CMainFrame::GetChild(int index)
{
    SFTTABS_TAB Tab;
    if (index < 0 || !m_Tab.GetTabInfo(index, &Tab))
        return NULL;
    return (CMDIChildWnd*) Tab.userData;
}

int CMainFrame::FindTab(CMDIChildWnd* pChild)
{
    int index = m_Tab.GetCount() - 1;
    while (index >= 0 && GetChild(index) != pChild)
        --index;
    return index;
}

void CMainFrame::SelectTab(int index)
{
    m_Tab.SetCurrentTab(index);
}

void CMainFrame::SelectTab(CMDIChildWnd* pChild)
{
    int index = FindTab(pChild);

    if (index < 0) {
        SFTTABS_TAB Tab;
        index = m_Tab.AddTab(_T(""));
        m_Tab.GetTabInfo(index, &Tab);
        Tab.userData = (SFTTABS_DWORD_PTR) pChild;
        Tab.fHasCloseButton = TRUE;
        m_Tab.SetTabInfo(index, &Tab);
        UpdateTab(pChild);
        RecalcLayout();                 // the first tab makes room for the tab control
    }
    if (m_Tab.GetCurrentTab() != index)
        m_Tab.SetCurrentTab(index);
    m_Tab.SetAccessiblePage(pChild);    // screen readers go from the tab to its document
}

// The tab shows the name of the document, its tooltip the complete path. An asterisk marks a document with unsaved changes.
void CMainFrame::UpdateTab(CMDIChildWnd* pChild)
{
    int index = FindTab(pChild);
    CDocument* pDoc = pChild->GetActiveDocument();
    if (index < 0 || !pDoc)
        return;

    CString strLabel(pDoc->GetTitle());
    strLabel.Replace(_T("&"), _T("&&"));    // not an underlined letter
    m_Tab.SetTabLabel(index, (pDoc->IsModified() ? _T("*") : _T("")) + strLabel);
    m_Tab.SetToolTip(index, pDoc->GetPathName().IsEmpty() ? _T("This document was never saved") : pDoc->GetPathName());
}

void CMainFrame::RemoveTab(CMDIChildWnd* pChild)
{
    int index = FindTab(pChild);
    if (index < 0)
        return;
    m_Tab.DeleteTab(index);
    if (m_Tab.GetCount() == 0)
        RecalcLayout();
}

void CMainFrame::CloseTab(int index)
{
    CMDIChildWnd* pChild = GetChild(index);
    if (pChild)
        pChild->PostMessage(WM_CLOSE);  // asks the user to save the document
}

/////////////////////////////////////////////////////////////////////////////
// Tab control notifications

void CMainFrame::OnTabSwitched()
{
    CMDIChildWnd* pChild = GetChild(m_Tab.GetCurrentTab());
    BOOL fKeyboard = GetFocus() == &m_Tab && GetKeyState(VK_LBUTTON) >= 0;

    if (!pChild || pChild == MDIGetActive())
        return;
    MDIActivate(pChild);
    if (fKeyboard)
        m_Tab.SetFocus();               // the user can go on to the next tab with the arrow keys
}

void CMainFrame::OnTabDoubleClick()     // next to the last tab
{
    PostMessage(WM_COMMAND, ID_FILE_NEW);
}

void CMainFrame::OnTabCloseButton()
{
    CloseTab(m_Tab.GetNextTab());
    m_Tab.SendMessage(WM_CANCELMODE);   // the click doesn't switch to another tab
}

void CMainFrame::OnTabMiddleButton()
{
    CPoint pt;
    GetCursorPos(&pt);
    m_Tab.ScreenToClient(&pt);
    CloseTab(m_Tab.HitTest(pt.x, pt.y));
}

void CMainFrame::OnTabDragDrop()
{
    SFTTABS_DRAGINFO dragInfo;
    m_Tab.GetDragInfo(&dragInfo);
    if (dragInfo.targetAllowed)
        m_Tab.MoveTab(dragInfo.reorderTab, dragInfo.targetTab);
}

void CMainFrame::OnTabDpiChanged()
{
    SetFonts();
    RecalcLayout();
}

/////////////////////////////////////////////////////////////////////////////
// Commands

void CMainFrame::OnNextTab(UINT id)
{
    int count = m_Tab.GetCount();
    m_Tab.SetCurrentTab((m_Tab.GetCurrentTab() + (id == ID_NEXTTAB ? 1 : count - 1)) % count);
}

// From the text to the tabs and back
void CMainFrame::OnSelectTabs()
{
    if (GetFocus() == &m_Tab)
        MDIGetActive()->GetActiveView()->SetFocus();
    else
        m_Tab.SetFocus();
}

void CMainFrame::OnMoveTab(UINT id)
{
    int current = m_Tab.GetCurrentTab();
    m_Tab.MoveTab(current, id == ID_MOVELEFT ? current - 1 : current + 2);  // in front of another tab
}

void CMainFrame::OnUpdateTabCommand(CCmdUI* pCmdUI)
{
    int current = m_Tab.GetCurrentTab(), count = m_Tab.GetCount();
    switch (pCmdUI->m_nID) {
    case ID_NEXTTAB:
    case ID_PREVIOUSTAB:
        pCmdUI->Enable(count > 1);
        break;
    case ID_SELECTTABS:
        pCmdUI->Enable(count > 0);
        break;
    case ID_MOVELEFT:
        pCmdUI->Enable(current > 0);
        break;
    case ID_MOVERIGHT:
        pCmdUI->Enable(current < count - 1);
        break;
    }
}
