/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"

/////////////////////////////////////////////////////////////////////////////
// CStatsPage

IMPLEMENT_DYNCREATE(CStatsPage, CFormView)

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CStatsPage::CStatsPage()
    : CFormView(CStatsPage::IDD)
{
    //{{AFX_DATA_INIT(CStatsPage)
        // NOTE: the ClassWizard will add member initialization here
    //}}AFX_DATA_INIT
}

CStatsPage::~CStatsPage()
{
}

LRESULT CStatsPage::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    LRESULT dmResult;
    if (SftDarkMode_HandleWindowMessage(m_hWnd, message, wParam, lParam, &dmResult))
        return dmResult;
    return CFormView::WindowProc(message, wParam, lParam);
}

void CStatsPage::DoDataExchange(CDataExchange* pDX)
{
    CFormView::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CStatsPage)
    DDX_Control(pDX, IDC_STATS_WORDS, m_CtlWords);
    DDX_Control(pDX, IDC_STATS_LINES, m_CtlLines);
    //}}AFX_DATA_MAP
}

BOOL CStatsPage::ActivatePage(CWnd* pParent, CSftTabs* pTabCtl)
{
    // This is called when the user switches to a page
    if (!m_hWnd) {
        // The window doesn't exist, create it now. Make sure it's NOT VISIBLE
        // You can modify this to create another type of window instead.
        // The exact syntax of the Create function used depends on the base
        // class used.
        if (!Create(NULL, NULL,
                WS_TABSTOP |             // Tabstop style is important
                WS_CHILD,
                CRect(0,0,0,0),          // location
                pParent,                 // Parent Window
                IDC_STATS,               // control ID
                &m_SavedContext))
                // make sure the above control ID does not collide with
                // IDs used by other pages or by the tab control itself
            return FALSE;
        // Additional initialization if desired
        // Because the document already exists, we need to explicitly call
        // OnInitialUpdate();
        OnInitialUpdate();
        SftDarkMode_ApplyToDialog(m_hWnd);
    } else {
        // The user switched back to this page
    }

    // This page is now active
    SftTabs_SetPageActive(m_hWnd, pTabCtl->m_hWnd, NULL);
    // Enable + show it, its size is 0,0,0,0, it will be resized by the tab control
    EnableWindow(TRUE);
    ShowWindow(SW_SHOW);

    // Make sure this view is made active
    GetParentFrame()->SetActiveView(this, TRUE);

    return TRUE;
}

void CStatsPage::DeactivatePage(CWnd* pParent, CSftTabs* pTabCtl, BOOL fFinal)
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

void CStatsPage::OnSetFocus(CWnd* pOldWnd)
{
    CFormView::OnSetFocus(pOldWnd);

#if !defined(_WIN32)
    // 16-bit, Can't set the focus to this view.  This view has no
    // fields which can accept the input focus, so we'll set the focus to the
    // tab control
    HWND hwndTab = SftTabs_GetTabControlFromPage(m_hWnd);
    if (hwndTab) ::SetFocus(hwndTab);
#endif
}

/////////////////////////////////////////////////////////////////////////////
// CStatsPage diagnostics

#ifdef _DEBUG
void CStatsPage::AssertValid() const
{
    CFormView::AssertValid();
}

void CStatsPage::Dump(CDumpContext& dc) const
{
    CFormView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CStatsPage message handlers

BEGIN_MESSAGE_MAP(CStatsPage, CFormView)
    //{{AFX_MSG_MAP(CStatsPage)
    ON_WM_SHOWWINDOW()
    ON_WM_SETFOCUS()
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

void CStatsPage::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CFormView::OnShowWindow(bShow, nStatus);

    if (bShow) {
        // Everytime the formview is made visible, we update the data shown.
        // We could do this in OnInitialUpdate or OnUpdate, but doing it
        // here delays the actual "work" until the user makes the page
        // visible.

        // Get the edit control holding the text
        CSampleDoc* pDoc = GetDocument();
        COurEdit& editControl = pDoc->GetEditControl();

        CString str, strText;

        // # of lines
        int lines = editControl.GetLineCount();
        str.Format(_T("%d"), lines);
        m_CtlLines.SetWindowText(str);

        // count words
        int words = 0;
        for (int i = 0 ; i < lines ; i++) {
            int offs = editControl.LineIndex(i);
            int llen = editControl.LineLength(offs);
#if defined(USING_RICHEDIT)
            llen += 2;
#endif
            LPTSTR lpsz = strText.GetBufferSetLength(llen);
            editControl.GetLine(i, lpsz);
            strText.ReleaseBuffer();

            for (int c = 0, l = strText.GetLength() ; c < l ; ++c) {
                while (isspace(strText[c])) {
                    ++c;
                    if (c >= l)
                        break;
                }
                if (c < l) {
                    ++words;
                    while (!isspace(strText[c])) {
                        ++c;
                        if (c >= l)
                            break;
                    }
                }
            }
        }
        str.Format(_T("%d"), words);
        m_CtlWords.SetWindowText(str);
    }
}

