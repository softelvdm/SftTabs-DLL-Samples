/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/
/* SftTabs/DLL 7.0 sample. Guide: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0.txt, API reference: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0-reference.txt - see AGENTS.md. */

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <shlobj.h>
#include <stddef.h>

#include "SftTb.h"                      /* SftTabs/DLL Header File */

#define SFTDARKMODE_IMPLEMENTATION
#include "SftDarkMode.h"                /* Dark mode support */

#include "resource.h"                   // application resources

HINSTANCE g_hInst;                      // App Instance Handle

/**********************************************************************/
/*                              Settings                              */
/**********************************************************************/

typedef struct tagSettings {
    TCHAR szName[60], szEmail[60];
    int language;
    BOOL fStart, fUpdates;
    BOOL fBanner, fSound;
    int tone, reminder;
    int keep, cache;
    BOOL fCompress;
    TCHAR szInServer[60];
    int inPort, inSecurity;
    TCHAR szOutServer[60];
    int outPort, outSecurity;
    BOOL fOutSignIn;
} SETTINGS;

static SETTINGS g_settings = {
    TEXT("Anna Berg"), TEXT("anna.berg@contoso.com"), 0, TRUE, TRUE,
    TRUE, TRUE, 1, 15,
    365, 2000, FALSE,
    TEXT("imap.contoso.com"), 993, 0,
    TEXT("smtp.contoso.com"), 465, 0, TRUE,
};

enum { TYPE_TEXT, TYPE_EMAIL, TYPE_NUMBER, TYPE_CHECK, TYPE_CHOICE };

// The control that shows a setting. The same functions load, check and save all pages.
static const struct {
    int id, type;
    size_t offset;
    int min, max;                       // for numbers
    LPCTSTR lpszChoices[5];
} g_fields[] = {
    { IDC_NAME, TYPE_TEXT, offsetof(SETTINGS, szName) },
    { IDC_EMAIL, TYPE_EMAIL, offsetof(SETTINGS, szEmail) },
    { IDC_LANGUAGE, TYPE_CHOICE, offsetof(SETTINGS, language), 0, 0, { TEXT("English"), TEXT("French"), TEXT("German"), TEXT("Spanish") } },
    { IDC_START, TYPE_CHECK, offsetof(SETTINGS, fStart) },
    { IDC_UPDATES, TYPE_CHECK, offsetof(SETTINGS, fUpdates) },
    { IDC_BANNER, TYPE_CHECK, offsetof(SETTINGS, fBanner) },
    { IDC_SOUND, TYPE_CHECK, offsetof(SETTINGS, fSound) },
    { IDC_TONE, TYPE_CHOICE, offsetof(SETTINGS, tone), 0, 0, { TEXT("Bell"), TEXT("Chime"), TEXT("Drop") } },
    { IDC_REMINDER, TYPE_NUMBER, offsetof(SETTINGS, reminder), 1, 120 },
    { IDC_KEEP, TYPE_NUMBER, offsetof(SETTINGS, keep), 1, 3650 },
    { IDC_CACHE, TYPE_NUMBER, offsetof(SETTINGS, cache), 50, 20000 },
    { IDC_COMPRESS, TYPE_CHECK, offsetof(SETTINGS, fCompress) },
    { IDC_INSERVER, TYPE_TEXT, offsetof(SETTINGS, szInServer) },
    { IDC_INPORT, TYPE_NUMBER, offsetof(SETTINGS, inPort), 1, 65535 },
    { IDC_INSECURITY, TYPE_CHOICE, offsetof(SETTINGS, inSecurity), 0, 0, { TEXT("SSL/TLS"), TEXT("STARTTLS"), TEXT("None") } },
    { IDC_OUTSERVER, TYPE_TEXT, offsetof(SETTINGS, szOutServer) },
    { IDC_OUTPORT, TYPE_NUMBER, offsetof(SETTINGS, outPort), 1, 65535 },
    { IDC_OUTSECURITY, TYPE_CHOICE, offsetof(SETTINGS, outSecurity), 0, 0, { TEXT("SSL/TLS"), TEXT("STARTTLS"), TEXT("None") } },
    { IDC_OUTSIGNIN, TYPE_CHECK, offsetof(SETTINGS, fOutSignIn) },
};
#define FIELDS  ((int) (sizeof(g_fields) / sizeof(g_fields[0])))

