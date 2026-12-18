/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"

/////////////////////////////////////////////////////////////////////////////
// CAttrPage

IMPLEMENT_DYNCREATE(CAttrPage, CFormView)

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CAttrPage::CAttrPage()
    : CFormView(CAttrPage::IDD)
{
    //{{AFX_DATA_INIT(CAttrPage)
    m_BottomMargin = 0.0f;
    m_LeftMargin = 0.0f;
    m_RightMargin = 0.0f;
    m_TopMargin = 0.0f;
    //}}AFX_DATA_INIT
}

CAttrPage::~CAttrPage()
{
}

LRESULT CAttrPage::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    LRESULT dmResult;
    if (SftDarkMode_HandleWindowMessage(m_hWnd, message, wParam, lParam, &dmResult))
        return dmResult;
    return CFormView::WindowProc(message, wParam, lParam);
}

BOOL CAttrPage::ActivatePage(CWnd* pParent, CSftTabs* pTabCtl)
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
                IDC_ATTR,                // control ID
                &m_SavedContext))
                // make sure the above control ID does not collide with
                // IDs used by other pages or by the tab control itself
            return FALSE;
        // Additional initialization if desired
        // Because the document already exists, we need to explicitly call
        // OnInitialUpdate();
        OnInitialUpdate();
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

void CAttrPage::DeactivatePage(CWnd* pParent, CSftTabs* pTabCtl, BOOL fFinal)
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

void CAttrPage::DoDataExchange(CDataExchange* pDX)
{
    CFormView::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CAttrPage)
    DDX_Control(pDX, IDC_FONTNAME, m_CtlFontName);
    DDX_Control(pDX, IDC_FONTBUTTON, m_CtlFontButton);
    DDX_Text(pDX, IDC_BOTTOMMARGIN, m_BottomMargin);
    DDV_MinMaxFloat(pDX, m_BottomMargin, 0.f, 2.f);
    DDX_Text(pDX, IDC_LEFTMARGIN, m_LeftMargin);
    DDV_MinMaxFloat(pDX, m_LeftMargin, 0.f, 2.f);
    DDX_Text(pDX, IDC_RIGHTMARGIN, m_RightMargin);
    DDV_MinMaxFloat(pDX, m_RightMargin, 0.f, 2.f);
    DDX_Text(pDX, IDC_TOPMARGIN, m_TopMargin);
    DDV_MinMaxFloat(pDX, m_TopMargin, 0.f, 2.f);
    //}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CAttrPage, CFormView)
    //{{AFX_MSG_MAP(CAttrPage)
    ON_BN_CLICKED(IDC_FONTBUTTON, OnFontButtonClicked)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAttrPage diagnostics

#ifdef _DEBUG
void CAttrPage::AssertValid() const
{
    CFormView::AssertValid();
}

void CAttrPage::Dump(CDumpContext& dc) const
{
    CFormView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CAttrPage message handlers

BOOL CAttrPage::AllowSwitch()
{
    if (!UpdateData(TRUE))
        return FALSE;

    CSampleDoc* pDoc = GetDocument();
    pDoc->m_bottomMargin = m_BottomMargin;
    pDoc->m_leftMargin = m_LeftMargin;
    pDoc->m_rightMargin = m_RightMargin;
    pDoc->m_topMargin = m_TopMargin;
    return TRUE;
}

void CAttrPage::OnInitialUpdate()
{
    SftDarkMode_ApplyToDialog(m_hWnd);

    CSampleDoc* pDoc = GetDocument();

    m_BottomMargin = pDoc->m_bottomMargin;
    m_LeftMargin = pDoc->m_leftMargin;
    m_RightMargin = pDoc->m_rightMargin;
    m_TopMargin = pDoc->m_topMargin;

    CFormView::OnInitialUpdate();

    LOGFONT lf;
    pDoc->m_Font.GetObject(sizeof(LOGFONT), &lf);
    SetFontInfo(m_CtlFontName, lf);
}

void CAttrPage::SetFontInfo(CWnd& wnd, LOGFONT& lf)
{
    CString str, style;
    int height;
    HDC hDC = ::GetDC(NULL);

    // calc point size
    height = MulDiv(abs(lf.lfHeight), 72, ::GetDeviceCaps(hDC, LOGPIXELSY));
    style = _T(", normal");
    if (lf.lfWeight > FW_NORMAL)
        style = _T(", bold");
    if (lf.lfItalic)
        style = style + _T(", italic");

    str.Format(_T("%s, %dpt%s"), lf.lfFaceName, height, style);
    wnd.SetWindowText(str);

    ::ReleaseDC(NULL, hDC);
}


void CAttrPage::OnFontButtonClicked()
{
    CSampleDoc* pDoc = GetDocument();

    LOGFONT lf;
    pDoc->m_Font.GetObject(sizeof(LOGFONT), &lf);
    CFontDialog dlg(&lf, CF_SCREENFONTS | CF_LIMITSIZE, NULL, NULL);
    dlg.m_cf.nSizeMin = 4;
    dlg.m_cf.nSizeMax = 36;

    if (IDOK == dlg.DoModal()) {
        pDoc->m_Font.DeleteObject();
        pDoc->m_Font.CreateFontIndirect(&lf);
        SetFontInfo(m_CtlFontName, lf);
        pDoc->SetModifiedFlag();
    }
}
