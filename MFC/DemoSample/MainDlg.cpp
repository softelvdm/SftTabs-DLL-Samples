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

static const PAGE g_pages[PAGES] = {
    { _T("&General"), _T("&General\r\nInformation"), _T("Address and terms"), SIID_INFO, RGB(40, 130, 220),
        _T("Field\tValue"), {
        _T("Customer\tContoso, Ltd."),
        _T("Customer number\tC-10418"),
        _T("Industry\tOffice furniture"),
        _T("Address\t4567 Main Street, Buffalo, NY 14203"),
        _T("Phone\t(716) 555-0136"),
        _T("Payment terms\t30 days net"),
        _T("Credit limit\t$50,000"),
        _T("Sales representative\tAnna Berg"), } },
    { _T("&Contacts"), _T("&Contacts\r\nand Roles"), _T("People at Contoso"), SIID_USERS, RGB(50, 150, 70),
        _T("Name\tTitle\tPhone"), {
        _T("Joan Keller\tPurchasing Manager\t(716) 555-0137"),
        _T("Omar Haddad\tAccounts Payable\t(716) 555-0141"),
        _T("Priya Nair\tWarehouse Supervisor\t(716) 555-0150"),
        _T("Tom Becker\tFacilities\t(716) 555-0162"), } },
    { _T("&Orders"), _T("Open\r\n&Orders"), _T("Orders that are not complete"), SIID_AUTOLIST, RGB(215, 140, 30),
        _T("Order\tProduct\tStatus\tAmount"), {
        _T("SO-20931\tOffice chairs (24)\tShipped\t$4,776.00"),
        _T("SO-20945\tStanding desks (8)\tPacking\t$5,112.00"),
        _T("SO-20952\tFiling cabinets (6)\tWaiting for stock\t$1,494.00"),
        _T("SO-20960\tDesk lamps (40)\tConfirmed\t$1,396.00"),
        _T("SO-20977\tMeeting table\tConfirmed\t$1,890.00"), } },
    { _T("&Invoices"), _T("Unpaid\r\n&Invoices"), _T("Invoices and payments"), SIID_DOCASSOC, RGB(200, 65, 65),
        _T("Invoice\tOrder\tStatus\tAmount"), {
        _T("INV-7714\tSO-20868\tPaid\t$2,310.00"),
        _T("INV-7729\tSO-20890\tPaid\t$918.00"),
        _T("INV-7741\tSO-20903\tOverdue\t$3,205.00"),
        _T("INV-7755\tSO-20931\tOpen\t$4,776.00"), } },
    { _T("&Shipping"), _T("&Shipping\r\nAddresses"), _T("Addresses and carriers"), SIID_WORLD, RGB(20, 150, 160),
        _T("Location\tAddress\tCarrier"), {
        _T("Headquarters\t4567 Main Street, Buffalo, NY\tTailspin Freight"),
        _T("Warehouse East\t12 Dock Road, Albany, NY\tTailspin Freight"),
        _T("Warehouse West\t800 Harbor Drive, Tacoma, WA\tWingtip Express"),
        _T("Showroom\t31 Market Square, Boston, MA\tWingtip Express"), } },
    { _T("&Notes"), _T("&Notes and\r\nReminders"), _T("Notes about this customer"), SIID_RENAME, RGB(150, 90, 190),
        _T("Author\tNote"), {
        _T("Anna Berg\tPrefers deliveries before 10 a.m."),
        _T("Marco Silva\tAsked for a quote for 30 more standing desks"),
        _T("Li Wei\tThe loading dock takes trucks up to 26 feet"),
        _T("Anna Berg\tRenew the volume discount in March"), } },
    { _T("&Documents"), _T("Shared\r\n&Documents"), _T("Files shared with this customer"), SIID_FOLDER, RGB(190, 160, 30),
        _T("File\tType\tSize"), {
        _T("Supply agreement\tPDF document\t212 KB"),
        _T("Floor plan Buffalo\tDrawing\t1,840 KB"),
        _T("Price list\tSpreadsheet\t97 KB"),
        _T("Furniture catalog\tPDF document\t12,410 KB"),
        _T("Credit application\tPDF document\t88 KB"), } },
    { _T("&History"), _T("Change\r\n&History"), _T("Who changed this customer"), SIID_SLOWFILE, RGB(110, 120, 135),
        _T("User\tChange"), {
        _T("Anna Berg\tCredit limit raised to $50,000"),
        _T("Marco Silva\tContact Priya Nair added"),
        _T("Li Wei\tShipping address Showroom added"),
        _T("Marco Silva\tPayment terms changed to 30 days net"),
        _T("Anna Berg\tCustomer created"), } },
};
#define PAGE_NOTES  5                   // shown by tabs added with the Add Tab button