static BOOL g_fLoading;                 // the application changes the controls, not the user

static void LoadPage(HWND hwndPage)
{
    int i, j;

    g_fLoading = TRUE;
    for (i = 0; i < FIELDS; ++i) {
        HWND hwndCtl = GetDlgItem(hwndPage, g_fields[i].id);
        LPVOID lpValue = (LPBYTE) &g_settings + g_fields[i].offset;
        if (!hwndCtl)
            continue;                   // on another page
        switch (g_fields[i].type) {
        case TYPE_TEXT:
        case TYPE_EMAIL:
            Edit_LimitText(hwndCtl, 59);
            SetWindowText(hwndCtl, (LPCTSTR) lpValue);
            break;
        case TYPE_NUMBER:
            Edit_LimitText(hwndCtl, 5);
            SetDlgItemInt(hwndPage, g_fields[i].id, *(int*) lpValue, FALSE);
            break;
        case TYPE_CHECK:
            Button_SetCheck(hwndCtl, *(BOOL*) lpValue ? BST_CHECKED : BST_UNCHECKED);
            break;
        case TYPE_CHOICE:
            for (j = 0; g_fields[i].lpszChoices[j]; ++j)
                ComboBox_AddString(hwndCtl, g_fields[i].lpszChoices[j]);
            ComboBox_SetCurSel(hwndCtl, *(int*) lpValue);
            break;
        }
    }
    g_fLoading = FALSE;
}

static void SavePage(HWND hwndPage)
{
    int i;
    for (i = 0; i < FIELDS; ++i) {
        HWND hwndCtl = GetDlgItem(hwndPage, g_fields[i].id);
        LPVOID lpValue = (LPBYTE) &g_settings + g_fields[i].offset;
        if (!hwndCtl)
            continue;
        switch (g_fields[i].type) {
        case TYPE_TEXT:
        case TYPE_EMAIL:
            GetWindowText(hwndCtl, (LPTSTR) lpValue, 60);
            break;
        case TYPE_NUMBER:
            *(int*) lpValue = (int) GetDlgItemInt(hwndPage, g_fields[i].id, NULL, FALSE);
            break;
        case TYPE_CHECK:
            *(BOOL*) lpValue = Button_GetCheck(hwndCtl) == BST_CHECKED;
            break;
        case TYPE_CHOICE:
            *(int*) lpValue = ComboBox_GetCurSel(hwndCtl);
            break;
        }
    }
}

// Checks the entries of a page. The first one that isn't valid gets the input focus and tells what is wrong.
static BOOL CheckPage(HWND hwndPage)
{
    int i;
    for (i = 0; i < FIELDS; ++i) {
        HWND hwndCtl = GetDlgItem(hwndPage, g_fields[i].id);
        TCHAR szText[60];
        WCHAR szMessage[100];
        EDITBALLOONTIP tip = { sizeof(tip), L"This entry is not valid", szMessage, TTI_WARNING };
        LPCTSTR p, lpszAt = NULL;
        int number;

        if (!hwndCtl)
            continue;
        GetWindowText(hwndCtl, szText, 60);
        switch (g_fields[i].type) {
        case TYPE_TEXT:
            if (szText[0])
                continue;
            wsprintfW(szMessage, L"Enter a text.");
            break;
        case TYPE_EMAIL:
            for (p = szText; *p; ++p)
                if (*p == TEXT('@'))
                    lpszAt = p;
            if (lpszAt > szText && lpszAt[1])
                continue;
            wsprintfW(szMessage, L"Enter an e-mail address such as name@contoso.com.");
            break;
        case TYPE_NUMBER:
            number = (int) GetDlgItemInt(hwndPage, g_fields[i].id, NULL, FALSE);
            if (number >= g_fields[i].min && number <= g_fields[i].max)
                continue;
            wsprintfW(szMessage, L"Enter a number between %d and %d.", g_fields[i].min, g_fields[i].max);
            break;
        default:
            continue;
        }
        SetFocus(hwndCtl);
        Edit_SetSel(hwndCtl, 0, -1);
        Edit_ShowBalloonTip(hwndCtl, &tip);
        return FALSE;
    }
    return TRUE;
}

