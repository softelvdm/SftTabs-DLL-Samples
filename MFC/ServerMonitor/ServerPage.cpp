/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/
/* SftTabs/DLL 7.0 sample. Guide: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0.txt, API reference: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0-reference.txt - see AGENTS.md. */

#include "stdafx.h"
#include "ServerPage.h"
#include "resource.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

static const struct { LPCTSTR lpszName, lpszFormat; int scale; } g_measures[MEASURES] = {
    { _T("CPU load"), _T("%d %%"), 100 },
    { _T("Memory in use"), _T("%d %%"), 100 },
    { _T("Requests per second"), _T("%d"), 1200 },
    { _T("Response time"), _T("%d ms"), 60 },
};

COLORREF GetStatusColor(STATUS status, BOOL fDark)
{
    static const COLORREF colors[] = { RGB(16, 124, 16), RGB(202, 80, 16), RGB(196, 43, 28) };
    static const COLORREF darkColors[] = { RGB(108, 203, 95), RGB(252, 165, 75), RGB(255, 153, 164) };
    return fDark ? darkColors[status] : colors[status];
}

/////////////////////////////////////////////////////////////////////////////
// CValueList list view

void CValueList::ApplyColors()
{
    BOOL fDark = SftDarkMode_IsActive();
    COLORREF back = fDark ? SFTDARKMODE_BG_COLOR : GetSysColor(COLOR_WINDOW);
    SetBkColor(back);
    SetTextBkColor(back);
    SetTextColor(fDark ? SFTDARKMODE_TEXT_COLOR : GetSysColor(COLOR_WINDOWTEXT));
    SetWindowTheme(GetHeaderCtrl()->m_hWnd, fDark ? L"DarkMode_ItemsView" : NULL, NULL);
    Invalidate();
}

// The list view's dark header keeps its dark text, so the text color is set when the header is drawn.
BOOL CValueList::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
    LPNMCUSTOMDRAW lpDraw = (LPNMCUSTOMDRAW) lParam;
    if (lpDraw->hdr.code == NM_CUSTOMDRAW && SftDarkMode_IsActive()) {
        if (lpDraw->dwDrawStage == CDDS_PREPAINT) {
            *pResult = CDRF_NOTIFYITEMDRAW;
            return TRUE;
        }
        if (lpDraw->dwDrawStage == CDDS_ITEMPREPAINT)
            ::SetTextColor(lpDraw->hdc, SFTDARKMODE_TEXT_COLOR);
    }
    return CListCtrl::OnNotify(wParam, lParam, pResult);
}

/////////////////////////////////////////////////////////////////////////////
// CServerPage

BEGIN_MESSAGE_MAP(CServerPage, CWnd)
    ON_WM_PAINT()
    ON_WM_SIZE()
    ON_NOTIFY(LVN_ITEMCHANGED, IDC_VALUES, OnItemChanged)
END_MESSAGE_MAP()

CServerPage::CServerPage(const SERVER& server) : m_server(server)
{
    m_pTabCtl = NULL;
    m_measure = MEASURE_LOAD;
    m_dpi = 96;
}

// Called when the tab of this page becomes the current tab
BOOL CServerPage::ActivatePage(CWnd* pParent, CSftTabs* pTabCtl)
{
    if (!m_hWnd) {
        m_pTabCtl = pTabCtl;
        if (!CreateEx(WS_EX_CONTROLPARENT, AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW, ::LoadCursor(NULL, IDC_ARROW)), m_server.lpszName,
                WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), pParent, IDC_PAGE))
            return FALSE;
        m_ListName.Create(_T("Measurements"), WS_CHILD, CRect(0, 0, 0, 0), this);    // screen readers use this hidden label
        m_List.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS | LVS_NOSORTHEADER, CRect(0, 0, 0, 0), this, IDC_VALUES);
        m_List.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
        m_List.InsertColumn(0, _T("Measurement"));
        m_List.InsertColumn(1, _T("Now"), LVCFMT_RIGHT);
        m_List.InsertColumn(2, _T("Average"), LVCFMT_RIGHT);
        m_List.InsertColumn(3, _T("Highest"), LVCFMT_RIGHT);
        for (int i = 0; i < MEASURES; ++i)
            m_List.InsertItem(i, g_measures[i].lpszName);
        m_List.SetItemState(m_measure, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
        SftDarkMode_ApplyToDialog(m_hWnd);
        m_List.ApplyColors();
        SetFonts();
    }
    ShowValues();
    SftTabs_SetPageActive(m_hWnd, pTabCtl->m_hWnd, NULL);   // the tab control now sizes the page
    EnableWindow(TRUE);
    ShowWindow(SW_SHOW);
    return TRUE;
}

