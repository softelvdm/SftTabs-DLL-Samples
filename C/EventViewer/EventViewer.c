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

static const struct {
    LPCTSTR lpszLabel, lpszToolTip;
    SHSTOCKICONID icon;
    LPCTSTR lpszText;                   // shown on the page
} g_pages[] = {
    { TEXT("&Overview"), TEXT("The project in a few words"), SIID_INFO,
        TEXT("The Albany warehouse moves to a larger building.\n\nStart: March 1\nEnd: June 30\nOwner: Anna Berg") },
    { TEXT("&Tasks"), TEXT("What is left to do"), SIID_AUTOLIST,
        TEXT("Sign the lease for the new building\nOrder shelves and forklifts\nMove the stock, one hall at a time\nReturn the keys of the old building") },
    { TEXT("Re&view"), TEXT("This page can only be left when the review is complete"), SIID_RENAME,
        TEXT("A page can refuse to be left. As long as the check box below isn't checked, the application cancels every attempt to switch to another tab.") },
    { TEXT("&Budget"), TEXT("Planned and actual costs"), SIID_DOCASSOC,
        TEXT("Lease: $184,000\nEquipment: $96,500\nMoving company: $22,400\n\nSpent so far: $41,250") },
    { TEXT("Contracts"), TEXT("Not available yet"), SIID_LOCK,
        TEXT("") },
    { TEXT("&People"), TEXT("Who works on this project"), SIID_USERS,
        TEXT("Anna Berg, project owner\nMarco Silva, purchasing\nLi Wei, warehouse operations\nPriya Nair, finance") },
    { TEXT("&Files"), TEXT("Files of this project"), SIID_FOLDER,
        TEXT("Floor plan.dwg\nLease agreement.pdf\nMoving schedule.xlsx") },
};
#define PAGES           ((int) (sizeof(g_pages) / sizeof(g_pages[0])))
#define PAGE_REVIEW     2
#define PAGE_CONTRACTS  4               // a disabled tab

static int GetPage(HWND hwndTab, int index)
{
    SFTTABS_TAB Tab;
    SftTabs_GetTabInfo(hwndTab, index, &Tab);
    return (int) Tab.userData;
}

/**********************************************************************/
/*                             Event Log                              */
/**********************************************************************/

static TCHAR g_szLastEvent[300];        // the last event logged, so repeated events are collapsed
static BOOL g_fLastEventDup;

static void AddEvent(HWND hwndDlg, LPCTSTR lpszTitle, LPCTSTR lpszData)
{
    HWND hwndList = GetDlgItem(hwndDlg, IDC_EVENTS);
    TCHAR szSuppressed[400];
    LVITEM item;
    int index;

    if (lstrcmp(g_szLastEvent, lpszTitle) == 0) {
        if (g_fLastEventDup)
            return;
        g_fLastEventDup = TRUE;
        wsprintf(szSuppressed, TEXT("Additional %s events ... now suppressed"), lpszTitle);
        lpszData = szSuppressed;
    } else {
        lstrcpyn(g_szLastEvent, lpszTitle, 300);
        g_fLastEventDup = FALSE;
    }

    memset(&item, 0, sizeof(item));
    item.mask = LVIF_TEXT;
    item.iItem = ListView_GetItemCount(hwndList);
    item.pszText = (LPTSTR) lpszTitle;
    index = ListView_InsertItem(hwndList, &item);
    ListView_SetItemText(hwndList, index, 1, (LPTSTR) lpszData);
    ListView_SetItemState(hwndList, -1, 0, LVIS_SELECTED);
    ListView_SetItemState(hwndList, index, LVIS_SELECTED, LVIS_SELECTED);
    ListView_EnsureVisible(hwndList, index, FALSE);
}

static void ClearEvents(HWND hwndDlg)
{
    ListView_DeleteAllItems(GetDlgItem(hwndDlg, IDC_EVENTS));
    g_szLastEvent[0] = 0;
    g_fLastEventDup = FALSE;
}

// What a notification is about, which tells the function that returns its data
enum {
    ABOUT_NOTHING, ABOUT_CURRENT, ABOUT_NEXT, ABOUT_POINT, ABOUT_SCROLL, ABOUT_SIZE, ABOUT_CLIENTAREA, ABOUT_DRAG, ABOUT_DARKMODE,
    ABOUT_HIGHCONTRAST, ABOUT_DPI,
};

#define NOTIFICATION(name, about)   { name, TEXT(#name), about }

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
#define NOTIFICATIONS   ((int) (sizeof(g_notifications) / sizeof(g_notifications[0])))

