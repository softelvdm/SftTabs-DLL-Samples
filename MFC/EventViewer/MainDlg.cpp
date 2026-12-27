/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/
/* SftTabs/DLL 7.0 sample. Guide: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0.txt, API reference: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0-reference.txt - see AGENTS.md. */

#include "stdafx.h"
#include "MainDlg.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

#define WM_APP_LAYOUT   (WM_APP + 1)

/////////////////////////////////////////////////////////////////////////////
// Data

static const struct {
    LPCTSTR lpszLabel, lpszToolTip;
    SHSTOCKICONID icon;
    LPCTSTR lpszText;                   // shown on the page
} g_pages[PAGES] = {
    { _T("&Overview"), _T("The project in a few words"), SIID_INFO,
        _T("The Albany warehouse moves to a larger building.\n\nStart: March 1\nEnd: June 30\nOwner: Anna Berg") },
    { _T("&Tasks"), _T("What is left to do"), SIID_AUTOLIST,
        _T("Sign the lease for the new building\nOrder shelves and forklifts\nMove the stock, one hall at a time\nReturn the keys of the old building") },
    { _T("Re&view"), _T("This page can only be left when the review is complete"), SIID_RENAME,
        _T("A page can refuse to be left. As long as the check box below isn't checked, the application cancels every attempt to switch to another tab.") },
    { _T("&Budget"), _T("Planned and actual costs"), SIID_DOCASSOC,
        _T("Lease: $184,000\nEquipment: $96,500\nMoving company: $22,400\n\nSpent so far: $41,250") },
    { _T("Contracts"), _T("Not available yet"), SIID_LOCK,
        _T("") },
    { _T("&People"), _T("Who works on this project"), SIID_USERS,
        _T("Anna Berg, project owner\nMarco Silva, purchasing\nLi Wei, warehouse operations\nPriya Nair, finance") },
    { _T("&Files"), _T("Files of this project"), SIID_FOLDER,
        _T("Floor plan.dwg\nLease agreement.pdf\nMoving schedule.xlsx") },
};
#define PAGE_REVIEW     2
#define PAGE_CONTRACTS  4               // a disabled tab

// What a notification is about, which tells the function that returns its data
enum {
    ABOUT_NOTHING, ABOUT_CURRENT, ABOUT_NEXT, ABOUT_POINT, ABOUT_SCROLL, ABOUT_SIZE, ABOUT_CLIENTAREA, ABOUT_DRAG, ABOUT_DARKMODE,
    ABOUT_HIGHCONTRAST, ABOUT_DPI,
};

#define NOTIFICATION(name, about)   { name, _T(#name), about }