// Called when another tab is about to become the current tab and, with fFinal TRUE, when the application ends
void CServerPage::DeactivatePage(CWnd* pParent, CSftTabs* pTabCtl, BOOL fFinal)
{
    if (!m_hWnd)
        return;                         // the page was never shown
    if (fFinal)
        DestroyWindow();
    else {
        if (IsChild(GetFocus()))
            pTabCtl->SetFocus();
        ShowWindow(SW_HIDE);
        EnableWindow(FALSE);
    }
    SftTabs_SetPageInactive(pTabCtl->m_hWnd);
}

LRESULT CServerPage::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    LRESULT result;
    if (SftTabs_HandleWindowMessage(m_hWnd, message, wParam, lParam, &result))
        return result;
    if (message == WM_ERASEBKGND)
        return TRUE;                    // OnPaint paints everything
    BOOL fHandled = SftDarkMode_HandleWindowMessage(m_hWnd, message, wParam, lParam, &result);
    if ((message == WM_SETTINGCHANGE || message == WM_SYSCOLORCHANGE) && m_List.m_hWnd) {
        m_List.ApplyColors();
        Invalidate();
    }
    return fHandled ? result : CWnd::WindowProc(message, wParam, lParam);
}

/////////////////////////////////////////////////////////////////////////////
// Layout

void CServerPage::SetFonts()
{
    LOGFONT lf;

    if (!m_hWnd)
        return;                         // the page was never shown
    m_dpi = m_pTabCtl->GetDPI();
    m_pTabCtl->GetFont()->GetLogFont(&lf);
    lf.lfHeight = -MulDiv(14, m_dpi, 72);
    lf.lfWeight = FW_SEMIBOLD;
    m_TitleFont.DeleteObject();
    m_TitleFont.CreateFontIndirect(&lf);
    m_List.SetFont(m_pTabCtl->GetFont());
    Layout();
}

// The list has the height of its lines, the chart uses the rest.
void CServerPage::Layout()
{
    CRect rect, itemRect;
    int margin = MulDiv(16, m_dpi, 96), columnWidth = MulDiv(90, m_dpi, 96);

    GetClientRect(&rect);
    rect.DeflateRect(margin, margin);
    m_List.GetItemRect(MEASURES - 1, &itemRect, LVIR_BOUNDS);
    int height = itemRect.bottom + 2 * GetSystemMetrics(SM_CYBORDER);
    m_List.SetWindowPos(NULL, rect.left, max(rect.top, rect.bottom - height), rect.Width(), height, SWP_NOZORDER | SWP_NOACTIVATE);
    m_List.SetColumnWidth(0, max(columnWidth, rect.Width() - 2 * GetSystemMetrics(SM_CXBORDER) - 3 * columnWidth));
    for (int i = 1; i <= 3; ++i)
        m_List.SetColumnWidth(i, columnWidth);
    Invalidate();
}

CRect CServerPage::GetChartRect()
{
    CRect rect, listRect;
    int margin = MulDiv(16, m_dpi, 96);

    GetClientRect(&rect);
    m_List.GetWindowRect(&listRect);
    ScreenToClient(&listRect);
    rect.DeflateRect(margin, 0);
    rect.top = MulDiv(76, m_dpi, 96);
    rect.bottom = listRect.top - margin;
    return rect;
}

void CServerPage::OnSize(UINT nType, int cx, int cy)
{
    CWnd::OnSize(nType, cx, cy);
    if (m_List.m_hWnd)
        Layout();
}

/////////////////////////////////////////////////////////////////////////////
// Values

void CServerPage::ShowValues()
{
    if (!m_hWnd)
        return;
    for (int i = 0; i < MEASURES; ++i) {
        MEASURE measure = (MEASURE) i;
        int values[] = { m_server.GetValue(measure), m_server.GetAverage(measure), m_server.GetHighest(measure) };
        for (int column = 0; column < _countof(values); ++column) {
            CString strText(_T("-"));
            if (values[column] >= 0)
                strText.Format(g_measures[i].lpszFormat, values[column]);
            if (m_List.GetItemText(i, column + 1) != strText)
                m_List.SetItemText(i, column + 1, strText);
        }
    }
    CRect rect;
    GetClientRect(&rect);
    rect.bottom = GetChartRect().bottom;
    InvalidateRect(&rect);
}

// The chart shows the selected line of the list.
void CServerPage::OnItemChanged(NMHDR* pNMHDR, LRESULT* pResult)
{
    NMLISTVIEW* pItem = (NMLISTVIEW*) pNMHDR;
    if ((pItem->uNewState & LVIS_SELECTED) && !(pItem->uOldState & LVIS_SELECTED)) {
        m_measure = (MEASURE) pItem->iItem;
        Invalidate();
    }
    *pResult = 0;
}