// Returns the label of a tab without its & character.
static void TabName(HWND hwndTab, int index, LPTSTR lpszText)
{
    LPCTSTR lpszLabel = TEXT("no tab");

    if (index >= 0 && index < SftTabs_GetCount(hwndTab))
        lpszLabel = g_pages[GetPage(hwndTab, index)].lpszLabel;
    for ( ; *lpszLabel; ++lpszLabel)
        if (*lpszLabel != TEXT('&'))
            *lpszText++ = *lpszLabel;
    *lpszText = 0;
}

// Logs a notification with the data the application can ask for while it handles it. lpszResult tells what the application does about it.
static void LogNotification(HWND hwndDlg, HWND hwndTab, int code, LPCTSTR lpszResult)
{
    TCHAR szName[100], szTitle[300], szData[400];
    SFTTABS_CONTROL Ctl;
    int i, index;

    if (code == SFTTABSN_MOUSEMOVE && IsDlgButtonChecked(hwndDlg, IDC_MOUSEMOVE) != BST_CHECKED)
        return;
    for (i = 0; i < NOTIFICATIONS && g_notifications[i].code != code; ++i)
        ;
    if (i >= NOTIFICATIONS)
        return;                         // notifications for internal use

    szName[0] = szData[0] = 0;
    switch (g_notifications[i].about) {
    case ABOUT_CURRENT:
        index = SftTabs_GetCurrentTab(hwndTab);
        TabName(hwndTab, index, szName);
        wsprintf(szData, TEXT("GetCurrentTab=%d"), index);
        break;
    case ABOUT_NEXT:
        index = SftTabs_GetNextTab(hwndTab);
        TabName(hwndTab, index, szName);
        wsprintf(szData, TEXT("GetNextTab=%d GetCurrentTab=%d"), index, SftTabs_GetCurrentTab(hwndTab));
        break;
    case ABOUT_POINT: {
        POINT pt = { 0, 0 };
        GetCursorPos(&pt);
        ScreenToClient(hwndTab, &pt);
        index = SftTabs_HitTest(hwndTab, pt.x, pt.y);
        TabName(hwndTab, index, szName);
        wsprintf(szData, TEXT("GetCursorPos=%d,%d in the tab control, HitTest=%d"), (int) pt.x, (int) pt.y, index);
        break;
     }
    case ABOUT_SCROLL:
        SftTabs_GetControlInfo(hwndTab, &Ctl);
        TabName(hwndTab, Ctl.visibleLeftTab, szName);
        wsprintf(szData, TEXT("SFTTABS_CONTROL: visibleLeftTab=%d fLeftButton=%d fRightButton=%d"), Ctl.visibleLeftTab, Ctl.fLeftButton, Ctl.fRightButton);
        break;
    case ABOUT_SIZE: {
        RECT rect;
        GetClientRect(hwndTab, &rect);
        wsprintf(szData, TEXT("GetClientRect=%d,%d"), (int) rect.right, (int) rect.bottom);
        break;
     }
    case ABOUT_CLIENTAREA:
        SftTabs_GetControlInfo(hwndTab, &Ctl);
        wsprintf(szData, TEXT("SFTTABS_CONTROL: ClientRect=%d,%d,%d,%d"), (int) Ctl.ClientRect.left, (int) Ctl.ClientRect.top, (int) Ctl.ClientRect.right, (int) Ctl.ClientRect.bottom);
        break;
    case ABOUT_DRAG: {
        SFTTABS_DRAGINFO dragInfo;
        SftTabs_GetDragInfo(hwndTab, &dragInfo);
        TabName(hwndTab, dragInfo.reorderTab, szName);
        wsprintf(szData, TEXT("SFTTABS_DRAGINFO: reorderTab=%d targetTab=%d targetIsTabControl=%d targetAllowed=%d targetCursorPoint=%d,%d"),
            dragInfo.reorderTab, dragInfo.targetTab, dragInfo.targetIsTabControl, dragInfo.targetAllowed,
            (int) dragInfo.targetCursorPoint.x, (int) dragInfo.targetCursorPoint.y);
        break;
     }
    case ABOUT_DARKMODE:
        wsprintf(szData, TEXT("IsDarkModeActive=%d"), SftTabs_IsDarkModeActive(hwndTab));
        break;
    case ABOUT_HIGHCONTRAST:
        wsprintf(szData, TEXT("IsHighContrastActive=%d"), SftTabs_IsHighContrastActive(hwndTab));
        break;
    case ABOUT_DPI:
        wsprintf(szData, TEXT("GetDPI=%d"), SftTabs_GetDPI(hwndTab));
        break;
    }

    lstrcpy(szTitle, g_notifications[i].lpszName);
    if (szName[0])
        wsprintf(szTitle + lstrlen(szTitle), TEXT(" (%s)"), szName);
    if (lpszResult)
        wsprintf(szTitle + lstrlen(szTitle), TEXT(" - %s"), lpszResult);
    AddEvent(hwndDlg, szTitle, szData);
}