static const struct {
    int code;
    LPCTSTR lpszName;
    int about;
} g_notifications[] = {
    NOTIFICATION(SFTTABSN_SETFOCUS, ABOUT_CURRENT),
    NOTIFICATION(SFTTABSN_KILLFOCUS, ABOUT_CURRENT),
    NOTIFICATION(SFTTABSN_SWITCHING, ABOUT_NEXT),
    NOTIFICATION(SFTTABSN_SWITCHED, ABOUT_CURRENT),
    NOTIFICATION(SFTTABSN_SWITCHINGDISABLED, ABOUT_NEXT),
    NOTIFICATION(SFTTABSN_SCROLLED, ABOUT_SCROLL),
    NOTIFICATION(SFTTABSN_LAYOUT, ABOUT_NOTHING),
    NOTIFICATION(SFTTABSN_SIZECHANGED, ABOUT_SIZE),
    NOTIFICATION(SFTTABSN_CLIENTAREACHANGE, ABOUT_CLIENTAREA),
    NOTIFICATION(SFTTABSN_CLOSEBUTTON, ABOUT_CURRENT),
    NOTIFICATION(SFTTABSN_MINIMIZEBUTTON, ABOUT_NOTHING),
    NOTIFICATION(SFTTABSN_RESTOREBUTTON, ABOUT_NOTHING),
    NOTIFICATION(SFTTABSN_DRAGSTART, ABOUT_DRAG),
    NOTIFICATION(SFTTABSN_DRAGMOVE, ABOUT_DRAG),
    NOTIFICATION(SFTTABSN_DRAGDROP, ABOUT_DRAG),
    NOTIFICATION(SFTTABSN_TTSHOW, ABOUT_POINT),
    NOTIFICATION(SFTTABSN_TTPOP, ABOUT_NOTHING),
    NOTIFICATION(SFTTABSN_MOUSEMOVE, ABOUT_POINT),
    NOTIFICATION(SFTTABSN_LBUTTONDOWN, ABOUT_POINT),
    NOTIFICATION(SFTTABSN_LBUTTONDBLCLK, ABOUT_POINT),
    NOTIFICATION(SFTTABSN_MBUTTONDOWN, ABOUT_POINT),
    NOTIFICATION(SFTTABSN_MBUTTONDBLCLK, ABOUT_POINT),
    NOTIFICATION(SFTTABSN_RBUTTONDOWN, ABOUT_POINT),
    NOTIFICATION(SFTTABSN_RBUTTONDBLCLK, ABOUT_POINT),
    NOTIFICATION(SFTTABSN_LBUTTONDOWN_TEXT, ABOUT_NEXT),
    NOTIFICATION(SFTTABSN_LBUTTONDBLCLK_TEXT, ABOUT_NEXT),
    NOTIFICATION(SFTTABSN_LBUTTONDOWN_IMAGE, ABOUT_NEXT),
    NOTIFICATION(SFTTABSN_LBUTTONDBLCLK_IMAGE, ABOUT_NEXT),
    NOTIFICATION(SFTTABSN_LBUTTONDOWN_IMAGE2, ABOUT_NEXT),
    NOTIFICATION(SFTTABSN_LBUTTONDBLCLK_IMAGE2, ABOUT_NEXT),
    NOTIFICATION(SFTTABSN_LBUTTONDOWN_AREA, ABOUT_NEXT),
    NOTIFICATION(SFTTABSN_LBUTTONDBLCLK_AREA, ABOUT_NEXT),
    NOTIFICATION(SFTTABSN_DARKMODE_CHANGED, ABOUT_DARKMODE),
    NOTIFICATION(SFTTABSN_HIGHCONTRAST_CHANGED, ABOUT_HIGHCONTRAST),
    NOTIFICATION(SFTTABSN_DPI_CHANGED, ABOUT_DPI),
};

// How far the edges of the controls move when the dialog grows, in percent of its additional width and height
static const CDialogLayout::ANCHOR g_anchors[] = {
    { IDC_TAB, 0, 0, 100, 40 },
    { IDC_EVENTS, 0, 40, 100, 100 },
    { IDC_MOUSEMOVE, 100, 40, 100, 40 },
    { IDC_CLEAR, 100, 40, 100, 40 },
    { IDC_RESTORE, 100, 40, 100, 40 },
    { 0, 100, 0, 100, 0 },              // all others
};

// Windows' own icons are available in every size, so they are sharp at any DPI.
static HICON LoadStockIcon(SHSTOCKICONID id, int size)
{
    SHSTOCKICONINFO info = { sizeof(info) };
    HICON hIcon = NULL;
    if (SUCCEEDED(SHGetStockIconInfo(id, SHGSI_ICONLOCATION, &info)))
        SHDefExtractIconW(info.szPath, info.iIcon, 0, &hIcon, NULL, (UINT) size);
    return hIcon;
}

/////////////////////////////////////////////////////////////////////////////
// CEventList list view

void CEventList::Init()
{
    SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
    InsertColumn(0, _T("Event"));
    InsertColumn(1, _T("Event Data"));
}

void CEventList::ApplyColors()
{
    BOOL fDark = SftDarkMode_IsActive();
    COLORREF back = fDark ? SFTDARKMODE_BG_COLOR : GetSysColor(COLOR_WINDOW);
    SetBkColor(back);
    SetTextBkColor(back);
    SetTextColor(fDark ? SFTDARKMODE_TEXT_COLOR : GetSysColor(COLOR_WINDOWTEXT));
    SetWindowTheme(GetHeaderCtrl()->m_hWnd, fDark ? L"DarkMode_ItemsView" : NULL, NULL);
    Invalidate();
}

void CEventList::SizeColumns()
{
    CRect rect;
    GetClientRect(&rect);
    SetColumnWidth(0, rect.Width() * 48 / 100);
    SetColumnWidth(1, LVSCW_AUTOSIZE_USEHEADER);
}

// The list view's dark header keeps its dark text, so the text color is set when the header is drawn.
BOOL CEventList::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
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
// CTabPage dialog, the page of a tab

BEGIN_MESSAGE_MAP(CTabPage, CSftTabsPage)
    ON_BN_CLICKED(IDC_COMPLETE, OnComplete)
