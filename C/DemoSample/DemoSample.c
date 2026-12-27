/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/
/* SftTabs/DLL 7.0 sample. Guide: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0.txt, API reference: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0-reference.txt - see AGENTS.md. */

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <shlobj.h>

#include "SftTb.h"                      /* SftTabs/DLL Header File */

#define SFTDARKMODE_IMPLEMENTATION
#include "SftDarkMode.h"                /* Dark mode support */

#include "resource.h"                   // application resources

#define WM_APP_LAYOUT   (WM_APP + 1)

HINSTANCE g_hInst;                      // App Instance Handle

/**********************************************************************/
/*                               Data                                 */
/**********************************************************************/

#define ROWS    9

// One tab and its page. The columns of a row are separated by tab characters.
typedef struct tagPage {
    LPCTSTR lpszLabel;
    LPCTSTR lpszMultiline;              // the label in two lines
    LPCTSTR lpszToolTip;
    SHSTOCKICONID icon;
    COLORREF color;
    LPCTSTR lpszColumns;
    LPCTSTR lpszRows[ROWS];
} PAGE, * LPPAGE;

static const PAGE g_pages[] = {
    { TEXT("&General"), TEXT("&General\r\nInformation"), TEXT("Address and terms"), SIID_INFO, RGB(40, 130, 220),
        TEXT("Field\tValue"), {
        TEXT("Customer\tContoso, Ltd."),
        TEXT("Customer number\tC-10418"),
        TEXT("Industry\tOffice furniture"),
        TEXT("Address\t4567 Main Street, Buffalo, NY 14203"),
        TEXT("Phone\t(716) 555-0136"),
        TEXT("Payment terms\t30 days net"),
        TEXT("Credit limit\t$50,000"),
        TEXT("Sales representative\tAnna Berg"), } },
    { TEXT("&Contacts"), TEXT("&Contacts\r\nand Roles"), TEXT("People at Contoso"), SIID_USERS, RGB(50, 150, 70),
        TEXT("Name\tTitle\tPhone"), {
        TEXT("Joan Keller\tPurchasing Manager\t(716) 555-0137"),
        TEXT("Omar Haddad\tAccounts Payable\t(716) 555-0141"),
        TEXT("Priya Nair\tWarehouse Supervisor\t(716) 555-0150"),
        TEXT("Tom Becker\tFacilities\t(716) 555-0162"), } },
    { TEXT("&Orders"), TEXT("Open\r\n&Orders"), TEXT("Orders that are not complete"), SIID_AUTOLIST, RGB(215, 140, 30),
        TEXT("Order\tProduct\tStatus\tAmount"), {
        TEXT("SO-20931\tOffice chairs (24)\tShipped\t$4,776.00"),
        TEXT("SO-20945\tStanding desks (8)\tPacking\t$5,112.00"),
        TEXT("SO-20952\tFiling cabinets (6)\tWaiting for stock\t$1,494.00"),
        TEXT("SO-20960\tDesk lamps (40)\tConfirmed\t$1,396.00"),
        TEXT("SO-20977\tMeeting table\tConfirmed\t$1,890.00"), } },
    { TEXT("&Invoices"), TEXT("Unpaid\r\n&Invoices"), TEXT("Invoices and payments"), SIID_DOCASSOC, RGB(200, 65, 65),
        TEXT("Invoice\tOrder\tStatus\tAmount"), {
        TEXT("INV-7714\tSO-20868\tPaid\t$2,310.00"),
        TEXT("INV-7729\tSO-20890\tPaid\t$918.00"),
        TEXT("INV-7741\tSO-20903\tOverdue\t$3,205.00"),
        TEXT("INV-7755\tSO-20931\tOpen\t$4,776.00"), } },
    { TEXT("&Shipping"), TEXT("&Shipping\r\nAddresses"), TEXT("Addresses and carriers"), SIID_WORLD, RGB(20, 150, 160),
        TEXT("Location\tAddress\tCarrier"), {
        TEXT("Headquarters\t4567 Main Street, Buffalo, NY\tTailspin Freight"),
        TEXT("Warehouse East\t12 Dock Road, Albany, NY\tTailspin Freight"),
        TEXT("Warehouse West\t800 Harbor Drive, Tacoma, WA\tWingtip Express"),
        TEXT("Showroom\t31 Market Square, Boston, MA\tWingtip Express"), } },
    { TEXT("&Notes"), TEXT("&Notes and\r\nReminders"), TEXT("Notes about this customer"), SIID_RENAME, RGB(150, 90, 190),
        TEXT("Author\tNote"), {
        TEXT("Anna Berg\tPrefers deliveries before 10 a.m."),
        TEXT("Marco Silva\tAsked for a quote for 30 more standing desks"),
        TEXT("Li Wei\tThe loading dock takes trucks up to 26 feet"),
        TEXT("Anna Berg\tRenew the volume discount in March"), } },
    { TEXT("&Documents"), TEXT("Shared\r\n&Documents"), TEXT("Files shared with this customer"), SIID_FOLDER, RGB(190, 160, 30),
        TEXT("File\tType\tSize"), {
        TEXT("Supply agreement\tPDF document\t212 KB"),
        TEXT("Floor plan Buffalo\tDrawing\t1,840 KB"),
        TEXT("Price list\tSpreadsheet\t97 KB"),
        TEXT("Furniture catalog\tPDF document\t12,410 KB"),
        TEXT("Credit application\tPDF document\t88 KB"), } },
    { TEXT("&History"), TEXT("Change\r\n&History"), TEXT("Who changed this customer"), SIID_SLOWFILE, RGB(110, 120, 135),
        TEXT("User\tChange"), {
        TEXT("Anna Berg\tCredit limit raised to $50,000"),
        TEXT("Marco Silva\tContact Priya Nair added"),
        TEXT("Li Wei\tShipping address Showroom added"),
        TEXT("Marco Silva\tPayment terms changed to 30 days net"),
        TEXT("Anna Berg\tCustomer created"), } },
};
#define PAGES       ((int) (sizeof(g_pages) / sizeof(g_pages[0])))
#define PAGE_NOTES  5                   // shown by tabs added with the Add Tab button