static LPCTSTR g_modes[] = { _T("Off"), _T("On"), _T("Auto") };
static LPCTSTR g_rows[] = { _T("One row, scrolling"), _T("One row"), _T("Two rows"), _T("Three rows"), _T("As many as needed") };
static LPCTSTR g_widths[] = { _T("Fits the text"), _T("Same for all tabs"), _T("Fills the row") };
static LPCTSTR g_pictures[] = { _T("None"), _T("Left"), _T("Right"), _T("Above the text"), _T("Below the text") };
static LPCTSTR g_scrollButtons[] = { _T("Windows theme, scroll bar"), _T("Windows theme, button"), _T("Flat"), _T("Standard"), _T("Hidden") };
static const short g_scrollButtonStyles[] = {
    BMBUTTONSTYLE_THEME_SCROLL, BMBUTTONSTYLE_THEME_BUTTON, BMBUTTONSTYLE_HOVER_BUTTON, BMBUTTONSTYLE_95_2, BMBUTTONSTYLE_THEME_SCROLL,
};
static LPCTSTR g_effects[] = { _T("None"), _T("Roll"), _T("Slide"), _T("Expand") };
static const DWORD g_effectStyles[] = { 0, SFTTABS_ROLL_FROM_TOP, SFTTABS_SLIDE_FROM_LEFT, SFTTABS_EXPAND_CENTER };

// How far the edges of the controls move when the dialog grows, in percent of its additional width and height
static const CDialogLayout::ANCHOR g_anchors[] = {
    { IDC_TAB, 0, 0, 100, 100 },
    { IDC_CURRENT, 0, 100, 100, 100 },
    { IDC_HELPTEXT, 0, 100, 100, 100 },
    { IDCANCEL, 100, 100, 100, 100 },
    { 0, 100, 0, 100, 0 },              // all others
};

// Mixes a color with the background, so the text on it stays readable in light and dark mode.
static COLORREF Mix(COLORREF color, COLORREF back, int percent)
{
    return RGB((GetRValue(color) * percent + GetRValue(back) * (100 - percent)) / 100,
        (GetGValue(color) * percent + GetGValue(back) * (100 - percent)) / 100,
        (GetBValue(color) * percent + GetBValue(back) * (100 - percent)) / 100);
}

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
// CPageList list view

void CPageList::Fill(const PAGE* pPage)
{
    CString strText;
    int columns = 0;

    SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
    while (AfxExtractSubString(strText, pPage->lpszColumns, columns, _T('\t')))
        InsertColumn(columns++, strText);
    for (int row = 0; row < ROWS && pPage->lpszRows[row]; ++row) {
        for (int col = 0; col < columns; ++col) {
            AfxExtractSubString(strText, pPage->lpszRows[row], col, _T('\t'));
            if (col == 0)
                InsertItem(row, strText);
            else
                SetItemText(row, col, strText);
        }
    }
}

void CPageList::SizeColumns()
{
    for (int i = 0; i < GetHeaderCtrl()->GetItemCount(); ++i)
        SetColumnWidth(i, LVSCW_AUTOSIZE_USEHEADER);
}