END_MESSAGE_MAP()

CTabPage::CTabPage(int page, CWnd* pParent) : CSftTabsPage(CTabPage::IDD, pParent)
{
    m_page = page;
    m_fReviewComplete = FALSE;
}

void CTabPage::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsPage::DoDataExchange(pDX);
    DDX_Check(pDX, IDC_COMPLETE, m_fReviewComplete);
}

// The page is created when its tab is current for the first time.
BOOL CTabPage::OnInitDialog()
{
    CSftTabsPage::OnInitDialog();
    SetDlgItemText(IDC_PAGETEXT, g_pages[m_page].lpszText);
    if (m_page == PAGE_REVIEW)
        GetDlgItem(IDC_COMPLETE)->ShowWindow(SW_SHOWNA);
    SftDarkMode_ApplyToDialog(m_hWnd);
    return FALSE;                       // the input focus stays where it is
}

void CTabPage::OnComplete()
{
    UpdateData(TRUE);
}

// The user is about to leave this page, returning FALSE keeps it.
BOOL CTabPage::AllowSwitch()
{
    return m_page != PAGE_REVIEW || m_fReviewComplete;
}

/////////////////////////////////////////////////////////////////////////////
// CMainDlg dialog

BEGIN_MESSAGE_MAP(CMainDlg, CSftTabsDialog)
    ON_BN_CLICKED(IDC_CLEAR, OnClear)
    ON_BN_CLICKED(IDC_RESTORE, OnRestoreTabs)
    ON_SFTTABSN_SWITCHING(IDC_TAB, OnTabSwitching)
    ON_SFTTABSN_LBUTTONDOWN_IMAGE2(IDC_TAB, OnTabCloseButton)
    ON_SFTTABSN_LBUTTONDBLCLK_IMAGE2(IDC_TAB, OnTabCloseButton)
    ON_SFTTABSN_CLOSEBUTTON(IDC_TAB, OnCloseButton)
    ON_SFTTABSN_MINIMIZEBUTTON(IDC_TAB, OnMinimizeButton)
    ON_SFTTABSN_RESTOREBUTTON(IDC_TAB, OnRestoreButton)
    ON_SFTTABSN_DRAGDROP(IDC_TAB, OnTabDropped)
    ON_SFTTABSN_DPI_CHANGED(IDC_TAB, OnTabDpiChanged)
    ON_WM_DESTROY()
    ON_WM_SIZE()
    ON_WM_GETMINMAXINFO()
    ON_MESSAGE(WM_DPICHANGED, OnDpiChanged)
    ON_MESSAGE(WM_APP_LAYOUT, OnAppLayout)
END_MESSAGE_MAP()

CMainDlg::CMainDlg(CWnd* pParent) : CSftTabsDialog(CMainDlg::IDD, pParent)
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
    memset(m_hIcons, 0, sizeof(m_hIcons));
    m_fLastEventDup = FALSE;
}

void CMainDlg::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_EVENTS, m_Events);
    DDX_Control(pDX, IDC_TAB, m_Tab);
}

LRESULT CMainDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    LRESULT lResult = CSftTabsDialog::WindowProc(message, wParam, lParam);
    if (message == WM_SETTINGCHANGE && m_Events.m_hWnd)
        m_Events.ApplyColors();         // dark mode may have changed
    return lResult;
}

BOOL CMainDlg::OnInitDialog()
{
    CSftTabsDialog::OnInitDialog();
    SetIcon(m_hIcon, TRUE);

    m_Layout.Init(this, g_anchors, m_Tab.GetDPI());     // before there are pages, which the tab control sizes
    m_Events.Init();
    InitTabs();
    SetDlgItemText(IDC_HELPTEXT,
        _T("The tab control sends its notifications to its parent window, which lists them below with the data it can ask for.\n\n")
        _T("- Switch tabs with the mouse, the arrow keys, Ctrl+Tab or Alt with an underlined letter.\n")
        _T("- The Review page doesn't let go until its check box is checked. Contracts is disabled.\n")
        _T("- Drag a tab to move it.\n")
        _T("- Click a tab's close button to hide it.\n")
        _T("- Click the scroll and window buttons and use the other mouse buttons."));
    SftDarkMode_ApplyToDialog(m_hWnd);
    m_Events.ApplyColors();
    m_Events.SizeColumns();
    CenterWindow();
    InitializeTabControl(0, &m_Tab);    // shows the first tab and its page
    ClearEvents();
    return TRUE;
}