static LPSFTTABS_STYLETABLEA g_lpStyles;    // all tab styles

static const PAGE* GetPage(HWND hwndTab, int index)
{
    SFTTABS_TAB Tab;
    SftTabs_GetTabInfo(hwndTab, index, &Tab);
    return &g_pages[Tab.userData];
}

/**********************************************************************/
/*                              Pictures                              */
/**********************************************************************/

static HICON g_hIcons[PAGES];

// Windows' own icons are available in every size, so they are sharp at any DPI.
static HICON LoadStockIcon(SHSTOCKICONID id, int size)
{
    SHSTOCKICONINFO info;
    HICON hIcon = NULL;

    memset(&info, 0, sizeof(info));
    info.cbSize = sizeof(info);
    if (SUCCEEDED(SHGetStockIconInfo(id, SHGSI_ICONLOCATION, &info)))
        SHDefExtractIconW(info.szPath, info.iIcon, 0, &hIcon, NULL, (UINT) size);
    return hIcon;
}

// Loads the pictures for the monitor that shows the tab control.
static void LoadIcons(HWND hwndTab)
{
    int size = MulDiv(16, SftTabs_GetDPI(hwndTab), 96);
    int i;
    for (i = 0; i < PAGES; ++i)
        g_hIcons[i] = LoadStockIcon(g_pages[i].icon, size);
}

static void FreeIcons(HICON hIcons[PAGES])
{
    int i;
    for (i = 0; i < PAGES; ++i)
        if (hIcons[i])
            DestroyIcon(hIcons[i]);
}

/**********************************************************************/
/*                               Pages                                */
/**********************************************************************/