void CPageList::ApplyColors()
{
    BOOL fDark = SftDarkMode_IsActive();
    COLORREF back = fDark ? SFTDARKMODE_BG_COLOR : GetSysColor(COLOR_WINDOW);
    SetBkColor(back);
    SetTextBkColor(back);
    SetTextColor(fDark ? SFTDARKMODE_TEXT_COLOR : GetSysColor(COLOR_WINDOWTEXT));
    SetWindowTheme(GetHeaderCtrl()->m_hWnd, fDark ? L"DarkMode_ItemsView" : NULL, NULL);
    SizeColumns();                      // the margins of the texts depend on the theme
    Invalidate();
}

// The list view's dark header keeps its dark text, so the text color is set when the header is drawn.
BOOL CPageList::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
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
    ON_WM_SIZE()
END_MESSAGE_MAP()

CTabPage::CTabPage(const PAGE* pPage, CWnd* pParent) : CSftTabsPage(CTabPage::IDD, pParent)
{
    m_pPage = pPage;
}

void CTabPage::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsPage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST, m_List);
}

// The page is created when its tab is current for the first time.
BOOL CTabPage::OnInitDialog()
{
    CSftTabsPage::OnInitDialog();
    m_List.Fill(m_pPage);
    ApplyDarkMode();
    return FALSE;                       // the input focus stays where it is
}

void CTabPage::ApplyDarkMode()
{
    SftDarkMode_ApplyToDialog(m_hWnd);
    m_List.ApplyColors();
}

LRESULT CTabPage::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    LRESULT lResult = CSftTabsPage::WindowProc(message, wParam, lParam);
    if (message == WM_SETTINGCHANGE && m_List.m_hWnd)
        m_List.ApplyColors();           // dark mode may have changed
    return lResult;
}

void CTabPage::OnSize(UINT type, int cx, int cy)
{
    CSftTabsPage::OnSize(type, cx, cy);
    if (m_List.m_hWnd) {
        int margin = MulDiv(8, m_pTabCtl->GetDPI(), 96);
        m_List.MoveWindow(margin, margin, max(0, cx - 2 * margin), max(0, cy - 2 * margin));
        m_List.SizeColumns();
    }
}

/////////////////////////////////////////////////////////////////////////////
// CMainDlg dialog

BEGIN_MESSAGE_MAP(CMainDlg, CSftTabsDialog)
    ON_CONTROL_RANGE(CBN_SELCHANGE, IDC_STYLE, IDC_EFFECT, OnOption)
    ON_CONTROL_RANGE(BN_CLICKED, IDC_CLOSEBUTTONS, IDC_THEMES, OnOption)
    ON_BN_CLICKED(IDC_ADDTAB, OnAddTab)
    ON_BN_CLICKED(IDC_CLOSETAB, OnCloseTab)
    ON_BN_CLICKED(IDC_SHOWALL, OnShowAll)
    ON_SFTTABSN_SWITCHED(IDC_TAB, OnTabSwitched)
    ON_SFTTABSN_LBUTTONDOWN_IMAGE2(IDC_TAB, OnTabCloseButton)
    ON_SFTTABSN_LBUTTONDBLCLK_IMAGE2(IDC_TAB, OnTabCloseButton)
    ON_SFTTABSN_CLOSEBUTTON(IDC_TAB, OnCloseTab)
    ON_SFTTABSN_MINIMIZEBUTTON(IDC_TAB, OnMinimizeButton)
    ON_SFTTABSN_RESTOREBUTTON(IDC_TAB, OnRestoreButton)
    ON_SFTTABSN_DRAGDROP(IDC_TAB, OnTabDropped)
    ON_SFTTABSN_DARKMODE_CHANGED(IDC_TAB, OnColorsChanged)
    ON_SFTTABSN_HIGHCONTRAST_CHANGED(IDC_TAB, OnColorsChanged)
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
    m_lpStyles = SftTabs_GetStyleTable();
}

void CMainDlg::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_TAB, m_Tab);
}