/**********************************************************************/
/*                               Tabs                                 */
/**********************************************************************/

typedef struct tagPage {
    LPCTSTR lpszLabel;
    int idd;                            // dialog resource of the page
    SHSTOCKICONID icon;
} PAGE;

static const PAGE g_pages[] = {
    { TEXT("&General"), IDD_GENERAL, SIID_DESKTOPPC },
    { TEXT("&Notifications"), IDD_NOTIFICATIONS, SIID_INFO },
    { TEXT("A&ccounts"), IDD_ACCOUNTS, SIID_USERS },
    { TEXT("&Storage"), IDD_STORAGE, SIID_DRIVEFIXED },
};
static const PAGE g_accountPages[] = {
    { TEXT("&Incoming"), IDD_INCOMING },
    { TEXT("&Outgoing"), IDD_OUTGOING },
};
#define PAGES           ((int) (sizeof(g_pages) / sizeof(g_pages[0])))
#define ACCOUNTPAGES    ((int) (sizeof(g_accountPages) / sizeof(g_accountPages[0])))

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

// Gives the tabs icons for the DPI of the monitor that shows the tab control.
static void SetTabIcons(HWND hwndTab)
{
    int size = MulDiv(24, SftTabs_GetDPI(hwndTab), 96);
    int i;

    for (i = 0; i < PAGES; ++i) {
        HICON hOldIcon = g_hIcons[i];
        SFTTABS_TAB Tab;
        g_hIcons[i] = LoadStockIcon(g_pages[i].icon, size);
        SftTabs_GetTabInfo(hwndTab, i, &Tab);
        Tab.graph.location = SFTTABS_GRAPH_LEFTVALIGN;
        Sft_SetPictureIcon(&Tab.TabPicture, g_hIcons[i]);
        SftTabs_SetTabInfo(hwndTab, i, &Tab);
        if (hOldIcon)
            DestroyIcon(hOldIcon);
    }
}

HWND CALLBACK Page_Callback(BOOL fCreate, HWND hwndOwner, HWND hwndPage, HWND hwndTab);

// Adds the tabs of the main tab control or of the one on the Accounts page. The current page is shown right away.
static void InitTabs(HWND hwndDlg, HWND hwndTab, LPCTSTR lpszName, int style, const PAGE* lpPages, int count)
{
    SFTTABS_CONTROL Ctl;
    BOOL fEffects = TRUE;
    int i;

    SftTabs_SetVersion(hwndTab, SFTTABS_7_0);
    SftTabs_SetAccessibleName(hwndTab, lpszName);
    for (i = 0; i < count; ++i) {
        SFTTABS_TAB Tab;
        int index = SftTabs_AddTab(hwndTab, lpPages[i].lpszLabel);
        SftTabs_GetTabInfo(hwndTab, index, &Tab);
        Tab.userData = (SFTTABS_DWORD_PTR) lpPages[i].idd;
        Tab.lpTabData = (SFTTABS_DWORD_PTR) Page_Callback;
        SftTabs_SetTabInfo(hwndTab, index, &Tab);
    }

    SftTabs_GetControlInfo(hwndTab, &Ctl);
    Ctl.style = style;
    Ctl.nRows = 1;
    Ctl.fFixed = style == SFTTABSSTYLE_MODERN_I;    // tabs of the same width
    Ctl.fClientArea = TRUE;
    Ctl.fDialog = TRUE;
    Ctl.fAllowThemes = TRUE;
    Ctl.fUseExactRegion = TRUE;
    Ctl.fFlyby = TRUE;
    Ctl.fShowFocusRectangle = TRUE;
    Ctl.nDarkMode = SFTTABS_DARKMODE_AUTO;
    Ctl.nHighContrastMode = SFTTABS_HIGHCONTRAST_AUTO;
    SystemParametersInfo(SPI_GETCLIENTAREAANIMATION, 0, &fEffects, 0);
    if (fEffects) {                     // the user wants animation
        Ctl.defaultAnimationTimeShow = 150;
        Ctl.defaultAnimationStyleShow = SFTTABS_SLIDE_FROM_RIGHT;
    }
    SftTabs_SetControlInfo(hwndTab, &Ctl);

    SftTabs_SetCurrentTab(hwndTab, 0);
    SftTabs_ActivatePage(hwndDlg, hwndTab, NULL, TRUE);
    SftTabs_RegisterDialog(hwndDlg);    // for Ctrl+Tab and the tabs' underlined letters
}