void CMainDlg::OnOK()
{
    // the Enter key doesn't close the dialog
}

void CMainDlg::OnDestroy()
{
    CSftTabsDialog::OnDestroy();
    for (int i = 0; i < PAGES; ++i)
        if (m_hIcons[i])
            DestroyIcon(m_hIcons[i]);
}

void CMainDlg::OnSize(UINT type, int cx, int cy)
{
    CSftTabsDialog::OnSize(type, cx, cy);
    if (m_Tab.m_hWnd)
        OnAppLayout(0, 0);
}

void CMainDlg::OnGetMinMaxInfo(MINMAXINFO* lpInfo)
{
    CSftTabsDialog::OnGetMinMaxInfo(lpInfo);
    if (m_Tab.m_hWnd)
        m_Layout.GetMinSize(m_Tab.GetDPI(), lpInfo->ptMinTrackSize);
}

LRESULT CMainDlg::OnDpiChanged(WPARAM wParam, LPARAM lParam)
{
    PostMessage(WM_APP_LAYOUT);         // after Windows has moved the controls
    return Default();
}

LRESULT CMainDlg::OnAppLayout(WPARAM wParam, LPARAM lParam)
{
    m_Layout.Apply(m_Tab.GetDPI());
    m_Events.SizeColumns();
    return 0;
}

/////////////////////////////////////////////////////////////////////////////
// Event Log

void CMainDlg::AddEvent(LPCTSTR lpszTitle, LPCTSTR lpszData)
{
    CString strData = lpszData;

    if (m_strLastEvent == lpszTitle) {
        if (m_fLastEventDup)
            return;
        m_fLastEventDup = TRUE;
        strData.Format(_T("Additional %s events ... now suppressed"), lpszTitle);
    } else {
        m_strLastEvent = lpszTitle;
        m_fLastEventDup = FALSE;
    }

    int index = m_Events.InsertItem(m_Events.GetItemCount(), lpszTitle);
    m_Events.SetItemText(index, 1, strData);
    m_Events.SetItemState(-1, 0, LVIS_SELECTED);
    m_Events.SetItemState(index, LVIS_SELECTED, LVIS_SELECTED);
    m_Events.EnsureVisible(index, FALSE);
}

void CMainDlg::ClearEvents()
{
    m_Events.DeleteAllItems();
    m_strLastEvent.Empty();
    m_fLastEventDup = FALSE;
}

// Returns the label of a tab without its & character.
CString CMainDlg::TabName(int index)
{
    CString strName = _T("no tab");
    if (index >= 0 && index < m_Tab.GetCount()) {
        m_Tab.GetTabLabel(index, strName);
        strName.Remove(_T('&'));
    }
    return strName;
}