LRESULT CMainDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    LRESULT lResult = CSftTabsDialog::WindowProc(message, wParam, lParam);
    if (message == WM_SETTINGCHANGE && m_Tab.m_hWnd)
        ApplyDarkMode();                // the Dark mode option can differ from the Windows setting
    return lResult;
}

BOOL CMainDlg::OnInitDialog()
{
    static const int checked[] = {
        IDC_CLOSEBUTTONS, IDC_REORDER, IDC_TOOLTIPS, IDC_HOTTRACKING, IDC_FOCUSRECT, IDC_THEMES,
    };

    CSftTabsDialog::OnInitDialog();
    SetIcon(m_hIcon, TRUE);

    m_Tab.SetVersion(SFTTABS_7_0);
    m_Tab.SetImageScaling(SFTTABS_IMAGESCALING_STRETCH);
    m_Tab.SetAccessibleName(_T("Contoso, Ltd."));
    m_Tab.SetTabMenu();
    m_Tab.SetUIText(SFTTABS_UITEXT_RESTORE, _T("Ma&ximize or Restore"));
    m_Layout.Init(this, g_anchors, m_Tab.GetDPI());     // before there are pages, which the tab control sizes
    LoadIcons();
    for (int i = 0; i < PAGES; ++i)
        AddTab(&g_pages[i]);

    FillStyles();
    FillCombo(IDC_DARKMODE, g_modes, 3, SFTTABS_DARKMODE_AUTO);
    FillCombo(IDC_HIGHCONTRAST, g_modes, 3, SFTTABS_HIGHCONTRAST_AUTO);
    FillCombo(IDC_ROWS, g_rows, 5, 0);
    FillCombo(IDC_TABWIDTH, g_widths, 3, 0);
    FillCombo(IDC_PICTURES, g_pictures, 5, 1);
    FillCombo(IDC_SCROLLBUTTONS, g_scrollButtons, 5, 0);
    FillCombo(IDC_EFFECT, g_effects, 4, 0);
    for (int id : checked)
        CheckDlgButton(id, BST_CHECKED);
    ApplyOptions();

    SetDlgItemText(IDC_HELPTEXT,
        _T("Drag a tab to move it, and click its close button to hide it. Ctrl+Tab and Ctrl+Shift+Tab switch between the tabs from anywhere ")
        _T("in the dialog, and Alt with the underlined letter of a tab makes it current."));
    CenterWindow();
    InitializeTabControl(0, &m_Tab);    // shows the first tab and its page
    ShowCurrentTab();
    return TRUE;
}

void CMainDlg::OnOK()
{
    // the Enter key doesn't close the dialog
}

void CMainDlg::OnDestroy()
{
    CSftTabsDialog::OnDestroy();
    FreeIcons(m_hIcons);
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
    return 0;
}

/////////////////////////////////////////////////////////////////////////////
// Tabs

CTabPage* CMainDlg::GetPage(int index)
{
    return (CTabPage*) m_Tab.GetTabDialog(index);
}

// Loads the pictures for the monitor that shows the tab control.
void CMainDlg::LoadIcons()
{
    int size = MulDiv(16, m_Tab.GetDPI(), 96);
    for (int i = 0; i < PAGES; ++i)
        m_hIcons[i] = LoadStockIcon(g_pages[i].icon, size);
}

void CMainDlg::FreeIcons(HICON hIcons[PAGES])
{
    for (int i = 0; i < PAGES; ++i)
        if (hIcons[i])
            DestroyIcon(hIcons[i]);
}

int CMainDlg::AddTab(const PAGE* pPage)
{
    int index = m_Tab.AddTab(pPage->lpszLabel);
    m_Tab.SetToolTip(index, pPage->lpszToolTip);
    m_Tab.SetTabDialog(index, new CTabPage(pPage, this));   // deleted when the dialog is destroyed
    return index;
}