/**********************************************************************/
/*                              Icons                                 */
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

// Loads the icons for the DPI of the monitor that shows the tab control and gives every tab its icon.
static void SetTabIcons(HWND hwndTab)
{
    HICON hOldIcons[PAGES];
    int size = MulDiv(16, SftTabs_GetDPI(hwndTab), 96);
    int i;

    memcpy(hOldIcons, g_hIcons, sizeof(hOldIcons));
    for (i = 0; i < PAGES; ++i)
        g_hIcons[i] = LoadStockIcon(g_pages[i].icon, size);
    for (i = 0; i < SftTabs_GetCount(hwndTab); ++i) {
        SFTTABS_TAB Tab;
        SftTabs_GetTabInfo(hwndTab, i, &Tab);
        Tab.graph.location = SFTTABS_GRAPH_LEFT;
        Sft_SetPictureIcon_16x16(&Tab.TabPicture, g_hIcons[Tab.userData]);
        SftTabs_SetTabInfo(hwndTab, i, &Tab);
    }
    for (i = 0; i < PAGES; ++i)
        if (hOldIcons[i])
            DestroyIcon(hOldIcons[i]);
}

/**********************************************************************/
/*                               Pages                                */
/**********************************************************************/

static BOOL g_fReviewComplete;

INT_PTR CALLBACK PageDialogProc(HWND hwndDlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    LRESULT lResult;

    if (msg == SftTabs_GetEndPageMessage()) {
        // the user is about to leave this page, returning TRUE keeps it
        if (IsWindowVisible(GetDlgItem(hwndDlg, IDC_COMPLETE)) && !g_fReviewComplete) {
            SetWindowLongPtr(hwndDlg, DWLP_MSGRESULT, TRUE);
            return TRUE;
        }
        return FALSE;
    }

    switch (msg) {
    case WM_INITDIALOG: {
        HWND hwndTab = (HWND) lParam;
        int page = GetPage(hwndTab, SftTabs_GetCurrentTab(hwndTab));
        SetDlgItemText(hwndDlg, IDC_PAGETEXT, g_pages[page].lpszText);
        if (page == PAGE_REVIEW)
            ShowWindow(GetDlgItem(hwndDlg, IDC_COMPLETE), SW_SHOWNA);
        SftDarkMode_ApplyToDialog(hwndDlg);
        SftTabs_SetPageActive(hwndDlg, hwndTab, NULL);
        return FALSE;                   // the input focus stays where it is
     }
    case WM_COMMAND:
        if (LOWORD(wParam) == IDC_COMPLETE)
            g_fReviewComplete = IsDlgButtonChecked(hwndDlg, IDC_COMPLETE) == BST_CHECKED;
        break;
    }

    if (SftTabs_HandleDialogMessage(hwndDlg, msg, wParam, lParam))
        return TRUE;
    if (SftTabs_TransparentControls(hwndDlg, NULL, &msg, &wParam, &lParam, &lResult, 0, 0))
        return (INT_PTR) lResult;

    {
        INT_PTR dmResult;
        if (SftDarkMode_HandleDialogMessage(hwndDlg, msg, wParam, lParam, &dmResult))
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
/*                         Application Logic                          */
/**********************************************************************/

static void SetHidden(HWND hwndTab, int index, BOOL fHidden)
{
    SFTTABS_TAB Tab;
    SftTabs_GetTabInfo(hwndTab, index, &Tab);
    Tab.fHidden = fHidden;
    SftTabs_SetTabInfo(hwndTab, index, &Tab);
}

// A closed tab is only hidden, so it can be restored. Another tab is made current first, which the page can refuse.
static void CloseTab(HWND hwndTab, int index)
{
    if (index == SftTabs_GetCurrentTab(hwndTab)) {
        SftTabs_SwitchTab(hwndTab, TRUE);
        if (index == SftTabs_GetCurrentTab(hwndTab))
            SftTabs_SwitchTab(hwndTab, FALSE);      // there is no next tab
        if (index == SftTabs_GetCurrentTab(hwndTab))
            return;
    }
    SetHidden(hwndTab, index, TRUE);
}

static void OnTabNotify(HWND hwndDlg, HWND hwndTab, int code)
{
    switch (code) {
    case SFTTABSN_SWITCHING: {
        BOOL fAllowed = SftTabs_DeactivatePage(hwndDlg, hwndTab);
        LogNotification(hwndDlg, hwndTab, code, fAllowed ? NULL : TEXT("refused, the review isn't complete"));
        if (!fAllowed) {
            SendMessage(hwndTab, WM_CANCELMODE, 0, 0);
            MessageBeep(MB_ICONWARNING);
        }
        return;
     }
    case SFTTABSN_DRAGMOVE:
    case SFTTABSN_DRAGDROP: {
        SFTTABS_DRAGINFO dragInfo;
        SftTabs_GetDragInfo(hwndTab, &dragInfo);
        LogNotification(hwndDlg, hwndTab, code, NULL);
        if (code == SFTTABSN_DRAGDROP && dragInfo.targetAllowed)
            SftTabs_MoveTab(hwndTab, dragInfo.reorderTab, dragInfo.targetTab);
        return;
     }
    }

    LogNotification(hwndDlg, hwndTab, code, NULL);

    switch (code) {
    case SFTTABSN_SWITCHED:
        SftTabs_ActivatePage(hwndDlg, hwndTab, NULL, FALSE);
        break;
    case SFTTABSN_LBUTTONDOWN_IMAGE2:   // a tab's close button
    case SFTTABSN_LBUTTONDBLCLK_IMAGE2:
        CloseTab(hwndTab, SftTabs_GetNextTab(hwndTab));
        SendMessage(hwndTab, WM_CANCELMODE, 0, 0);  // the click doesn't switch to another tab
        break;
    case SFTTABSN_CLOSEBUTTON:
        CloseTab(hwndTab, SftTabs_GetCurrentTab(hwndTab));
        break;
    case SFTTABSN_MINIMIZEBUTTON:
        ShowWindow(hwndDlg, SW_MINIMIZE);
        break;
    case SFTTABSN_RESTOREBUTTON:
        ShowWindow(hwndDlg, IsZoomed(hwndDlg) ? SW_RESTORE : SW_MAXIMIZE);
        break;
    case SFTTABSN_DPI_CHANGED:
        SetTabIcons(hwndTab);
        break;
    }
}

/**********************************************************************/
/*                          Initialization                            */
/**********************************************************************/

static void InitTabs(HWND hwndDlg)
{
    HWND hwndTab = GetDlgItem(hwndDlg, IDC_TAB);
    SFTTABS_CONTROL Ctl;
    int i;

    SftTabs_SetVersion(hwndTab, SFTTABS_7_0);
    SftTabs_SetImageScaling(hwndTab, SFTTABS_IMAGESCALING_STRETCH);
    SftTabs_SetAccessibleName(hwndTab, TEXT("Warehouse Project"));
    SftTabs_SetTabMenu(hwndTab, TRUE);
    SftTabs_SetUIText(hwndTab, SFTTABS_UITEXT_RESTORE, TEXT("Ma&ximize or Restore"));
    for (i = 0; i < PAGES; ++i) {
        SFTTABS_TAB Tab;
        int index = SftTabs_AddTab(hwndTab, g_pages[i].lpszLabel);
        SftTabs_SetToolTip(hwndTab, index, g_pages[i].lpszToolTip);
        SftTabs_GetTabInfo(hwndTab, index, &Tab);
        Tab.userData = (SFTTABS_DWORD_PTR) i;
        Tab.lpTabData = (SFTTABS_DWORD_PTR) Page_Callback;
        Tab.fEnabled = i != PAGE_CONTRACTS;
        Tab.fHasCloseButton = TRUE;
        SftTabs_SetTabInfo(hwndTab, index, &Tab);
    }
    SetTabIcons(hwndTab);

    SftTabs_GetControlInfo(hwndTab, &Ctl);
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
    lstrcpy(Ctl.szLeftToolTip, TEXT("Scroll left"));
    lstrcpy(Ctl.szRightToolTip, TEXT("Scroll right"));
    lstrcpy(Ctl.szMinimizeToolTip, TEXT("Minimize"));
    lstrcpy(Ctl.szRestoreToolTip, TEXT("Maximize or restore"));
    lstrcpy(Ctl.szCloseToolTip, TEXT("Close the current tab"));
    SftTabs_SetControlInfo(hwndTab, &Ctl);
    SftTabs_SetCurrentTab(hwndTab, 0);
}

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

static void InitEventList(HWND hwndDlg)
{
    HWND hwndList = GetDlgItem(hwndDlg, IDC_EVENTS);
    LVCOLUMN col;

    SetWindowSubclass(hwndList, ListViewProc, 0, 0);
    ListView_SetExtendedListViewStyle(hwndList, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
    memset(&col, 0, sizeof(col));
    col.mask = LVCF_TEXT;
    col.pszText = (LPTSTR) TEXT("Event");
    ListView_InsertColumn(hwndList, 0, &col);
    col.pszText = (LPTSTR) TEXT("Event Data");
    ListView_InsertColumn(hwndList, 1, &col);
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
    InvalidateRect(hwndList, NULL, TRUE);
}

/**********************************************************************/
/*                              Layout                                */
/**********************************************************************/

// How far the edges of the controls move when the dialog grows, in percent of its additional width and height
static const struct { int id, left, top, right, bottom; } g_anchors[] = {
    { IDC_TAB, 0, 0, 100, 40 },
    { IDC_EVENTS, 0, 40, 100, 100 },
    { IDC_MOUSEMOVE, 100, 40, 100, 40 },
    { IDC_CLEAR, 100, 40, 100, 40 },
    { IDC_RESTORE, 100, 40, 100, 40 },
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

static void SizeListColumns(HWND hwndDlg)
{
    HWND hwndList = GetDlgItem(hwndDlg, IDC_EVENTS);
    RECT rect;
    GetClientRect(hwndList, &rect);
    ListView_SetColumnWidth(hwndList, 0, rect.right * 48 / 100);
    ListView_SetColumnWidth(hwndList, 1, LVSCW_AUTOSIZE_USEHEADER);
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
        InitEventList(hwndDlg);
        InitTabs(hwndDlg);
        SetDlgItemText(hwndDlg, IDC_HELPTEXT,
            TEXT("The tab control sends its notifications to its parent window, which lists them below with the data it can ask for.\n\n")
            TEXT("- Switch tabs with the mouse, the arrow keys, Ctrl+Tab or Alt with an underlined letter.\n")
            TEXT("- The Review page doesn't let go until its check box is checked. Contracts is disabled.\n")
            TEXT("- Drag a tab to move it.\n")
            TEXT("- Click a tab's close button to hide it.\n")
            TEXT("- Click the scroll and window buttons and use the other mouse buttons."));
        SftDarkMode_ApplyToDialog(hwndDlg);
        ApplyListColors(GetDlgItem(hwndDlg, IDC_EVENTS));
        SizeListColumns(hwndDlg);
        CenterWindow(hwndDlg);
        SftTabs_ActivatePage(hwndDlg, hwndTab, NULL, TRUE);
        SftTabs_RegisterDialog(hwndDlg);    // for Ctrl+Tab and the tabs' underlined letters
        ClearEvents(hwndDlg);
        return TRUE;

    case WM_DESTROY: {
        int i;
        SftTabs_UnregisterDialog(hwndDlg);
        SftTabs_Destroy(hwndDlg, hwndTab);  // destroys the pages
        for (i = 0; i < PAGES; ++i)
            DestroyIcon(g_hIcons[i]);
        break;
     }

    case WM_SIZE:
    case WM_APP_LAYOUT:
        Layout(hwndDlg);
        SizeListColumns(hwndDlg);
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

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case IDC_TAB:
            OnTabNotify(hwndDlg, hwndTab, HIWORD(wParam));
            return TRUE;
        case IDC_CLEAR:
            ClearEvents(hwndDlg);
            return TRUE;
        case IDC_RESTORE: {
            int i;
            for (i = 0; i < SftTabs_GetCount(hwndTab); ++i)
                SetHidden(hwndTab, i, FALSE);
            return TRUE;
         }
        case IDCANCEL:
            EndDialog(hwndDlg, 0);
            return TRUE;
        }
        break;
    }

    if (SftTabs_HandleDialogMessage(hwndDlg, msg, wParam, lParam))
        return TRUE;

    {
        INT_PTR dmResult;
        BOOL fHandled = SftDarkMode_HandleDialogMessage(hwndDlg, msg, wParam, lParam, &dmResult);
        if (msg == WM_SETTINGCHANGE)
            ApplyListColors(GetDlgItem(hwndDlg, IDC_EVENTS));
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