// Logs a notification with the data the application can ask for while it handles it.
void CMainDlg::LogNotification(int code)
{
    CString strName, strTitle, strData;
    SFTTABS_CONTROL Ctl;
    int i, index;

    if (code == SFTTABSN_MOUSEMOVE && IsDlgButtonChecked(IDC_MOUSEMOVE) != BST_CHECKED)
        return;
    for (i = 0; i < _countof(g_notifications) && g_notifications[i].code != code; ++i)
        ;
    if (i >= _countof(g_notifications))
        return;                         // notifications for internal use

    switch (g_notifications[i].about) {
    case ABOUT_CURRENT:
        index = m_Tab.GetCurrentTab();
        strName = TabName(index);
        strData.Format(_T("GetCurrentTab=%d"), index);
        break;
    case ABOUT_NEXT:
        index = m_Tab.GetNextTab();
        strName = TabName(index);
        strData.Format(_T("GetNextTab=%d GetCurrentTab=%d"), index, m_Tab.GetCurrentTab());
        break;
    case ABOUT_POINT: {
        CPoint pt;
        GetCursorPos(&pt);
        m_Tab.ScreenToClient(&pt);
        index = m_Tab.HitTest(pt.x, pt.y);
        strName = TabName(index);
        strData.Format(_T("GetCursorPos=%d,%d in the tab control, HitTest=%d"), pt.x, pt.y, index);
        break;
     }
    case ABOUT_SCROLL:
        m_Tab.GetControlInfo(&Ctl);
        strName = TabName(Ctl.visibleLeftTab);
        strData.Format(_T("SFTTABS_CONTROL: visibleLeftTab=%d fLeftButton=%d fRightButton=%d"), Ctl.visibleLeftTab, Ctl.fLeftButton, Ctl.fRightButton);
        break;
    case ABOUT_SIZE: {
        CRect rect;
        m_Tab.GetClientRect(&rect);
        strData.Format(_T("GetClientRect=%d,%d"), rect.right, rect.bottom);
        break;
     }
    case ABOUT_CLIENTAREA:
        m_Tab.GetControlInfo(&Ctl);
        strData.Format(_T("SFTTABS_CONTROL: ClientRect=%d,%d,%d,%d"), Ctl.ClientRect.left, Ctl.ClientRect.top, Ctl.ClientRect.right, Ctl.ClientRect.bottom);
        break;
    case ABOUT_DRAG: {
        SFTTABS_DRAGINFO dragInfo;
        m_Tab.GetDragInfo(&dragInfo);
        strName = TabName(dragInfo.reorderTab);
        strData.Format(_T("SFTTABS_DRAGINFO: reorderTab=%d targetTab=%d targetIsTabControl=%d targetAllowed=%d targetCursorPoint=%d,%d"),
            dragInfo.reorderTab, dragInfo.targetTab, dragInfo.targetIsTabControl, dragInfo.targetAllowed,
            dragInfo.targetCursorPoint.x, dragInfo.targetCursorPoint.y);
        break;
     }
    case ABOUT_DARKMODE:
        strData.Format(_T("IsDarkModeActive=%d"), m_Tab.IsDarkModeActive());
        break;
    case ABOUT_HIGHCONTRAST:
        strData.Format(_T("IsHighContrastActive=%d"), m_Tab.IsHighContrastActive());
        break;
    case ABOUT_DPI:
        strData.Format(_T("GetDPI=%d"), m_Tab.GetDPI());
        break;
    }

    strTitle = g_notifications[i].lpszName;
    if (!strName.IsEmpty())
        strTitle += _T(" (") + strName + _T(")");
    if (code == SFTTABSN_SWITCHING && IsSwitchRefused())
        strTitle += _T(" - refused, the review isn't complete");
    AddEvent(strTitle, strData);
}

// This sample logs every notification before the base class shows and hides the pages and calls the functions of the message map.
BOOL CMainDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
    if (LOWORD(wParam) == IDC_TAB && m_Tab.m_hWnd)
        LogNotification(HIWORD(wParam));
    return CSftTabsDialog::OnCommand(wParam, lParam);
}

void CMainDlg::OnClear()
{
    ClearEvents();
}

/////////////////////////////////////////////////////////////////////////////
// Tabs

CTabPage* CMainDlg::GetPage(int index)
{
    return (CTabPage*) m_Tab.GetTabDialog(index);
}

BOOL CMainDlg::IsSwitchRefused()
{
    CTabPage* pPage = GetPage(m_Tab.GetCurrentTab());
    return pPage && !pPage->AllowSwitch();
}

void CMainDlg::InitTabs()
{
    SFTTABS_CONTROL Ctl;

    m_Tab.SetVersion(SFTTABS_7_0);
    m_Tab.SetImageScaling(SFTTABS_IMAGESCALING_STRETCH);
    m_Tab.SetAccessibleName(_T("Warehouse Project"));
    m_Tab.SetTabMenu();
    m_Tab.SetUIText(SFTTABS_UITEXT_RESTORE, _T("Ma&ximize or Restore"));
    for (int i = 0; i < PAGES; ++i) {
        SFTTABS_TAB Tab;
        int index = m_Tab.AddTab(g_pages[i].lpszLabel);
        m_Tab.SetToolTip(index, g_pages[i].lpszToolTip);
        m_Tab.GetTabInfo(index, &Tab);
        Tab.fEnabled = i != PAGE_CONTRACTS;
        Tab.fHasCloseButton = TRUE;
        m_Tab.SetTabInfo(index, &Tab);
        m_Tab.SetTabDialog(index, new CTabPage(i, this));   // deleted when the dialog is destroyed
    }
    SetTabIcons();

    m_Tab.GetControlInfo(&Ctl);
    Ctl.style = SFTTABSSTYLE_MODERN_I;
    Ctl.nRows = 1;
    Ctl.fScrollable = TRUE;
    Ctl.buttonStyle = BMBUTTONSTYLE_THEME_SCROLL;
    Ctl.fCondScrollButtons = TRUE;
    Ctl.fClientArea = TRUE;
    Ctl.fDialog = TRUE;
    Ctl.fAllowThemes = TRUE;
    Ctl.fUseExactRegion = TRUE;
    Ctl.fNoTruncatePattern = TRUE;
    Ctl.fToolTips = TRUE;
    Ctl.fFlyby = TRUE;
    Ctl.fShowFocusRectangle = TRUE;
    Ctl.fReorder = TRUE;
    Ctl.fMinimizeButton = Ctl.fRestoreButton = Ctl.fClosable = TRUE;
    Ctl.fSendWMCLOSE = FALSE;           // SFTTABSN_CLOSEBUTTON instead of WM_CLOSE
    Ctl.nDarkMode = SFTTABS_DARKMODE_AUTO;
    Ctl.nHighContrastMode = SFTTABS_HIGHCONTRAST_AUTO;
    _tcscpy_s(Ctl.szLeftToolTip, _T("Scroll left"));
    _tcscpy_s(Ctl.szRightToolTip, _T("Scroll right"));
    _tcscpy_s(Ctl.szMinimizeToolTip, _T("Minimize"));
    _tcscpy_s(Ctl.szRestoreToolTip, _T("Maximize or restore"));
    _tcscpy_s(Ctl.szCloseToolTip, _T("Close the current tab"));
    m_Tab.SetControlInfo(&Ctl);
}