void CMainDlg::SetHidden(int index, BOOL fHidden)
{
    SFTTABS_TAB Tab;
    m_Tab.GetTabInfo(index, &Tab);
    Tab.fHidden = fHidden;
    m_Tab.SetTabInfo(index, &Tab);
}

// A closed tab is only hidden, so it can be shown again. Another tab is made current first, which shows its page.
void CMainDlg::CloseTab(int index)
{
    if (index < 0 || m_Tab.GetVisibleCount() <= 1)
        return;
    if (index == m_Tab.GetCurrentTab()) {
        m_Tab.SwitchTab(TRUE);
        if (index == m_Tab.GetCurrentTab())
            m_Tab.SwitchTab(FALSE);     // there is no next tab
        if (index == m_Tab.GetCurrentTab())
            return;                     // no other tab can be made current
    }
    SetHidden(index, TRUE);
    ShowCurrentTab();
}

void CMainDlg::ShowCurrentTab()
{
    CString strText = _T("Current tab: (none)");
    int current = m_Tab.GetCurrentTab();

    if (current >= 0)
        strText.Format(_T("Current tab: %s (tab %d of %d, %d shown)"), GetPage(current)->m_pPage->lpszLabel + 1, current + 1,
            m_Tab.GetCount(), m_Tab.GetVisibleCount());
    SetDlgItemText(IDC_CURRENT, strText);
    GetDlgItem(IDC_CLOSETAB)->EnableWindow(m_Tab.GetVisibleCount() > 1);
    GetDlgItem(IDC_SHOWALL)->EnableWindow(m_Tab.GetVisibleCount() < m_Tab.GetCount());
}

/////////////////////////////////////////////////////////////////////////////
// Options

BOOL CMainDlg::IsChecked(int id)
{
    return IsDlgButtonChecked(id) == BST_CHECKED;
}

int CMainDlg::GetChoice(int id)
{
    return max(0, ((CComboBox*) GetDlgItem(id))->GetCurSel());
}

void CMainDlg::FillCombo(int id, LPCTSTR* lpszItems, int count, int sel)
{
    CComboBox* pCombo = (CComboBox*) GetDlgItem(id);
    for (int i = 0; i < count; ++i)
        pCombo->AddString(lpszItems[i]);
    pCombo->SetCurSel(sel);
}

// Lists the styles that have room for pages. The wizard style never shows its tabs.
void CMainDlg::FillStyles()
{
    CComboBox* pCombo = (CComboBox*) GetDlgItem(IDC_STYLE);

    for (int i = 0; i <= SFTTABSSTYLE_LASTSTYLE; ++i) {
        if (!m_lpStyles[i].fAvailable || !(m_lpStyles[i].style & SFTTABSSTYLE_CLIENTAREA) || i == SFTTABSSTYLE_WIZARD ||
                strstr(m_lpStyles[i].lpszDesc, "discontinued"))
            continue;
        int item = pCombo->AddString(CString(m_lpStyles[i].lpszDesc));
        pCombo->SetItemData(item, i);
        if (i == SFTTABSSTYLE_MODERN_II)
            pCombo->SetCurSel(item);
    }
    pCombo->SetDroppedWidth(MulDiv(270, m_Tab.GetDPI(), 96));
}

