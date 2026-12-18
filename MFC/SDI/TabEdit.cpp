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
// CTabEdit

CTabEdit::CTabEdit()
{
}

CTabEdit::~CTabEdit()
{
}


BEGIN_MESSAGE_MAP(CTabEdit, COurEditView)
    //{{AFX_MSG_MAP(CTabEdit)
    ON_WM_CREATE()
    ON_COMMAND(ID_FILE_PRINT_PREVIEW, OnFilePrintPreview)
    ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
    ON_WM_SHOWWINDOW()
    ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, OnUpdateEditCopy)
    ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, OnUpdateEditCut)
    ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, OnUpdateEditPaste)
    ON_UPDATE_COMMAND_UI(ID_EDIT_UNDO, OnUpdateEditUndo)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTabEdit message handlers

BOOL CTabEdit::ActivatePage(CWnd* pParent, CSftTabs* pTabCtl)
{
    // This is called when the user switches to a page
    if (!m_hWnd) {
        // The window doesn't exist, create it now. Make sure it's NOT VISIBLE
        // You can modify this to create another type of window instead.
        // The exact syntax of the Create function used depends on the base
        // class used.
        if (!Create(NULL, NULL, ES_MULTILINE | ES_LEFT | ES_WANTRETURN |
                WS_TABSTOP|              // Tabstop style is important
                WS_HSCROLL | WS_VSCROLL,
                CRect(0,0,0,0),          // location
                pParent,                 // Parent Window
                IDC_EDIT,                // control ID
                &m_SavedContext))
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

    SftDarkMode_ApplyToControl(m_hWnd);

    // Make sure this view is made active
    GetParentFrame()->SetActiveView(this, TRUE);

    return TRUE;
}

void CTabEdit::DeactivatePage(CWnd* pParent, CSftTabs* pTabCtl, BOOL fFinal)
{
    if (fFinal) {
        // You must destroy the window, the tabbed window (parent) is going away
        if (m_hWnd)
            DestroyWindow();
        else
            PostNcDestroy();
        // Views delete themselves in their PostNcDestroy member function
        // But that means a view has to have been "Create"ed for that to work.
        // For that reason we call PostNcDestroy explicitly in the DeactivatePage
        // routine of this object. That way the view can be "delete"ed without
        // having been "Create"ed first.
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

int CTabEdit::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (COurEditView::OnCreate(lpCreateStruct) == -1)
        return -1;

#if defined(USING_RICHEDIT)
    // MFC adds WS_CLIPSIBLINGS to rich edit control.  Because the tab control
    // is a sibling of the edit control, this happens to clip the entire rich
    // edit control, so it is never updated.  We need to turn this off.
    DWORD style = GetStyle();
    style &= ~WS_CLIPSIBLINGS;
    ::SetWindowLong(m_hWnd, GWL_STYLE, style);
#endif

    SftDarkMode_ApplyToControl(m_hWnd);

    return 0;
}

LRESULT CTabEdit::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    if (message == WM_SETTINGCHANGE && lParam && (lstrcmpW((LPCWSTR)lParam, L"ImmersiveColorSet") == 0 || lstrcmpA((LPCSTR)lParam, "ImmersiveColorSet") == 0)) {
        SftDarkMode_ApplyToControl(m_hWnd);
        InvalidateRect(NULL, TRUE);
    }
    LRESULT dmResult;
    if (SftDarkMode_HandleWindowMessage(m_hWnd, message, wParam, lParam, &dmResult))
        return dmResult;
    return COurEditView::WindowProc(message, wParam, lParam);
}

void CTabEdit::OnFilePrint()
{
    COurEditView::OnFilePrint();
}

void CTabEdit::OnFilePrintPreview()
{
    COurEditView::OnFilePrintPreview();
}

BOOL CTabEdit::OnPreparePrinting(CPrintInfo* pInfo)
{
    return DoPreparePrinting(pInfo);
}

void CTabEdit::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
    SDIDoc* pDoc = GetDocument();

#if defined(USING_RICHEDIT)
    // Update printer
    OnPrinterChanged(*pDC);
    // Set the print margins, decrease by 1 inch all around
    SetMargins(CRect((int) (1440*pDoc->m_leftMargin), (int) (1440*pDoc->m_topMargin),
                    (int) (1440*pDoc->m_rightMargin), (int) (1440*pDoc->m_bottomMargin)));// in TWIPS
#else
    // Set the print margins
    int left = (int) -pDoc->m_leftMargin*pDC->GetDeviceCaps(LOGPIXELSX);
    int top = (int) -pDoc->m_topMargin*pDC->GetDeviceCaps(LOGPIXELSY);
    pInfo->m_rectDraw.InflateRect(left, top);
#endif

    COurEditView::OnPrint(pDC, pInfo);
}

BOOL CTabEdit::PreTranslateMessage(MSG* pMsg)
{
    // Edit controls "eat" all keystrokes and send them to the parent window
    // if they are not needed.  Unfortunately, this prevents SftTabs/DLL from
    // handling the keystrokes.

    // If ALT key is pressed, check if it could be for the tab control
    if (pMsg->message == WM_SYSKEYDOWN) {
        // check if the character is handled by the tab control
        HWND hwndTab;
        // retrieve the attached tab control
        if ((hwndTab = SftTabs_GetTabControlFromPage(m_hWnd)) != NULL) {
            // if there is one, check if the character is a mnemonic
            if (SftTabs_QueryChar(hwndTab, pMsg->wParam)) {
                // send the character to the tab control
                ::SendMessage(hwndTab, WM_CHAR, pMsg->wParam, pMsg->lParam);
                return TRUE;
            }
        }
    }
    return COurEditView::PreTranslateMessage(pMsg);
}

void CTabEdit::OnShowWindow(BOOL bShow, UINT nStatus)
{
    SetFont(&GetDocument()->m_Font, TRUE);

    COurEditView::OnShowWindow(bShow, nStatus);
}

void CTabEdit::OnUpdateEditCopy(CCmdUI* pCmdUI)
{
    // We only want to enable this command option if the edit control
    // has the input focus
    if (GetFocus() == this)
        COurEditView::OnUpdateNeedSel(pCmdUI);
    else
        pCmdUI->Enable(FALSE);
}

void CTabEdit::OnUpdateEditCut(CCmdUI* pCmdUI)
{
    // We only want to enable this command option if the edit control
    // has the input focus
    if (GetFocus() == this)
        COurEditView::OnUpdateNeedSel(pCmdUI);
    else
        pCmdUI->Enable(FALSE);
}

void CTabEdit::OnUpdateEditPaste(CCmdUI* pCmdUI)
{
    // We only want to enable this command option if the edit control
    // has the input focus
    if (GetFocus() == this)
        COurEditView::OnUpdateNeedClip(pCmdUI);
    else
        pCmdUI->Enable(FALSE);
}

void CTabEdit::OnUpdateEditUndo(CCmdUI* pCmdUI)
{
    // We only want to enable this command option if the edit control
    // has the input focus
    if (GetFocus() == this)
        COurEditView::OnUpdateEditUndo(pCmdUI);
    else
        pCmdUI->Enable(FALSE);
}