// Loads the icons for the DPI of the monitor that shows the tab control and gives every tab its icon.
void CMainDlg::SetTabIcons()
{
    HICON hOldIcons[PAGES];
    int size = MulDiv(16, m_Tab.GetDPI(), 96);

    memcpy(hOldIcons, m_hIcons, sizeof(hOldIcons));
    for (int i = 0; i < PAGES; ++i)
        m_hIcons[i] = LoadStockIcon(g_pages[i].icon, size);
    for (int i = 0; i < m_Tab.GetCount(); ++i) {
        SFTTABS_TAB Tab;
        m_Tab.GetTabInfo(i, &Tab);
        Tab.graph.location = SFTTABS_GRAPH_LEFT;
        Sft_SetPictureIcon_16x16(&Tab.TabPicture, m_hIcons[GetPage(i)->m_page]);
        m_Tab.SetTabInfo(i, &Tab);
    }
    for (int i = 0; i < PAGES; ++i)
        if (hOldIcons[i])
            DestroyIcon(hOldIcons[i]);
}

void CMainDlg::SetHidden(int index, BOOL fHidden)
{
    SFTTABS_TAB Tab;
    m_Tab.GetTabInfo(index, &Tab);
    Tab.fHidden = fHidden;
    m_Tab.SetTabInfo(index, &Tab);
}

// A closed tab is only hidden, so it can be restored. Another tab is made current first, which the page can refuse.
void CMainDlg::CloseTab(int index)
{
    if (index == m_Tab.GetCurrentTab()) {
        m_Tab.SwitchTab(TRUE);
        if (index == m_Tab.GetCurrentTab())
            m_Tab.SwitchTab(FALSE);     // there is no next tab
        if (index == m_Tab.GetCurrentTab())
            return;
    }
    SetHidden(index, TRUE);
}

void CMainDlg::OnRestoreTabs()
{
    for (int i = 0; i < m_Tab.GetCount(); ++i)
        SetHidden(i, FALSE);
}

/////////////////////////////////////////////////////////////////////////////
// Notifications of the tab control

void CMainDlg::OnTabSwitching()
{
    if (IsSwitchRefused())
        MessageBeep(MB_ICONWARNING);    // the base class cancels the switch
}

void CMainDlg::OnTabCloseButton()
{
    CloseTab(m_Tab.GetNextTab());
    m_Tab.SendMessage(WM_CANCELMODE);   // the click doesn't switch to another tab
}

void CMainDlg::OnCloseButton()
{
    CloseTab(m_Tab.GetCurrentTab());
}

void CMainDlg::OnMinimizeButton()
{
    ShowWindow(SW_MINIMIZE);
}

void CMainDlg::OnRestoreButton()
{
    ShowWindow(IsZoomed() ? SW_RESTORE : SW_MAXIMIZE);
}

void CMainDlg::OnTabDropped()
{
    SFTTABS_DRAGINFO dragInfo;
    m_Tab.GetDragInfo(&dragInfo);
    if (dragInfo.targetAllowed)
        m_Tab.MoveTab(dragInfo.reorderTab, dragInfo.targetTab);
}

void CMainDlg::OnTabDpiChanged()
{
    SetTabIcons();
}
