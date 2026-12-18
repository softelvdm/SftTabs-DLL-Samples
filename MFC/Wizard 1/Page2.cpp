/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"
#include "Wizard1.h"

#include "WizDlg.h"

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
    //}}AFX_DATA_INIT
}


void CPage2::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsPage::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CPage2)
    DDX_Control(pDX, IDC_PAGE2_HEADER_TITLE_TEXT, m_CtlTitle1);
    DDX_Control(pDX, IDC_PAGE2_SEPARATOR, m_CtlSeparator);
    DDX_Control(pDX, IDC_PAGE2_ICON, m_CtlIcon);
    //}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPage2, CSftTabsPage)
    //{{AFX_MSG_MAP(CPage2)
    ON_WM_SHOWWINDOW()
    ON_WM_CTLCOLOR()
    ON_WM_SIZE()
    ON_WM_PAINT()
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPage2 message handlers

BOOL CPage2::OnInitDialog()
{
    SftDarkMode_ApplyToDialog(m_hWnd);
    CSftTabsPage::OnInitDialog();

    // set title font
    m_CtlTitle1.SetFont(GetMainDialog()->GetInteriorTitleFont());

    return FALSE;
}

void CPage2::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CSftTabsPage::OnShowWindow(bShow, nStatus);

    // Get the main dialog
    CWizDlg* pWizDlg = GetMainDialog();

    // enable the "Next" button
    pWizDlg->m_NextButton.EnableWindow(TRUE);
    // enable the "Back" button
    pWizDlg->m_BackButton.EnableWindow(TRUE);
}

BOOL CPage2::AllowSwitch()
{
    // Determine if we're going back (using Back button)
    // Get the main dialog
    CWizDlg* pWizDlg = GetMainDialog();
    if (pWizDlg->m_Tab.GetNextTab() < pWizDlg->m_Tab.GetCurrentTab())
        return TRUE;

    if (!UpdateData())
        return FALSE;

    return TRUE;
}

void CPage2::OnSize(UINT nType, int cx, int cy)
{
    CSftTabsPage::OnSize(nType, cx, cy);

    // reposition items normally found on an interior page
    // (you don't need to change this for use on a new page)

    // position the separator
    if (m_CtlSeparator.m_hWnd) {
        CRect rect;
        m_CtlSeparator.GetClientRect(&rect);
        m_CtlSeparator.MapWindowPoints(this, &rect);
        m_CtlSeparator.MoveWindow(rect.left, rect.top, cx, max(rect.Height(),2));
    }
    // Reposition the icon inside the frame so it has an equal top/right border
    // (you only need to change the control ids for use on a new page)
    if (m_CtlIcon.m_hWnd && m_CtlSeparator.m_hWnd) {
        CRect rect;
        m_CtlIcon.GetClientRect(&rect);
        m_CtlIcon.MapWindowPoints(this, &rect);
        CRect rectSep;
        m_CtlSeparator.GetClientRect(&rectSep);
        m_CtlSeparator.MapWindowPoints(this, &rectSep);
        // translate # of pixels of top border into # of pixels as right border
        // (screens have different aspect ratios)
        CDC* pDC = GetDC();
        int topBorder = max(0, (rectSep.bottom - rect.Height())/2);
        int rightBorder = MulDiv(pDC->GetDeviceCaps(LOGPIXELSX), topBorder, pDC->GetDeviceCaps(LOGPIXELSY));
        m_CtlIcon.MoveWindow(cx-rightBorder-rect.Width(), topBorder, rect.Width(), rect.Height());
        ReleaseDC(pDC);
    }
}

void CPage2::OnPaint()
{
    // draw the header area (Window color)
    // (you don't need to change this for use on a new page)

    CPaintDC dc(this); // device context for painting

    CRect rectSep;
    m_CtlSeparator.GetClientRect(&rectSep);
    m_CtlSeparator.MapWindowPoints(this, &rectSep);

    CRect rect(0, 0, rectSep.right, rectSep.top);

    ::FillRect(dc, &rect, GetMainDialog()->GetWindowBackground());
}

HBRUSH CPage2::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    HBRUSH hbr;
    UINT id = pWnd->GetDlgCtrlID();

    // make sure titles use Window color
    // (you only need to change the control ids for use on a new page)

    if (id == IDC_PAGE2_HEADER_TITLE_TEXT || id == IDC_PAGE2_HEADER_SUBTITLE_TEXT) {
        pDC->SetBkColor(GetSysColor(COLOR_WINDOW));
        hbr = GetMainDialog()->GetWindowBackground();
    } else
        hbr = CSftTabsPage::OnCtlColor(pDC, pWnd, nCtlColor);
    return hbr;
}