static void OnTabNotify(HWND hwndDlg, HWND hwndTab, int code)
{
    switch (code) {
    case SFTTABSN_SWITCHING:
        if (!SftTabs_DeactivatePage(hwndDlg, hwndTab))
            SendMessage(hwndTab, WM_CANCELMODE, 0, 0);  // the page has an entry that isn't valid
        break;
    case SFTTABSN_SWITCHED:
        SftTabs_ActivatePage(hwndDlg, hwndTab, NULL, FALSE);
        break;
    case SFTTABSN_DPI_CHANGED:
        if (GetDlgCtrlID(hwndTab) == IDC_TAB)
            SetTabIcons(hwndTab);
        break;
    }
}

// Saves all pages of a tab control. Pages that were never shown don't exist and have no changes.
static void SavePages(HWND hwndTab)
{
    int i;
    for (i = 0; i < SftTabs_GetCount(hwndTab); ++i) {
        SFTTABS_TAB Tab;
        SftTabs_GetTabInfo(hwndTab, i, &Tab);
        if (Tab.hwndSubDlg) {
            HWND hwndNested = GetDlgItem(Tab.hwndSubDlg, IDC_ACCOUNTTAB);
            SavePage(Tab.hwndSubDlg);
            if (hwndNested)
                SavePages(hwndNested);
        }
    }
}

/**********************************************************************/
/*                               Pages                                */
/**********************************************************************/

INT_PTR CALLBACK PageDialogProc(HWND hwndDlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    HWND hwndNested = GetDlgItem(hwndDlg, IDC_ACCOUNTTAB);
    LRESULT lResult;

    if (msg == SftTabs_GetEndPageMessage()) {
        // the user is about to leave this page or to close the dialog, returning TRUE keeps the page
        if (!CheckPage(hwndDlg) || (hwndNested && !SftTabs_ClosePossible(hwndDlg, hwndNested))) {
            SetWindowLongPtr(hwndDlg, DWLP_MSGRESULT, TRUE);
            return TRUE;
        }
        return FALSE;
    }

    switch (msg) {
    case WM_INITDIALOG:
        LoadPage(hwndDlg);
        if (hwndNested)
            InitTabs(hwndDlg, hwndNested, TEXT("Servers"), SFTTABSSTYLE_MODERN_I, g_accountPages, ACCOUNTPAGES);
        SftDarkMode_ApplyToDialog(hwndDlg);
        SftTabs_SetPageActive(hwndDlg, (HWND) lParam, NULL);
        return FALSE;                   // the input focus stays where it is

    case WM_DESTROY:
        if (hwndNested) {
            SftTabs_UnregisterDialog(hwndDlg);
            SftTabs_Destroy(hwndDlg, hwndNested);
        }
        break;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDC_ACCOUNTTAB) {
            OnTabNotify(hwndDlg, hwndNested, HIWORD(wParam));
            return TRUE;
        }
        if (!g_fLoading && (HIWORD(wParam) == EN_CHANGE || HIWORD(wParam) == CBN_SELCHANGE || HIWORD(wParam) == BN_CLICKED))
            EnableWindow(GetDlgItem(GetAncestor(hwndDlg, GA_ROOT), IDC_APPLY), TRUE);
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
        SFTTABS_TAB Tab;
        if (hwndPage)
            return NULL;                // the page exists and is shown again
        SftTabs_GetTabInfo(hwndTab, SftTabs_GetCurrentTab(hwndTab), &Tab);
        return CreateDialogParam(g_hInst, MAKEINTRESOURCE(Tab.userData), hwndOwner, PageDialogProc, (LPARAM) hwndTab);
    }
    if (hwndOwner)
        return hwndPage;                // another tab is current now, the page is kept
    DestroyWindow(hwndPage);            // the tab control is about to be destroyed
    return NULL;
}

