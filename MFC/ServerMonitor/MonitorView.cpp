/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/
/* SftTabs/DLL 7.0 sample. Guide: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0.txt, API reference: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0-reference.txt - see AGENTS.md. */

#include "stdafx.h"
#include "resource.h"
#include "MonitorDoc.h"
#include "ServerPage.h"
#include "MonitorView.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMonitorView

IMPLEMENT_DYNCREATE(CMonitorView, CFormView)

BEGIN_MESSAGE_MAP(CMonitorView, CFormView)
    ON_SFTTABSN_SWITCHING(IDC_TAB, OnTabSwitching)
    ON_SFTTABSN_SWITCHED(IDC_TAB, OnTabSwitched)
    ON_SFTTABSN_DPI_CHANGED(IDC_TAB, OnTabDpiChanged)
    ON_COMMAND(ID_NEXTPROBLEM, OnNextProblem)
    ON_UPDATE_COMMAND_UI(ID_NEXTPROBLEM, OnUpdateNextProblem)
    ON_WM_TIMER()
    ON_WM_SIZE()
    ON_WM_DESTROY()
END_MESSAGE_MAP()

CMonitorView::CMonitorView() : CFormView(CMonitorView::IDD)
{
    memset(m_pPages, 0, sizeof(m_pPages));
}

BOOL CMonitorView::PreCreateWindow(CREATESTRUCT& cs)
{
    cs.style &= ~WS_BORDER;
    return CFormView::PreCreateWindow(cs);
}

void CMonitorView::DoDataExchange(CDataExchange* pDX)
{
    CFormView::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_TAB, m_Tab);
}

void CMonitorView::OnInitialUpdate()
{
    CFormView::OnInitialUpdate();
    SetScrollSizes(MM_TEXT, CSize(0, 0));   // the tab control has the size of the window
    InitTabs();
    SftDarkMode_ApplyToDialog(m_hWnd);
    Layout();
    InitializeTabControl(this, 0, &m_Tab);  // shows the first tab and its page
    SetTimer(1, 1000, NULL);
}

LRESULT CMonitorView::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    LRESULT result;
    if (SftTabs_HandleWindowMessage(m_hWnd, message, wParam, lParam, &result))
        return result;
    if (SftDarkMode_HandleWindowMessage(m_hWnd, message, wParam, lParam, &result))
        return result;
    return CFormView::WindowProc(message, wParam, lParam);
}

void CMonitorView::OnDestroy()
{
    TerminateTabControl(this, &m_Tab);  // destroys the windows of the pages
    SftTabs_UnregisterWindow(m_hWnd);
    for (CServerPage* pPage : m_pPages)
        delete pPage;
    CFormView::OnDestroy();
}

/////////////////////////////////////////////////////////////////////////////
// Tab control

void CMonitorView::InitTabs()
{
    SFTTABS_CONTROL Ctl;
    SFTTABS_DRAWPROCPARM DrawProc = { DrawTabProc, (SFTTABS_DWORD_PTR) this };

    m_Tab.SetVersion(SFTTABS_7_0);
    m_Tab.SetAccessibleName(_T("Servers"));
    for (int i = 0; i < SERVERS; ++i) {
        m_pPages[i] = new CServerPage(GetDocument()->m_servers[i]);
        m_Tab.SetTabWindowPage(m_Tab.AddTab(GetDocument()->m_servers[i].lpszName), m_pPages[i]);
        ShowStatus(i);
    }
    m_Tab.GetControlInfo(&Ctl);
    Ctl.style = SFTTABSSTYLE_MODERN_I_LEFT;
    Ctl.nRows = 1;
    Ctl.fClientArea = TRUE;
    Ctl.fDialog = TRUE;
    Ctl.fAllowThemes = TRUE;
    Ctl.fUseExactRegion = TRUE;
    Ctl.fFlyby = TRUE;
    Ctl.fShowFocusRectangle = TRUE;
    Ctl.fScrollable = TRUE;
    Ctl.fCondScrollButtons = TRUE;      // when the window is too small for all tabs
    Ctl.buttonStyle = BMBUTTONSTYLE_THEME_SCROLL;
    Ctl.fNoTruncatePattern = TRUE;
    Ctl.nDarkMode = SFTTABS_DARKMODE_AUTO;
    Ctl.nHighContrastMode = SFTTABS_HIGHCONTRAST_AUTO;
    m_Tab.SetControlInfo(&Ctl);
    m_Tab.SetDrawTabCallback(&DrawProc);
    SetFonts();
}