void CServerPage::OnPaint()
{
    CPaintDC paintDC(this);
    CDC dc;
    CBitmap bitmap;
    CRect rect;
    BOOL fDark = SftTabs_IsDarkModeActive(m_pTabCtl->m_hWnd), fHighContrast = SftTabs_IsHighContrastActive(m_pTabCtl->m_hWnd);
    COLORREF text = fDark ? RGB(230, 230, 230) : GetSysColor(COLOR_WINDOWTEXT);
    COLORREF line = fHighContrast ? GetSysColor(COLOR_HIGHLIGHT) : fDark ? RGB(96, 205, 255) : RGB(0, 95, 184);

    GetClientRect(&rect);
    dc.CreateCompatibleDC(&paintDC);
    bitmap.CreateCompatibleBitmap(&paintDC, rect.Width(), rect.Height());
    CBitmap* pOldBitmap = dc.SelectObject(&bitmap);
    dc.FillSolidRect(&rect, fDark ? SFTDARKMODE_BG_COLOR : GetSysColor(COLOR_WINDOW));

    CString strText;
    CRect textRect(rect);
    textRect.DeflateRect(MulDiv(16, m_dpi, 96), MulDiv(12, m_dpi, 96));
    dc.SetBkMode(TRANSPARENT);
    dc.SetTextColor(text);
    CFont* pOldFont = dc.SelectObject(&m_TitleFont);
    dc.DrawText(m_server.lpszName, &textRect, DT_LEFT | DT_TOP | DT_SINGLELINE | DT_NOPREFIX);
    textRect.top += MulDiv(26, m_dpi, 96);
    dc.SelectObject(m_pTabCtl->GetFont());
    strText.Format(_T("%s, %s"), m_server.lpszRole, m_server.GetStatusText());
    if (m_server.GetStatus() != STATUS_OK && !fHighContrast)
        dc.SetTextColor(GetStatusColor(m_server.GetStatus(), fDark));
    dc.DrawText(strText, &textRect, DT_LEFT | DT_TOP | DT_SINGLELINE | DT_NOPREFIX);
    DrawChart(dc, GetChartRect(), text, line);
    dc.SelectObject(pOldFont);

    paintDC.BitBlt(0, 0, rect.Width(), rect.Height(), &dc, 0, 0, SRCCOPY);
    dc.SelectObject(pOldBitmap);
}

void CServerPage::DrawChart(CDC& dc, CRect rect, COLORREF text, COLORREF line)
{
    const int lines = 4;
    const int* values = m_server.values[m_measure];
    int scale = g_measures[m_measure].scale;
    CString strText;
    CSize size = dc.GetTextExtent(_T("0000"));

    dc.SetTextColor(text);
    dc.DrawText(g_measures[m_measure].lpszName + CString(_T(", last two minutes")), &rect, DT_LEFT | DT_TOP | DT_SINGLELINE | DT_NOPREFIX);
    rect.top += size.cy * 2;
    rect.left += size.cx + MulDiv(6, m_dpi, 96);
    if (rect.Height() < size.cy * 2 || rect.Width() < size.cx)
        return;                         // the window is too small

    for (int i = 0; i <= lines; ++i) {
        int y = rect.bottom - 1 - MulDiv(rect.Height() - 1, i, lines);
        CRect labelRect(rect.left - size.cx - MulDiv(6, m_dpi, 96), y - size.cy, rect.left - MulDiv(6, m_dpi, 96), y + size.cy);
        strText.Format(_T("%d"), scale * i / lines);
        dc.DrawText(strText, &labelRect, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
        dc.FillSolidRect(rect.left, y, rect.Width(), 1, RGB(128, 128, 128));
    }

    Gdiplus::Graphics graphics(dc);
    Gdiplus::Color color(GetRValue(line), GetGValue(line), GetBValue(line));
    Gdiplus::Pen pen(color, 2.0f * m_dpi / 96);
    Gdiplus::SolidBrush brush(Gdiplus::Color(40, color.GetR(), color.GetG(), color.GetB()));
    graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    pen.SetLineJoin(Gdiplus::LineJoinRound);

    // a line for each time the server was running
    for (int start = 0; start < HISTORY; ) {
        Gdiplus::PointF points[HISTORY + 2];
        int count = 0;
        for ( ; start + count < HISTORY && values[start + count] >= 0; ++count)
            points[count] = Gdiplus::PointF(rect.left + (float) rect.Width() * (start + count) / (HISTORY - 1), rect.bottom - (float) rect.Height() * min(values[start + count], scale) / scale);
        if (count > 1) {
            graphics.DrawLines(&pen, points, count);
            points[count] = Gdiplus::PointF(points[count - 1].X, (float) rect.bottom);
            points[count + 1] = Gdiplus::PointF(points[0].X, (float) rect.bottom);
            graphics.FillPolygon(&brush, points, count + 2);
        }
        start += count + 1;
    }
}