/**********************************************************************/
/*                           Dialog Proc                              */
/**********************************************************************/

static void CenterWindow(HWND hwnd)
{
    MONITORINFO mi = { sizeof(mi) };
    RECT rc;

    GetWindowRect(hwnd, &rc);
    GetMonitorInfo(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST), &mi);
    SetWindowPos(hwnd, NULL, (mi.rcWork.left + mi.rcWork.right - (rc.right - rc.left)) / 2,
        (mi.rcWork.top + mi.rcWork.bottom - (rc.bottom - rc.top)) / 2, 0, 0, SWP_NOACTIVATE | SWP_NOSIZE | SWP_NOZORDER);
}

static BOOL Apply(HWND hwndDlg)
{
    HWND hwndTab = GetDlgItem(hwndDlg, IDC_TAB);

    if (!SftTabs_ClosePossible(hwndDlg, hwndTab))
        return FALSE;                   // the current page has an entry that isn't valid
    SavePages(hwndTab);
    if (GetFocus() == GetDlgItem(hwndDlg, IDC_APPLY))
        SendMessage(hwndDlg, WM_NEXTDLGCTL, (WPARAM) GetDlgItem(hwndDlg, IDOK), TRUE);
    EnableWindow(GetDlgItem(hwndDlg, IDC_APPLY), FALSE);
    return TRUE;
}

INT_PTR CALLBACK MainDialogProc(HWND hwndDlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    HWND hwndTab = GetDlgItem(hwndDlg, IDC_TAB);

    switch (msg) {
    case WM_INITDIALOG:
        SendMessage(hwndDlg, WM_SETICON, ICON_BIG, (LPARAM) LoadIcon(g_hInst, MAKEINTRESOURCE(IDI_APP)));
        CenterWindow(hwndDlg);
        InitTabs(hwndDlg, hwndTab, TEXT("Settings"), SFTTABSSTYLE_BUTTONS_LEFT, g_pages, PAGES);
        SetTabIcons(hwndTab);
        SftDarkMode_ApplyToDialog(hwndDlg);
        return TRUE;

    case WM_DESTROY: {
        int i;
        SftTabs_UnregisterDialog(hwndDlg);
        SftTabs_Destroy(hwndDlg, hwndTab);  // destroys the pages
        for (i = 0; i < PAGES; ++i)
            DestroyIcon(g_hIcons[i]);
        break;
     }

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case IDC_TAB:
            OnTabNotify(hwndDlg, hwndTab, HIWORD(wParam));
            return TRUE;
        case IDC_APPLY:
            Apply(hwndDlg);
            return TRUE;
        case IDOK:
            if (Apply(hwndDlg))
                EndDialog(hwndDlg, IDOK);
            return TRUE;
        case IDCANCEL:
            EndDialog(hwndDlg, IDCANCEL);
            return TRUE;
        }
        break;
    }

    if (SftTabs_HandleDialogMessage(hwndDlg, msg, wParam, lParam))
        return TRUE;

    {
        INT_PTR dmResult;
        if (SftDarkMode_HandleDialogMessage(hwndDlg, msg, wParam, lParam, &dmResult))
            return dmResult;
    }

    return FALSE;
}

/**********************************************************************/
/*                              WinMain                               */
/**********************************************************************/

int PASCAL WinMain(HINSTANCE hinst, HINSTANCE hinstPrev, LPSTR lpszCmdLine, int cmdShow)
{
    g_hInst = hinst;

    SftDarkMode_Init();                 /* Dark mode support */
    SftTabs_RegisterApp(hinst);         /* Register with SftTabs/DLL */

    DialogBox(g_hInst, MAKEINTRESOURCE(IDD_MAIN), NULL, MainDialogProc);

    SftTabs_UnregisterApp(hinst);       /* Unregister from SftTabs/DLL */

    return 0;
}
