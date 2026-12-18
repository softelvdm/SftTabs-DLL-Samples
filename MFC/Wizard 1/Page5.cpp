/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"
#include "Wizard1.h"

#include "WizDlg.h"

#include "Page5.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPage5 dialog


CPage5::CPage5(CWnd* pParent /*=NULL*/)
    : CSftTabsPage(CPage5::IDD, pParent)
{
    //{{AFX_DATA_INIT(CPage5)
    //}}AFX_DATA_INIT

    // load our bitmap
    m_PictureBmp.LoadBitmap(IDB_PICTURE_WELCOME);

}

void CPage5::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsPage::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CPage5)
    DDX_Control(pDX, IDC_PAGE5_ICON, m_CtlIcon);
    DDX_Control(pDX, IDC_PAGE5_TITLE, m_CtlTitle1);
    DDX_Control(pDX, IDC_PAGE5_LEFT, m_CtlPicture);
    //}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CPage5, CSftTabsPage)
    //{{AFX_MSG_MAP(CPage5)
    ON_WM_SHOWWINDOW()
    ON_WM_PAINT()
    ON_WM_SIZE()
    ON_WM_CTLCOLOR()
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPage5 message handlers

BOOL CPage5::OnInitDialog()
{
    SftDarkMode_ApplyToDialog(m_hWnd);
    CSftTabsPage::OnInitDialog();

    // set title font
    m_CtlTitle1.SetFont(GetMainDialog()->GetMainTitleFont());

    return FALSE;
}

void CPage5::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CSftTabsPage::OnShowWindow(bShow, nStatus);

    // Get the main dialog
    CWizDlg* pWizDlg = GetMainDialog();

    // enable the "Next" button
    pWizDlg->m_NextButton.EnableWindow(TRUE);
    pWizDlg->m_NextButton.SetWindowText(bShow ? _T("Finish") : _T("&Next >"));
    // disable the "Back" button
    pWizDlg->m_BackButton.EnableWindow(TRUE);
}

void CPage5::OnPaint()
{
    CPaintDC dc(this); // device context for painting

    // Paint the current bitmap.  Use the statis frame and position the
    // bitmap inside.  Stretch it to fit.  We'll change the bitmap based on the
    // current tab
    // (you don't need to change this for use on a new page)
    CDC dc2;
    dc2.CreateCompatibleDC(NULL);
    CBitmap* pOldBitmap = dc2.SelectObject(&m_PictureBmp);

    CRect rect;
    m_CtlPicture.GetClientRect(&rect);
    m_CtlPicture.MapWindowPoints(this, &rect);

    BITMAP bm;
    GetObject(m_PictureBmp, sizeof(BITMAP), &bm);
    dc.StretchBlt(rect.left, rect.top, rect.Width(), rect.Height(), &dc2, 0, 0, bm.bmWidth, bm.bmHeight, SRCCOPY);

    dc2.SelectObject(pOldBitmap);
}

void CPage5::OnSize(UINT nType, int cx, int cy)
{
    CSftTabsPage::OnSize(nType, cx, cy);

    // Resize the frame control where we show the bitmap, so it's not clipped
    // (you only need to change the control ids for use on a new page)
    if (m_CtlPicture.m_hWnd) {
        CRect rect;
        m_CtlPicture.GetWindowRect(&rect);
        m_CtlPicture.MoveWindow(0, 0, rect.Width(), cy);
    }
    // Reposition the icon inside the frame so it has an equal top/right border
    // (you only need to change the control ids for use on a new page)
    if (m_CtlIcon.m_hWnd && m_CtlPicture.m_hWnd) {
        CRect rect;
        m_CtlIcon.GetClientRect(&rect);
        m_CtlIcon.MapWindowPoints(&m_CtlPicture, &rect);
        CRect rectPic;
        m_CtlPicture.GetClientRect(&rectPic);
        // translate # of pixels of top border into # of pixels as right border
        // (screens have different aspect ratios)
        CDC* pDC = GetDC();
        int topBorder = rect.top;
        int rightBorder = MulDiv(pDC->GetDeviceCaps(LOGPIXELSX), topBorder, pDC->GetDeviceCaps(LOGPIXELSY));
        m_CtlIcon.MoveWindow(rectPic.right-rightBorder-rect.Width(), rect.top, rect.Width(), rect.Height());
        ReleaseDC(pDC);
    }
}

HBRUSH CPage5::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    HBRUSH hbr;

    // The background for this page is the same as a "Window"
    // we have to override colors for buttons, static controls and the
    // dialog itself
    // (you don't need to change this for use on a new page)
    switch (nCtlColor) {
    case CTLCOLOR_BTN:
    case CTLCOLOR_STATIC:
    case CTLCOLOR_DLG:
        pDC->SetBkColor(GetSysColor(COLOR_WINDOW));
        hbr = GetMainDialog()->GetWindowBackground();
        break;
    default:
        hbr = CSftTabsPage::OnCtlColor(pDC, pWnd, nCtlColor);
    }
    return hbr;
}