void CMonitorView::SetFonts()
{
    NONCLIENTMETRICS ncm = { sizeof(ncm) };
    CFont font;
    CWindowDC dc(NULL);

    SystemParametersInfo(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0);
    ncm.lfMessageFont.lfHeight = MulDiv(ncm.lfMessageFont.lfHeight, m_Tab.GetDPI(), dc.GetDeviceCaps(LOGPIXELSY));
    font.CreateFontIndirect(&ncm.lfMessageFont);
    m_Tab.SetFont(&font);
    m_Font.DeleteObject();
    m_Font.Attach(font.Detach());
    for (CServerPage* pPage : m_pPages)
        pPage->SetFonts();
}

// The drawing callback below doesn't show the text of a tab, but screen readers read it.
void CMonitorView::ShowStatus(int index)
{
    const SERVER& server = GetDocument()->m_servers[index];
    m_statuses[index] = server.GetStatus();
    m_Tab.SetTabLabel(index, CString(server.lpszName) + _T(", ") + server.GetStatusText());
}

void CALLBACK CMonitorView::DrawTabProc(HWND hwnd, int iTab, SFTTABS_DWORD_PTR UserData, LPSFTTABS_DRAWINFO lpInfo)
{
    CMonitorView* pView = (CMonitorView*) UserData;

    if (lpInfo->style == SFTTABS_DI_CALC)
        SetRect(&lpInfo->DrawRect, 0, 0, MulDiv(150, lpInfo->dpi, 96), MulDiv(36, lpInfo->dpi, 96));
    else if (lpInfo->style == SFTTABS_DI_PAINT)
        pView->DrawTab(*CDC::FromHandle(lpInfo->hDC), pView->GetDocument()->m_servers[lpInfo->iRealTab], lpInfo);
}