// Applies the options that are saved with each tab.
void CMainDlg::UpdateTabs()
{
    static const WORD locations[] = {
        SFTTABS_GRAPH_NONE, SFTTABS_GRAPH_LEFT, SFTTABS_GRAPH_RIGHT, SFTTABS_GRAPH_TOP, SFTTABS_GRAPH_BOTTOM,
    };
    int style = m_lpStyles[((CComboBox*) GetDlgItem(IDC_STYLE))->GetItemData(GetChoice(IDC_STYLE))].style;
    BOOL fMultiline = IsChecked(IDC_MULTILINE) && (style & SFTTABSSTYLE_MULTILINE);
    BOOL fDark = m_Tab.IsDarkModeActive();
    COLORREF back = fDark ? SFTDARKMODE_BG_COLOR : RGB(255, 255, 255);

    m_Tab.SetRedraw(FALSE);
    for (int i = 0; i < m_Tab.GetCount(); ++i) {
        const PAGE* pPage = GetPage(i)->m_pPage;
        int picture = GetChoice(IDC_PICTURES);
        SFTTABS_TAB Tab;

        m_Tab.SetTabLabel(i, fMultiline ? pPage->lpszMultiline : pPage->lpszLabel);
        m_Tab.GetTabInfo(i, &Tab);
        Tab.fEnabled = !(IsChecked(IDC_DISABLED) && pPage->icon == SIID_DOCASSOC);
        Tab.fHasCloseButton = (short) IsChecked(IDC_CLOSEBUTTONS);
        Tab.graph.location = locations[picture];
        if (picture)
            Sft_SetPictureIcon_16x16(&Tab.TabPicture, m_hIcons[pPage - g_pages]);
        else
            Sft_ClearPicture(&Tab.TabPicture);
        if (IsChecked(IDC_COLORS)) {
            Tab.colorBg = Mix(pPage->color, back, fDark ? 35 : 25);
            Tab.colorBgSel = Mix(pPage->color, back, fDark ? 60 : 50);
            Tab.colorFg = Tab.colorFgSel = Tab.colorFlybyFg = fDark ? RGB(255, 255, 255) : RGB(0, 0, 0);
        } else
            Tab.colorBg = Tab.colorBgSel = Tab.colorFg = Tab.colorFgSel = Tab.colorFlybyFg = SFTTABS_NOCOLOR;
        m_Tab.SetTabInfo(i, &Tab);
    }
    m_Tab.SetRedraw(TRUE);
    m_Tab.Invalidate();
}

// The dialog and the pages use the tab control's dark mode setting.
void CMainDlg::ApplyDarkMode()
{
    SftDarkMode_SetActive(m_Tab.IsDarkModeActive());
    SftDarkMode_ApplyToDialog(m_hWnd);
    for (int i = 0; i < m_Tab.GetCount(); ++i)
        if (GetPage(i)->m_hWnd)
            GetPage(i)->ApplyDarkMode();
    UpdateTabs();
}