// The list view's dark header keeps its dark text, so the text color is set when the header is drawn.
static LRESULT CALLBACK ListViewProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR id, DWORD_PTR data)
{
    if (msg == WM_NOTIFY && ((LPNMHDR) lParam)->code == NM_CUSTOMDRAW && SftDarkMode_IsActive()) {
        LPNMCUSTOMDRAW lpDraw = (LPNMCUSTOMDRAW) lParam;
        if (lpDraw->dwDrawStage == CDDS_PREPAINT)
            return CDRF_NOTIFYITEMDRAW;
        if (lpDraw->dwDrawStage == CDDS_ITEMPREPAINT) {
            SetTextColor(lpDraw->hdc, SFTDARKMODE_TEXT_COLOR);
            return CDRF_DODEFAULT;
        }
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

static void SizeListColumns(HWND hwndList)
{
    int i;
    for (i = 0; i < Header_GetItemCount(ListView_GetHeader(hwndList)); ++i)
        ListView_SetColumnWidth(hwndList, i, LVSCW_AUTOSIZE_USEHEADER);
}

static void ApplyListColors(HWND hwndList)
{
    BOOL fDark = SftDarkMode_IsActive();
    COLORREF back = fDark ? SFTDARKMODE_BG_COLOR : GetSysColor(COLOR_WINDOW);
    COLORREF text = fDark ? SFTDARKMODE_TEXT_COLOR : GetSysColor(COLOR_WINDOWTEXT);
    ListView_SetBkColor(hwndList, back);
    ListView_SetTextBkColor(hwndList, back);
    ListView_SetTextColor(hwndList, text);
    SetWindowTheme(ListView_GetHeader(hwndList), fDark ? L"DarkMode_ItemsView" : NULL, NULL);
    SizeListColumns(hwndList);          // the margins of the texts depend on the theme
    InvalidateRect(hwndList, NULL, TRUE);
}

// Copies the next column of a row and returns what follows it.
static LPCTSTR NextColumn(LPCTSTR lpszRow, LPTSTR lpszText, int cchMax)
{
    int i = 0;
    while (*lpszRow && *lpszRow != TEXT('\t')) {
        if (i < cchMax - 1)
            lpszText[i++] = *lpszRow;
        ++lpszRow;
    }
    lpszText[i] = 0;
    return *lpszRow ? lpszRow + 1 : lpszRow;
}

static void FillList(HWND hwndList, const PAGE* lpPage)
{
    TCHAR szText[100];
    LPCTSTR lpszRow = lpPage->lpszColumns;
    LVCOLUMN col;
    LVITEM item;
    int columns = 0;

    memset(&col, 0, sizeof(col));
    col.mask = LVCF_TEXT;
    col.pszText = szText;
    while (*lpszRow) {
        lpszRow = NextColumn(lpszRow, szText, 100);
        ListView_InsertColumn(hwndList, columns++, &col);
    }

    memset(&item, 0, sizeof(item));
    item.mask = LVIF_TEXT;
    item.pszText = szText;
    for (item.iItem = 0; item.iItem < ROWS && lpPage->lpszRows[item.iItem]; ++item.iItem) {
        lpszRow = lpPage->lpszRows[item.iItem];
        for (item.iSubItem = 0; item.iSubItem < columns; ++item.iSubItem) {
            lpszRow = NextColumn(lpszRow, szText, 100);
            if (item.iSubItem == 0)
                ListView_InsertItem(hwndList, &item);
            else
                ListView_SetItem(hwndList, &item);
        }
    }
}

INT_PTR CALLBACK PageDialogProc(HWND hwndDlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    HWND hwndList = GetDlgItem(hwndDlg, IDC_LIST);
    LRESULT lResult;

    switch (msg) {
    case WM_INITDIALOG: {
        HWND hwndTab = (HWND) lParam;
        SetWindowLongPtr(hwndDlg, DWLP_USER, (LONG_PTR) hwndTab);
        SetWindowSubclass(hwndList, ListViewProc, 0, 0);
        ListView_SetExtendedListViewStyle(hwndList, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
        FillList(hwndList, GetPage(hwndTab, SftTabs_GetCurrentTab(hwndTab)));
        SftDarkMode_ApplyToDialog(hwndDlg);
        ApplyListColors(hwndList);
        SftTabs_SetPageActive(hwndDlg, hwndTab, NULL);
        return FALSE;                   // the input focus stays where it is
     }

    case WM_SIZE: {
        HWND hwndTab = (HWND) GetWindowLongPtr(hwndDlg, DWLP_USER);
        int margin;
        if (!hwndTab)
            return TRUE;                // still being created
        margin = MulDiv(8, SftTabs_GetDPI(hwndTab), 96);
        MoveWindow(hwndList, margin, margin, max(0, LOWORD(lParam) - 2 * margin), max(0, HIWORD(lParam) - 2 * margin), TRUE);
        SizeListColumns(hwndList);
        return TRUE;
     }
    }

    if (SftTabs_HandleDialogMessage(hwndDlg, msg, wParam, lParam))
        return TRUE;
    if (SftTabs_TransparentControls(hwndDlg, NULL, &msg, &wParam, &lParam, &lResult, 0, 0))
        return (INT_PTR) lResult;

    {
        INT_PTR dmResult;
        BOOL fHandled = SftDarkMode_HandleDialogMessage(hwndDlg, msg, wParam, lParam, &dmResult);
        if (msg == WM_SETTINGCHANGE)
            ApplyListColors(hwndList);
        if (fHandled)
            return dmResult;
    }
    return FALSE;
}

// SftTabs/DLL calls this function to show or hide the page of a tab. A page is created when its tab is current for the first time.
HWND CALLBACK Page_Callback(BOOL fCreate, HWND hwndOwner, HWND hwndPage, HWND hwndTab)
{
    if (fCreate) {
        if (hwndPage)
            return NULL;                // the page exists and is shown again
        return CreateDialogParam(g_hInst, MAKEINTRESOURCE(IDD_PAGE), hwndOwner, PageDialogProc, (LPARAM) hwndTab);
    }
    if (hwndOwner)
        return hwndPage;                // another tab is current now, the page is kept
    DestroyWindow(hwndPage);            // the tab control is about to be destroyed
    return NULL;
}

/**********************************************************************/
/*                               Tabs                                 */
/**********************************************************************/

static BOOL IsChecked(HWND hwndDlg, int id)
{
    return IsDlgButtonChecked(hwndDlg, id) == BST_CHECKED;
}

static int GetChoice(HWND hwndDlg, int id)
{
    return max(0, ComboBox_GetCurSel(GetDlgItem(hwndDlg, id)));
}

// Mixes a color with the background, so the text on it stays readable in light and dark mode.
static COLORREF Mix(COLORREF color, COLORREF back, int percent)
{
    return RGB((GetRValue(color) * percent + GetRValue(back) * (100 - percent)) / 100,
        (GetGValue(color) * percent + GetGValue(back) * (100 - percent)) / 100,
        (GetBValue(color) * percent + GetBValue(back) * (100 - percent)) / 100);
}

static void ShowCurrentTab(HWND hwndDlg)
{
    HWND hwndTab = GetDlgItem(hwndDlg, IDC_TAB);
    TCHAR szText[200];
    int current = SftTabs_GetCurrentTab(hwndTab);

    if (current >= 0)
        wsprintf(szText, TEXT("Current tab: %s (tab %d of %d, %d shown)"), GetPage(hwndTab, current)->lpszLabel + 1, current + 1,
            SftTabs_GetCount(hwndTab), SftTabs_GetVisibleCount(hwndTab));
    else
        lstrcpy(szText, TEXT("Current tab: (none)"));
    SetDlgItemText(hwndDlg, IDC_CURRENT, szText);
    EnableWindow(GetDlgItem(hwndDlg, IDC_CLOSETAB), SftTabs_GetVisibleCount(hwndTab) > 1);
    EnableWindow(GetDlgItem(hwndDlg, IDC_SHOWALL), SftTabs_GetVisibleCount(hwndTab) < SftTabs_GetCount(hwndTab));
}

// Applies the options that are saved with each tab.
static void UpdateTabs(HWND hwndDlg)
{
    static const WORD locations[] = {
        SFTTABS_GRAPH_NONE, SFTTABS_GRAPH_LEFT, SFTTABS_GRAPH_RIGHT, SFTTABS_GRAPH_TOP, SFTTABS_GRAPH_BOTTOM,
    };
    HWND hwndTab = GetDlgItem(hwndDlg, IDC_TAB);
    int style = g_lpStyles[ComboBox_GetItemData(GetDlgItem(hwndDlg, IDC_STYLE), GetChoice(hwndDlg, IDC_STYLE))].style;
    BOOL fMultiline = IsChecked(hwndDlg, IDC_MULTILINE) && (style & SFTTABSSTYLE_MULTILINE);
    BOOL fDark = SftTabs_IsDarkModeActive(hwndTab);
    COLORREF back = fDark ? SFTDARKMODE_BG_COLOR : RGB(255, 255, 255);
    int i;

    SendMessage(hwndTab, WM_SETREDRAW, FALSE, 0);
    for (i = 0; i < SftTabs_GetCount(hwndTab); ++i) {
        const PAGE* lpPage = GetPage(hwndTab, i);
        int picture = GetChoice(hwndDlg, IDC_PICTURES);
        SFTTABS_TAB Tab;

        SftTabs_SetTabLabel(hwndTab, i, fMultiline ? lpPage->lpszMultiline : lpPage->lpszLabel);
        SftTabs_GetTabInfo(hwndTab, i, &Tab);
        Tab.fEnabled = !(IsChecked(hwndDlg, IDC_DISABLED) && lpPage->icon == SIID_DOCASSOC);
        Tab.fHasCloseButton = (short) IsChecked(hwndDlg, IDC_CLOSEBUTTONS);
        Tab.graph.location = locations[picture];
        if (picture)
            Sft_SetPictureIcon_16x16(&Tab.TabPicture, g_hIcons[lpPage - g_pages]);
        else
            Sft_ClearPicture(&Tab.TabPicture);
        if (IsChecked(hwndDlg, IDC_COLORS)) {
            Tab.colorBg = Mix(lpPage->color, back, fDark ? 35 : 25);
            Tab.colorBgSel = Mix(lpPage->color, back, fDark ? 60 : 50);
            Tab.colorFg = Tab.colorFgSel = Tab.colorFlybyFg = fDark ? RGB(255, 255, 255) : RGB(0, 0, 0);
        } else
            Tab.colorBg = Tab.colorBgSel = Tab.colorFg = Tab.colorFgSel = Tab.colorFlybyFg = SFTTABS_NOCOLOR;
        SftTabs_SetTabInfo(hwndTab, i, &Tab);
    }
    SendMessage(hwndTab, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(hwndTab, NULL, TRUE);
}

static int AddTab(HWND hwndTab, int page)
{
    int index = SftTabs_AddTab(hwndTab, g_pages[page].lpszLabel);
    SFTTABS_TAB Tab;

    SftTabs_SetToolTip(hwndTab, index, g_pages[page].lpszToolTip);
    SftTabs_GetTabInfo(hwndTab, index, &Tab);
    Tab.userData = (SFTTABS_DWORD_PTR) page;
    Tab.lpTabData = (SFTTABS_DWORD_PTR) Page_Callback;
    SftTabs_SetTabInfo(hwndTab, index, &Tab);
    return index;
}

static void SetHidden(HWND hwndTab, int index, BOOL fHidden)
{
    SFTTABS_TAB Tab;
    SftTabs_GetTabInfo(hwndTab, index, &Tab);
    Tab.fHidden = fHidden;
    SftTabs_SetTabInfo(hwndTab, index, &Tab);
}

// A closed tab is only hidden, so it can be shown again. Another tab is made current first, which shows its page.
static void CloseTab(HWND hwndDlg, int index)
{
    HWND hwndTab = GetDlgItem(hwndDlg, IDC_TAB);

    if (index < 0 || SftTabs_GetVisibleCount(hwndTab) <= 1)
        return;
    if (index == SftTabs_GetCurrentTab(hwndTab)) {
        SftTabs_SwitchTab(hwndTab, TRUE);
        if (index == SftTabs_GetCurrentTab(hwndTab))
            SftTabs_SwitchTab(hwndTab, FALSE);      // there is no next tab
        if (index == SftTabs_GetCurrentTab(hwndTab))
            return;                     // no other tab can be made current
    }
    SetHidden(hwndTab, index, TRUE);
    ShowCurrentTab(hwndDlg);
}

static void ShowAllTabs(HWND hwndDlg)
{
    HWND hwndTab = GetDlgItem(hwndDlg, IDC_TAB);
    int i;

    for (i = 0; i < SftTabs_GetCount(hwndTab); ++i)
        SetHidden(hwndTab, i, FALSE);
    ShowCurrentTab(hwndDlg);
}

/**********************************************************************/
/*                             Options                                */
/**********************************************************************/

static LPCTSTR g_modes[] = { TEXT("Off"), TEXT("On"), TEXT("Auto") };
static LPCTSTR g_rows[] = { TEXT("One row, scrolling"), TEXT("One row"), TEXT("Two rows"), TEXT("Three rows"), TEXT("As many as needed") };
static LPCTSTR g_widths[] = { TEXT("Fits the text"), TEXT("Same for all tabs"), TEXT("Fills the row") };
static LPCTSTR g_pictures[] = { TEXT("None"), TEXT("Left"), TEXT("Right"), TEXT("Above the text"), TEXT("Below the text") };
static LPCTSTR g_scrollButtons[] = { TEXT("Windows theme, scroll bar"), TEXT("Windows theme, button"), TEXT("Flat"), TEXT("Standard"), TEXT("Hidden") };
static const short g_scrollButtonStyles[] = {
    BMBUTTONSTYLE_THEME_SCROLL, BMBUTTONSTYLE_THEME_BUTTON, BMBUTTONSTYLE_HOVER_BUTTON, BMBUTTONSTYLE_95_2, BMBUTTONSTYLE_THEME_SCROLL,
};
static LPCTSTR g_effects[] = { TEXT("None"), TEXT("Roll"), TEXT("Slide"), TEXT("Expand") };
static const DWORD g_effectStyles[] = { 0, SFTTABS_ROLL_FROM_TOP, SFTTABS_SLIDE_FROM_LEFT, SFTTABS_EXPAND_CENTER };

static void FillCombo(HWND hwndDlg, int id, LPCTSTR* lpszItems, int count, int sel)
{
    HWND hwndCombo = GetDlgItem(hwndDlg, id);
    int i;
    for (i = 0; i < count; ++i)
        ComboBox_AddString(hwndCombo, lpszItems[i]);
    ComboBox_SetCurSel(hwndCombo, sel);
}

// Lists the styles that have room for pages. The wizard style never shows its tabs.
static void FillStyles(HWND hwndDlg)
{
    HWND hwndCombo = GetDlgItem(hwndDlg, IDC_STYLE);
    int i;

    for (i = 0; i <= SFTTABSSTYLE_LASTSTYLE; ++i) {
        if (!g_lpStyles[i].fAvailable || !(g_lpStyles[i].style & SFTTABSSTYLE_CLIENTAREA) || i == SFTTABSSTYLE_WIZARD ||
                strstr(g_lpStyles[i].lpszDesc, "discontinued"))
            continue;
        ComboBox_SetItemData(hwndCombo, (int) SendMessageA(hwndCombo, CB_ADDSTRING, 0, (LPARAM) g_lpStyles[i].lpszDesc), i);
        if (i == SFTTABSSTYLE_MODERN_II)
            ComboBox_SetCurSel(hwndCombo, ComboBox_GetCount(hwndCombo) - 1);
    }
    SendMessage(hwndCombo, CB_SETDROPPEDWIDTH, (WPARAM) MulDiv(270, SftTabs_GetDPI(GetDlgItem(hwndDlg, IDC_TAB)), 96), 0);
}

// The dialog and the pages use the tab control's dark mode setting.
static void ApplyDarkMode(HWND hwndDlg)
{
    HWND hwndTab = GetDlgItem(hwndDlg, IDC_TAB);
    int i;

    SftDarkMode_SetActive(SftTabs_IsDarkModeActive(hwndTab));
    SftDarkMode_ApplyToDialog(hwndDlg);
    for (i = 0; i < SftTabs_GetCount(hwndTab); ++i) {
        SFTTABS_TAB Tab;
        SftTabs_GetTabInfo(hwndTab, i, &Tab);
        if (Tab.hwndSubDlg) {
            SftDarkMode_ApplyToDialog(Tab.hwndSubDlg);
            ApplyListColors(GetDlgItem(Tab.hwndSubDlg, IDC_LIST));
        }
    }
    UpdateTabs(hwndDlg);
}

// Not every style supports every option, so the combinations a style doesn't support are left out.
static void ApplyOptions(HWND hwndDlg)
{
    HWND hwndTab = GetDlgItem(hwndDlg, IDC_TAB);
    int style = (int) ComboBox_GetItemData(GetDlgItem(hwndDlg, IDC_STYLE), GetChoice(hwndDlg, IDC_STYLE));
    DWORD flags = g_lpStyles[style].style;
    BOOL fDual = (g_lpStyles[style].styleEx & SFTTABSSTYLE_EX_DUAL) != 0;
    int rows = GetChoice(hwndDlg, IDC_ROWS);
    int width = GetChoice(hwndDlg, IDC_TABWIDTH);
    int buttons = GetChoice(hwndDlg, IDC_SCROLLBUTTONS);
    int effect = GetChoice(hwndDlg, IDC_EFFECT);
    BOOL fWindowButtons = IsChecked(hwndDlg, IDC_WINDOWBUTTONS);
    SFTTABS_CONTROL Ctl;

    SftTabs_GetControlInfo(hwndTab, &Ctl);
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
    Ctl.fMultiline = IsChecked(hwndDlg, IDC_MULTILINE) && (flags & SFTTABSSTYLE_MULTILINE);
    Ctl.fReorder = IsChecked(hwndDlg, IDC_REORDER);
    Ctl.fToolTips = (short) IsChecked(hwndDlg, IDC_TOOLTIPS);
    Ctl.fFlyby = (short) IsChecked(hwndDlg, IDC_HOTTRACKING);
    Ctl.fBoldFont = IsChecked(hwndDlg, IDC_BOLD);
    Ctl.fShowFocusRectangle = IsChecked(hwndDlg, IDC_FOCUSRECT);
    Ctl.fAlwaysShowAccel = (short) IsChecked(hwndDlg, IDC_UNDERLINES);
    Ctl.fAllowThemes = (short) IsChecked(hwndDlg, IDC_THEMES);
    Ctl.fMinimizeButton = Ctl.fRestoreButton = Ctl.fClosable = (short) fWindowButtons;
    Ctl.fSendWMCLOSE = FALSE;           // the Close button only sends its notification
    Ctl.defaultAnimationStyleShow = g_effectStyles[effect];
    Ctl.defaultAnimationTimeShow = effect ? 200 : 0;
    Ctl.nDarkMode = GetChoice(hwndDlg, IDC_DARKMODE);
    Ctl.nHighContrastMode = GetChoice(hwndDlg, IDC_HIGHCONTRAST);
    lstrcpy(Ctl.szLeftToolTip, TEXT("Scroll left"));
    lstrcpy(Ctl.szRightToolTip, TEXT("Scroll right"));
    lstrcpy(Ctl.szMinimizeToolTip, TEXT("Minimize"));
    lstrcpy(Ctl.szRestoreToolTip, TEXT("Restore"));
    lstrcpy(Ctl.szCloseToolTip, TEXT("Close the current tab"));
    if (!SftTabs_SetControlInfo(hwndTab, &Ctl))
        MessageBox(hwndDlg, TEXT("The tab control doesn't support this combination of options."), TEXT("Demo Sample"), MB_OK | MB_ICONEXCLAMATION);

    ApplyDarkMode(hwndDlg);
}

/**********************************************************************/
/*                          Initialization                            */
/**********************************************************************/

static void InitDialog(HWND hwndDlg)
{
    static const int checked[] = {
        IDC_CLOSEBUTTONS, IDC_REORDER, IDC_TOOLTIPS, IDC_HOTTRACKING, IDC_FOCUSRECT, IDC_THEMES,
    };
    HWND hwndTab = GetDlgItem(hwndDlg, IDC_TAB);
    int i;

    g_lpStyles = SftTabs_GetStyleTable();
    SftTabs_SetVersion(hwndTab, SFTTABS_7_0);
    SftTabs_SetImageScaling(hwndTab, SFTTABS_IMAGESCALING_STRETCH);
    SftTabs_SetAccessibleName(hwndTab, TEXT("Contoso, Ltd."));
    SftTabs_SetTabMenu(hwndTab, TRUE);
    SftTabs_SetUIText(hwndTab, SFTTABS_UITEXT_RESTORE, TEXT("Ma&ximize or Restore"));
    LoadIcons(hwndTab);
    for (i = 0; i < PAGES; ++i)
        AddTab(hwndTab, i);

    FillStyles(hwndDlg);
    FillCombo(hwndDlg, IDC_DARKMODE, g_modes, 3, SFTTABS_DARKMODE_AUTO);
    FillCombo(hwndDlg, IDC_HIGHCONTRAST, g_modes, 3, SFTTABS_HIGHCONTRAST_AUTO);
    FillCombo(hwndDlg, IDC_ROWS, g_rows, 5, 0);
    FillCombo(hwndDlg, IDC_TABWIDTH, g_widths, 3, 0);
    FillCombo(hwndDlg, IDC_PICTURES, g_pictures, 5, 1);
    FillCombo(hwndDlg, IDC_SCROLLBUTTONS, g_scrollButtons, 5, 0);
    FillCombo(hwndDlg, IDC_EFFECT, g_effects, 4, 0);
    for (i = 0; i < (int) (sizeof(checked) / sizeof(checked[0])); ++i)
        CheckDlgButton(hwndDlg, checked[i], BST_CHECKED);
    ApplyOptions(hwndDlg);
    SftTabs_SetCurrentTab(hwndTab, 0);

    SetDlgItemText(hwndDlg, IDC_HELPTEXT,
        TEXT("Drag a tab to move it, and click its close button to hide it. Ctrl+Tab and Ctrl+Shift+Tab switch between the tabs from anywhere ")
        TEXT("in the dialog, and Alt with the underlined letter of a tab makes it current."));
}

/**********************************************************************/
/*                              Layout                                */
/**********************************************************************/

// How far the edges of the controls move when the dialog grows, in percent of its additional width and height
static const struct { int id, left, top, right, bottom; } g_anchors[] = {
    { IDC_TAB, 0, 0, 100, 100 },
    { IDC_CURRENT, 0, 100, 100, 100 },
    { IDC_HELPTEXT, 0, 100, 100, 100 },
    { IDCANCEL, 100, 100, 100, 100 },
    { 0, 100, 0, 100, 0 },              // all others
};

static struct {
    int dpi;
    SIZE window, client;                // the dialog's initial size, which is also its smallest
    int count;
    struct { HWND hwnd; RECT rect; } controls[50];
} g_layout;

static int LayoutScale(HWND hwndDlg, int pixels)
{
    return MulDiv(pixels, SftTabs_GetDPI(GetDlgItem(hwndDlg, IDC_TAB)), g_layout.dpi);
}

// Remembers where the controls are. This is done before there are pages, which the tab control sizes.
static void InitLayout(HWND hwndDlg)
{
    HWND hwndChild;
    RECT rect;

    g_layout.dpi = SftTabs_GetDPI(GetDlgItem(hwndDlg, IDC_TAB));
    GetWindowRect(hwndDlg, &rect);
    g_layout.window.cx = rect.right - rect.left;
    g_layout.window.cy = rect.bottom - rect.top;
    GetClientRect(hwndDlg, &rect);
    g_layout.client.cx = rect.right;
    g_layout.client.cy = rect.bottom;
    for (hwndChild = GetWindow(hwndDlg, GW_CHILD); hwndChild && g_layout.count < 50; hwndChild = GetWindow(hwndChild, GW_HWNDNEXT)) {
        GetWindowRect(hwndChild, &rect);
        MapWindowPoints(HWND_DESKTOP, hwndDlg, (LPPOINT) &rect, 2);
        g_layout.controls[g_layout.count].hwnd = hwndChild;
        g_layout.controls[g_layout.count].rect = rect;
        ++g_layout.count;
    }
}

static void Layout(HWND hwndDlg)
{
    RECT client;
    int dx, dy, i, a;

    GetClientRect(hwndDlg, &client);
    if (g_layout.count == 0 || IsIconic(hwndDlg))
        return;
    dx = max(0, client.right - LayoutScale(hwndDlg, g_layout.client.cx));
    dy = max(0, client.bottom - LayoutScale(hwndDlg, g_layout.client.cy));

    for (i = 0; i < g_layout.count; ++i) {
        RECT rect = g_layout.controls[i].rect;
        for (a = 0; g_anchors[a].id && g_anchors[a].id != GetDlgCtrlID(g_layout.controls[i].hwnd); ++a)
            ;
        rect.left = LayoutScale(hwndDlg, rect.left) + dx * g_anchors[a].left / 100;
        rect.top = LayoutScale(hwndDlg, rect.top) + dy * g_anchors[a].top / 100;
        rect.right = LayoutScale(hwndDlg, rect.right) + dx * g_anchors[a].right / 100;
        rect.bottom = LayoutScale(hwndDlg, rect.bottom) + dy * g_anchors[a].bottom / 100;
        SetWindowPos(g_layout.controls[i].hwnd, NULL, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top,
            SWP_NOZORDER | SWP_NOACTIVATE);
    }
    RedrawWindow(hwndDlg, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
}

static void CenterWindow(HWND hwnd)
{
    MONITORINFO mi = { sizeof(mi) };
    RECT rc;

    GetWindowRect(hwnd, &rc);
    GetMonitorInfo(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST), &mi);
    SetWindowPos(hwnd, NULL, (mi.rcWork.left + mi.rcWork.right - (rc.right - rc.left)) / 2,
        (mi.rcWork.top + mi.rcWork.bottom - (rc.bottom - rc.top)) / 2, 0, 0, SWP_NOACTIVATE | SWP_NOSIZE | SWP_NOZORDER);
}

/**********************************************************************/
/*                        Tab Control Events                          */
/**********************************************************************/

static void OnTabNotify(HWND hwndDlg, HWND hwndTab, int code)
{
    switch (code) {
    case SFTTABSN_SWITCHING:            // about to switch to another tab
        if (!SftTabs_DeactivatePage(hwndDlg, hwndTab))
            SendMessage(hwndTab, WM_CANCELMODE, 0, 0);  // the page doesn't allow it
        break;
    case SFTTABSN_SWITCHED:
        SftTabs_ActivatePage(hwndDlg, hwndTab, NULL, FALSE);
        ShowCurrentTab(hwndDlg);
        break;

    case SFTTABSN_LBUTTONDOWN_IMAGE2:   // a tab's close button
    case SFTTABSN_LBUTTONDBLCLK_IMAGE2:
        CloseTab(hwndDlg, SftTabs_GetNextTab(hwndTab));
        SendMessage(hwndTab, WM_CANCELMODE, 0, 0);  // the click doesn't switch to another tab
        break;
    case SFTTABSN_CLOSEBUTTON:
        CloseTab(hwndDlg, SftTabs_GetCurrentTab(hwndTab));
        break;
    case SFTTABSN_MINIMIZEBUTTON:
        ShowWindow(hwndDlg, SW_MINIMIZE);
        break;
    case SFTTABSN_RESTOREBUTTON:
        ShowWindow(hwndDlg, IsZoomed(hwndDlg) ? SW_RESTORE : SW_MAXIMIZE);
        break;

    case SFTTABSN_DRAGDROP: {
        SFTTABS_DRAGINFO dragInfo;
        SftTabs_GetDragInfo(hwndTab, &dragInfo);
        if (dragInfo.targetAllowed) {
            SftTabs_MoveTab(hwndTab, dragInfo.reorderTab, dragInfo.targetTab);
            ShowCurrentTab(hwndDlg);
        }
        break;
     }

    case SFTTABSN_DARKMODE_CHANGED:
    case SFTTABSN_HIGHCONTRAST_CHANGED:
        ApplyDarkMode(hwndDlg);
        break;
    case SFTTABSN_DPI_CHANGED: {
        HICON hIcons[PAGES];
        memcpy(hIcons, g_hIcons, sizeof(hIcons));
        LoadIcons(hwndTab);
        UpdateTabs(hwndDlg);
        FreeIcons(hIcons);
        break;
     }
    }
}

/**********************************************************************/
/*                           Dialog Proc                              */
/**********************************************************************/

INT_PTR CALLBACK MainDialogProc(HWND hwndDlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    HWND hwndTab = GetDlgItem(hwndDlg, IDC_TAB);

    switch (msg) {
    case WM_INITDIALOG:
        SendMessage(hwndDlg, WM_SETICON, ICON_BIG, (LPARAM) LoadIcon(g_hInst, MAKEINTRESOURCE(IDI_APP)));
        InitLayout(hwndDlg);
        InitDialog(hwndDlg);
        CenterWindow(hwndDlg);
        SftTabs_ActivatePage(hwndDlg, hwndTab, NULL, TRUE);
        SftTabs_RegisterDialog(hwndDlg);    // for Ctrl+Tab and the tabs' underlined letters
        ShowCurrentTab(hwndDlg);
        return TRUE;

    case WM_DESTROY:
        SftTabs_UnregisterDialog(hwndDlg);
        SftTabs_Destroy(hwndDlg, hwndTab);  // destroys the pages
        FreeIcons(g_hIcons);
        break;

    case WM_SIZE:
    case WM_APP_LAYOUT:
        Layout(hwndDlg);
        return TRUE;
    case WM_DPICHANGED:
        PostMessage(hwndDlg, WM_APP_LAYOUT, 0, 0);  // after Windows has moved the controls
        break;

    case WM_GETMINMAXINFO: {
        LPMINMAXINFO lpInfo = (LPMINMAXINFO) lParam;
        if (g_layout.count > 0) {
            lpInfo->ptMinTrackSize.x = LayoutScale(hwndDlg, g_layout.window.cx);
            lpInfo->ptMinTrackSize.y = LayoutScale(hwndDlg, g_layout.window.cy);
        }
        return TRUE;
     }

    case WM_COMMAND: {
        int id = LOWORD(wParam);
        int code = HIWORD(wParam);
        switch (id) {
        case IDC_TAB:
            OnTabNotify(hwndDlg, hwndTab, code);
            return TRUE;
        case IDC_ADDTAB: {
            int index = AddTab(hwndTab, PAGE_NOTES);
            UpdateTabs(hwndDlg);
            SftTabs_SetCurrentTab(hwndTab, index);
            return TRUE;
         }
        case IDC_CLOSETAB:
            CloseTab(hwndDlg, SftTabs_GetCurrentTab(hwndTab));
            return TRUE;
        case IDC_SHOWALL:
            ShowAllTabs(hwndDlg);
            return TRUE;
        case IDCANCEL:
            EndDialog(hwndDlg, 0);
            return TRUE;
        }
        if ((code == CBN_SELCHANGE && id >= IDC_STYLE && id <= IDC_EFFECT) ||
                (code == BN_CLICKED && id >= IDC_CLOSEBUTTONS && id <= IDC_THEMES)) {
            ApplyOptions(hwndDlg);
            return TRUE;
        }
        break;
     }
    }

    if (SftTabs_HandleDialogMessage(hwndDlg, msg, wParam, lParam))
        return TRUE;

    {
        INT_PTR dmResult;
        BOOL fHandled = SftDarkMode_HandleDialogMessage(hwndDlg, msg, wParam, lParam, &dmResult);
        if (msg == WM_SETTINGCHANGE)
            ApplyDarkMode(hwndDlg);     // the Dark mode option can differ from the Windows setting
        if (fHandled)
            return dmResult;
    }

    return FALSE;
}

/**********************************************************************/
/*                              WinMain                               */
/**********************************************************************/

int PASCAL WinMain(HINSTANCE hinst, HINSTANCE hinstPrev, LPSTR lpszCmdLine, int cmdShow)
{
    INITCOMMONCONTROLSEX icc = { sizeof(icc), ICC_LISTVIEW_CLASSES };

    g_hInst = hinst;

    InitCommonControlsEx(&icc);
    SftDarkMode_Init();                 /* Dark mode support */
    SftTabs_RegisterApp(hinst);         /* Register with SftTabs/DLL */

    DialogBox(g_hInst, MAKEINTRESOURCE(IDD_MAIN), NULL, MainDialogProc);

    SftTabs_UnregisterApp(hinst);       /* Unregister from SftTabs/DLL */

    return 0;
}