// Draws a symbol for the status, the name of the server, its load and a bar with the load.
void CMonitorView::DrawTab(CDC& dc, const SERVER& server, LPSFTTABS_DRAWINFO lpInfo)
{
    CRect rect(lpInfo->DrawRect);
    int unit = MulDiv(4, lpInfo->dpi, 96), saved = dc.SaveDC(), load = server.GetValue(MEASURE_LOAD);
    BOOL fHighContrast = SftTabs_IsHighContrastActive(m_Tab.m_hWnd), fDark = SftTabs_IsDarkModeActive(m_Tab.m_hWnd);
    STATUS status = server.GetStatus();
    COLORREF color = fHighContrast ? lpInfo->colorFg : GetStatusColor(status, fDark);
    CString strLoad(_T("-"));

    if (load >= 0)
        strLoad.Format(_T("%d %%"), load);
    dc.SelectObject(CFont::FromHandle(lpInfo->hFont));
    dc.SetBkMode(TRANSPARENT);
    dc.SetTextColor(lpInfo->colorFg);
    CRect textRect(rect.left + unit * 6, rect.top, rect.right - unit, rect.bottom - unit * 3);
    dc.DrawText(server.lpszName, &textRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    dc.DrawText(strLoad, &textRect, DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    {
        Gdiplus::Graphics graphics(dc);
        Gdiplus::SolidBrush brush(Gdiplus::Color(GetRValue(color), GetGValue(color), GetBValue(color)));
        Gdiplus::Pen pen(&brush, unit * 0.6f);
        float size = unit * 2.5f, x = (float) rect.left + unit, y = (textRect.top + textRect.bottom - size) / 2;
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        if (status == STATUS_OK)
            graphics.FillEllipse(&brush, x, y, size, size);
        else if (status == STATUS_HIGH) {
            Gdiplus::PointF points[] = { { x + size / 2, y }, { x + size, y + size }, { x, y + size } };
            graphics.FillPolygon(&brush, points, _countof(points));
        } else {
            graphics.DrawLine(&pen, x, y, x + size, y + size);
            graphics.DrawLine(&pen, x, y + size, x + size, y);
        }
    }
    CRect barRect(textRect.left, textRect.bottom, textRect.right, textRect.bottom + unit);
    CBrush frameBrush(fHighContrast ? lpInfo->colorFg : RGB(128, 128, 128));
    dc.FrameRect(&barRect, &frameBrush);
    if (load > 0)
        dc.FillSolidRect(barRect.left, barRect.top, MulDiv(barRect.Width(), load, 100), barRect.Height(), color);
    if (lpInfo->fFocus) {
        dc.SetTextColor(lpInfo->colorFg);
        dc.SetBkColor(lpInfo->colorBg);
        dc.DrawFocusRect(&rect);
    }
    dc.RestoreDC(saved);
}

void CMonitorView::OnTabSwitching()
{
    TabSwitching(this, &m_Tab);
}

void CMonitorView::OnTabSwitched()
{
    TabSwitched(this, &m_Tab);
}

// The window is on a monitor with a different DPI.
void CMonitorView::OnTabDpiChanged()
{
    SetFonts();
    Layout();
}

/////////////////////////////////////////////////////////////////////////////
// CMonitorView message handlers

void CMonitorView::OnTimer(UINT_PTR nIDEvent)
{
    GetDocument()->Measure();
}

// The document has new values.
void CMonitorView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint)
{
    int current = m_Tab.m_hWnd ? m_Tab.GetCurrentTab() : -1;
    if (current < 0)
        return;                         // the tab control isn't ready
    for (int i = 0; i < SERVERS; ++i) {
        const SERVER& server = GetDocument()->m_servers[i];
        if (m_statuses[i] != server.GetStatus()) {
            ShowStatus(i);
            m_Tab.Announce(CString(server.lpszName) + _T(", ") + server.GetStatusText());  // for screen readers
        }
    }
    CRect rect, pageRect;
    m_Tab.GetClientRect(&rect);
    m_pPages[current]->GetWindowRect(&pageRect);
    m_Tab.ScreenToClient(&pageRect);
    rect.right = pageRect.left;
    m_Tab.InvalidateRect(&rect, FALSE);
    m_pPages[current]->ShowValues();
}

void CMonitorView::Layout()
{
    CRect rect;
    int margin = MulDiv(8, m_Tab.GetDPI(), 96);
    GetClientRect(&rect);
    rect.DeflateRect(margin, margin);
    m_Tab.MoveWindow(&rect);
}

void CMonitorView::OnSize(UINT nType, int cx, int cy)
{
    CFormView::OnSize(nType, cx, cy);
    if (m_Tab.m_hWnd)
        Layout();
}

// Selects the next server that needs attention.
void CMonitorView::OnNextProblem()
{
    int current = m_Tab.GetCurrentTab();
    for (int i = 1; i <= SERVERS; ++i) {
        int index = (current + i) % SERVERS;
        if (m_statuses[index] != STATUS_OK) {
            m_Tab.SetCurrentTab(index);
            return;
        }
    }
}

void CMonitorView::OnUpdateNextProblem(CCmdUI* pCmdUI)
{
    BOOL fProblem = FALSE;
    for (STATUS status : m_statuses)
        fProblem = fProblem || status != STATUS_OK;
    pCmdUI->Enable(fProblem);
}