// Not every style supports every option, so the combinations a style doesn't support are left out.
void CMainDlg::ApplyOptions()
{
    int style = (int) ((CComboBox*) GetDlgItem(IDC_STYLE))->GetItemData(GetChoice(IDC_STYLE));
    DWORD flags = m_lpStyles[style].style;
    BOOL fDual = (m_lpStyles[style].styleEx & SFTTABSSTYLE_EX_DUAL) != 0;
    int rows = GetChoice(IDC_ROWS);
    int width = GetChoice(IDC_TABWIDTH);
    int buttons = GetChoice(IDC_SCROLLBUTTONS);
    int effect = GetChoice(IDC_EFFECT);
    SFTTABS_CONTROL Ctl;

    m_Tab.GetControlInfo(&Ctl);
    Ctl.style = style;
    Ctl.nRows = max(1, min(rows, 3));
    if (fDual)
        Ctl.nRows = (flags & SFTTABSSTYLE_MULTIROW) ? max(2, Ctl.nRows) : 2;    // tabs on both sides
    else if (!(flags & SFTTABSSTYLE_MULTIROW))
        Ctl.nRows = 1;
    Ctl.layoutMode = SFTTABS_LAYOUT_DISTRIBUTE;
    if (rows == 4 && !fDual && (flags & SFTTABSSTYLE_MULTIROW)) {
        Ctl.nRows = 1;
        Ctl.layoutMode = SFTTABS_LAYOUT_AUTOFLOW;
    }
    Ctl.fFixed = width == 1;
    Ctl.nRowTabs = 0;
    Ctl.fFillComplete = width == 2;
    Ctl.fScrollable = rows == 0 && Ctl.nRows == 1 && !Ctl.fFillComplete && (flags & SFTTABSSTYLE_SCROLLABLE);
    Ctl.fHideScrollButtons = Ctl.fScrollable && buttons == 4;
    Ctl.fCondScrollButtons = (short) (Ctl.fScrollable && buttons != 4);
    Ctl.buttonStyle = g_scrollButtonStyles[buttons];
    Ctl.fClientArea = TRUE;
    Ctl.fDialog = TRUE;
    Ctl.fEllipse = TRUE;
    Ctl.fNoTruncatePattern = TRUE;
    Ctl.fUseExactRegion = TRUE;
    Ctl.fMultiline = IsChecked(IDC_MULTILINE) && (flags & SFTTABSSTYLE_MULTILINE);
    Ctl.fReorder = IsChecked(IDC_REORDER);
    Ctl.fToolTips = (short) IsChecked(IDC_TOOLTIPS);
    Ctl.fFlyby = (short) IsChecked(IDC_HOTTRACKING);
    Ctl.fBoldFont = IsChecked(IDC_BOLD);
    Ctl.fShowFocusRectangle = IsChecked(IDC_FOCUSRECT);
    Ctl.fAlwaysShowAccel = (short) IsChecked(IDC_UNDERLINES);
    Ctl.fAllowThemes = (short) IsChecked(IDC_THEMES);
    Ctl.fMinimizeButton = Ctl.fRestoreButton = Ctl.fClosable = (short) IsChecked(IDC_WINDOWBUTTONS);
    Ctl.fSendWMCLOSE = FALSE;           // the Close button only sends its notification
    Ctl.defaultAnimationStyleShow = g_effectStyles[effect];
    Ctl.defaultAnimationTimeShow = effect ? 200 : 0;
    Ctl.nDarkMode = GetChoice(IDC_DARKMODE);
    Ctl.nHighContrastMode = GetChoice(IDC_HIGHCONTRAST);
    _tcscpy_s(Ctl.szLeftToolTip, _T("Scroll left"));
    _tcscpy_s(Ctl.szRightToolTip, _T("Scroll right"));
    _tcscpy_s(Ctl.szMinimizeToolTip, _T("Minimize"));
    _tcscpy_s(Ctl.szRestoreToolTip, _T("Restore"));
    _tcscpy_s(Ctl.szCloseToolTip, _T("Close the current tab"));
    if (!m_Tab.SetControlInfo(&Ctl))
        AfxMessageBox(_T("The tab control doesn't support this combination of options."), MB_OK | MB_ICONEXCLAMATION);

    ApplyDarkMode();
}

void CMainDlg::OnOption(UINT id)
{
    ApplyOptions();
}

void CMainDlg::OnAddTab()
{
    int index = AddTab(&g_pages[PAGE_NOTES]);
    UpdateTabs();
    m_Tab.SetCurrentTab(index);
}

void CMainDlg::OnCloseTab()
{
    CloseTab(m_Tab.GetCurrentTab());
}

void CMainDlg::OnShowAll()
{
    for (int i = 0; i < m_Tab.GetCount(); ++i)
        SetHidden(i, FALSE);
    ShowCurrentTab();
}

/////////////////////////////////////////////////////////////////////////////
// Notifications of the tab control. The base class hides and shows the pages.

void CMainDlg::OnTabSwitched()
{
    ShowCurrentTab();
}

void CMainDlg::OnTabCloseButton()
{
    CloseTab(m_Tab.GetNextTab());
    m_Tab.SendMessage(WM_CANCELMODE);   // the click doesn't switch to another tab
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
    if (dragInfo.targetAllowed) {
        m_Tab.MoveTab(dragInfo.reorderTab, dragInfo.targetTab);
        ShowCurrentTab();
    }
}

void CMainDlg::OnColorsChanged()
{
    ApplyDarkMode();
}

void CMainDlg::OnTabDpiChanged()
{
    HICON hIcons[PAGES];
    memcpy(hIcons, m_hIcons, sizeof(hIcons));
    LoadIcons();
    UpdateTabs();
    FreeIcons(hIcons);
}
