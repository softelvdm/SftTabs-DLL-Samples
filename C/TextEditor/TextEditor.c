/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/
/* SftTabs/DLL 7.0 sample. Guide: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0.txt, API reference: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0-reference.txt - see AGENTS.md. */

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <shlobj.h>

#include "SftTb.h"                      /* SftTabs/DLL Header File */

#define SFTDARKMODE_IMPLEMENTATION
#include "SftDarkMode.h"                /* Dark mode support */

#include "resource.h"                   // application resources

#pragma comment(lib, "shlwapi.lib")

#define WM_APP_CLOSETAB     (WM_APP + 1)    // lParam is the document to close
#define WM_APP_CLOSEWINDOW  (WM_APP + 2)    // the window has no documents left

HINSTANCE g_hInst;                      // App Instance Handle

static const TCHAR g_szClass[] = TEXT("SftTabsTextEditor");
static const TCHAR g_szTitle[] = TEXT("SftTabs/DLL - Text Editor");
static int g_windows;                   // number of open windows

/**********************************************************************/
/*                             Documents                              */
/**********************************************************************/

enum { ENCODING_UTF8, ENCODING_UTF8_BOM, ENCODING_UTF16, ENCODING_ANSI };

typedef struct tagDocument {
    TCHAR szPath[MAX_PATH];             // empty for a document that was never saved
    TCHAR szName[MAX_PATH];             // shown on the tab
    LPTSTR lpszText;                    // the text until the edit control exists
    HWND hwndEdit;                      // the page of the tab
    BOOL fModified;
    int encoding;                       // the file is saved the way it was read
    BOOL fUnixLines;
} DOCUMENT, *LPDOCUMENT;

static LPTSTR CopyText(LPCTSTR lpszText, size_t length)
{
    LPTSTR lpszCopy = (LPTSTR) malloc((length + 1) * sizeof(TCHAR));
    if (lpszCopy) {
        memcpy(lpszCopy, lpszText, length * sizeof(TCHAR));
        lpszCopy[length] = 0;
    }
    return lpszCopy;
}

static LPTSTR GetDocumentText(LPDOCUMENT lpDoc)
{
    int length;
    LPTSTR lpszText;

    if (!lpDoc->hwndEdit)
        return CopyText(lpDoc->lpszText ? lpDoc->lpszText : TEXT(""), lpDoc->lpszText ? lstrlen(lpDoc->lpszText) : 0);
    length = GetWindowTextLength(lpDoc->hwndEdit);
    lpszText = (LPTSTR) malloc((length + 1) * sizeof(TCHAR));
    if (lpszText)
        GetWindowText(lpDoc->hwndEdit, lpszText, length + 1);
    return lpszText;
}

static LPDOCUMENT NewDocument(LPCTSTR lpszName, LPCTSTR lpszText)
{
    static int number;
    LPDOCUMENT lpDoc = (LPDOCUMENT) calloc(1, sizeof(DOCUMENT));

    if (!lpDoc)
        return NULL;
    if (lpszName)
        lstrcpyn(lpDoc->szName, lpszName, MAX_PATH);
    else
        wsprintf(lpDoc->szName, TEXT("Untitled %d"), ++number);
    lpDoc->lpszText = CopyText(lpszText, lstrlen(lpszText));
    return lpDoc;
}

static void FreeDocument(LPDOCUMENT lpDoc)
{
    free(lpDoc->lpszText);
    free(lpDoc);
}

static void SetPath(LPDOCUMENT lpDoc, LPCTSTR lpszPath)
{
    LPCTSTR lpszName = lpszPath, p;
    for (p = lpszPath; *p; ++p)
        if (*p == TEXT('\\') || *p == TEXT('/') || *p == TEXT(':'))
            lpszName = p + 1;
    lstrcpyn(lpDoc->szPath, lpszPath, MAX_PATH);
    lstrcpyn(lpDoc->szName, lpszName, MAX_PATH);
}

// Edit controls need CR LF at the end of a line. Returns the text with CR LF, or with LF only if fUnixLines.
static LPTSTR ConvertLines(LPCTSTR lpszText, BOOL fUnixLines)
{
    LPTSTR lpszNew = (LPTSTR) malloc((lstrlen(lpszText) * (size_t) 2 + 1) * sizeof(TCHAR)), lpszTo = lpszNew;
    if (!lpszNew)
        return NULL;
    for ( ; *lpszText; ++lpszText) {
        if (*lpszText == TEXT('\r') && lpszText[1] == TEXT('\n'))
            continue;
        if (*lpszText == TEXT('\n') && !fUnixLines)
            *lpszTo++ = TEXT('\r');
        *lpszTo++ = *lpszText;
    }
    *lpszTo = 0;
    return lpszNew;
}

static void ShowFileError(HWND hwnd, LPCTSTR lpszPath, LPCTSTR lpszAction)
{
    TCHAR szReason[300], szMessage[700];
    if (!FormatMessage(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, GetLastError(), 0, szReason, 300, NULL))
        szReason[0] = 0;
    wsprintf(szMessage, TEXT("The file can't be %s.\n\n%s\n\n%s"), lpszAction, lpszPath, szReason);
    MessageBox(hwnd, szMessage, g_szTitle, MB_OK | MB_ICONERROR);
}

static LPDOCUMENT ReadDocument(HWND hwnd, LPCTSTR lpszPath)
{
    LPDOCUMENT lpDoc = NULL;
    HANDLE hFile = CreateFile(lpszPath, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
    LARGE_INTEGER size = { 0 };
    LPBYTE lpData = NULL;
    DWORD read = 0;

    if (hFile == INVALID_HANDLE_VALUE) {
        ShowFileError(hwnd, lpszPath, TEXT("opened"));
        return NULL;
    }
    if (GetFileSizeEx(hFile, &size) && size.QuadPart > 100 * 1024 * 1024)
        SetLastError(ERROR_FILE_TOO_LARGE);
    else if ((lpData = (LPBYTE) calloc((size_t) size.QuadPart + 2, 1)) != NULL && ReadFile(hFile, lpData, (DWORD) size.QuadPart, &read, NULL)) {
        int encoding = ENCODING_UTF8, skip = 0, length;
        LPTSTR lpszText, lpszLines;
        if (read >= 3 && lpData[0] == 0xef && lpData[1] == 0xbb && lpData[2] == 0xbf) {
            encoding = ENCODING_UTF8_BOM;
            skip = 3;
        } else if (read >= 2 && lpData[0] == 0xff && lpData[1] == 0xfe)
            encoding = ENCODING_UTF16;
        else if (read && !MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (LPCSTR) lpData, (int) read, NULL, 0))
            encoding = ENCODING_ANSI;

        if (encoding == ENCODING_UTF16)
            lpszText = CopyText((LPCWSTR) lpData + 1, read / 2 - 1);
        else {
            UINT codePage = encoding == ENCODING_ANSI ? CP_ACP : CP_UTF8;
            length = MultiByteToWideChar(codePage, 0, (LPCSTR) lpData + skip, (int) read - skip, NULL, 0);
            lpszText = (LPTSTR) calloc(length + 1, sizeof(TCHAR));
            if (lpszText)
                MultiByteToWideChar(codePage, 0, (LPCSTR) lpData + skip, (int) read - skip, lpszText, length);
        }
        lpszLines = lpszText ? ConvertLines(lpszText, FALSE) : NULL;
        if (lpszLines && (lpDoc = NewDocument(TEXT(""), TEXT(""))) != NULL) {
            free(lpDoc->lpszText);
            lpDoc->lpszText = lpszLines;
            lpDoc->encoding = encoding;
            lpDoc->fUnixLines = wcschr(lpszText, TEXT('\n')) && !wcsstr(lpszText, TEXT("\r\n"));
            SetPath(lpDoc, lpszPath);
        } else
            free(lpszLines);
        free(lpszText);
    }
    if (!lpDoc)
        ShowFileError(hwnd, lpszPath, TEXT("opened"));
    free(lpData);
    CloseHandle(hFile);
    return lpDoc;
}

static BOOL WriteDocument(HWND hwnd, LPDOCUMENT lpDoc, LPCTSTR lpszPath)
{
    static const BYTE bom8[] = { 0xef, 0xbb, 0xbf }, bom16[] = { 0xff, 0xfe };
    LPTSTR lpszText = GetDocumentText(lpDoc);
    LPTSTR lpszLines = lpszText ? ConvertLines(lpszText, lpDoc->fUnixLines) : NULL;
    int length = lpszLines ? lstrlen(lpszLines) : 0;
    LPBYTE lpData = NULL;
    DWORD size = 0, written;
    BOOL fOK = FALSE;
    HANDLE hFile;

    if (lpDoc->encoding == ENCODING_ANSI) {
        BOOL fLost = FALSE;
        size = WideCharToMultiByte(CP_ACP, 0, lpszLines, length, NULL, 0, NULL, &fLost);
        if (fLost)
            lpDoc->encoding = ENCODING_UTF8;    // the text has characters the old encoding doesn't have
    }
    if (lpDoc->encoding == ENCODING_UTF16) {
        size = length * sizeof(TCHAR);
        lpData = (LPBYTE) lpszLines;
    } else if (lpszLines) {
        UINT codePage = lpDoc->encoding == ENCODING_ANSI ? CP_ACP : CP_UTF8;
        size = WideCharToMultiByte(codePage, 0, lpszLines, length, NULL, 0, NULL, NULL);
        lpData = (LPBYTE) malloc(size + 1);
        if (lpData)
            WideCharToMultiByte(codePage, 0, lpszLines, length, (LPSTR) lpData, size, NULL, NULL);
    }

    if (lpData) {
        hFile = CreateFile(lpszPath, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile != INVALID_HANDLE_VALUE) {
            fOK = TRUE;
            if (lpDoc->encoding == ENCODING_UTF8_BOM)
                fOK = WriteFile(hFile, bom8, sizeof(bom8), &written, NULL);
            else if (lpDoc->encoding == ENCODING_UTF16)
                fOK = WriteFile(hFile, bom16, sizeof(bom16), &written, NULL);
            fOK = fOK && WriteFile(hFile, lpData, size, &written, NULL);
        }
        if (!fOK)
            ShowFileError(hwnd, lpszPath, TEXT("saved"));
        if (hFile != INVALID_HANDLE_VALUE)
            CloseHandle(hFile);
    }
    if (lpData != (LPBYTE) lpszLines)
        free(lpData);
    free(lpszLines);
    free(lpszText);
    return fOK;
}

/**********************************************************************/
/*                               Tabs                                 */
/**********************************************************************/

static BOOL IsEditorWindow(HWND hwnd)
{
    TCHAR szClass[40];
    DWORD idProcess = 0;
    GetWindowThreadProcessId(hwnd, &idProcess);
    return idProcess == GetCurrentProcessId() && GetClassName(hwnd, szClass, 40) && !lstrcmp(szClass, g_szClass);
}

static LPDOCUMENT GetDocument(HWND hwndTab, int index)
{
    SFTTABS_TAB Tab;
    if (index < 0 || !SftTabs_GetTabInfo(hwndTab, index, &Tab))
        return NULL;
    return (LPDOCUMENT) Tab.userData;
}

static LPDOCUMENT GetCurrentDocument(HWND hwndTab)
{
    return GetDocument(hwndTab, SftTabs_GetCurrentTab(hwndTab));
}

static int FindDocument(HWND hwndTab, LPDOCUMENT lpDoc)
{
    int i;
    for (i = SftTabs_GetCount(hwndTab) - 1; i >= 0 && GetDocument(hwndTab, i) != lpDoc; --i)
        ;
    return i;
}

// The tab shows the name of the file, its tooltip the complete path. An asterisk marks a document with unsaved changes.
static void UpdateLabel(HWND hwnd, HWND hwndTab, LPDOCUMENT lpDoc)
{
    TCHAR szLabel[2 * MAX_PATH + 2], szTitle[MAX_PATH + 40];
    LPTSTR lpszTo = szLabel;
    LPCTSTR p;
    int index = FindDocument(hwndTab, lpDoc);

    if (lpDoc->fModified)
        *lpszTo++ = TEXT('*');
    for (p = lpDoc->szName; *p; *lpszTo++ = *p++)
        if (*p == TEXT('&'))
            *lpszTo++ = TEXT('&');      // not an underlined letter
    *lpszTo = 0;
    SftTabs_SetTabLabel(hwndTab, index, szLabel);
    SftTabs_SetToolTip(hwndTab, index, lpDoc->szPath[0] ? lpDoc->szPath : TEXT("This document was never saved"));

    if (index == SftTabs_GetCurrentTab(hwndTab)) {
        wsprintf(szTitle, TEXT("%s - %s"), g_szTitle, lpDoc->szName);
        SetWindowText(hwnd, szTitle);
    }
}

// Sent by IsDialogMessage. The edit control wants all keys, so the Tab, Enter and Escape keys don't leave it.
static LRESULT CALLBACK EditProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR id, DWORD_PTR data)
{
    if (msg == WM_GETDLGCODE)
        return DLGC_WANTALLKEYS | DLGC_WANTCHARS;
    if (msg == WM_NCDESTROY)
        RemoveWindowSubclass(hwnd, EditProc, id);
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

// SftTabs/DLL calls this function to show or hide the page of a tab. The page of a document is an edit control.
HWND CALLBACK Page_Callback(BOOL fCreate, HWND hwndOwner, HWND hwndPage, HWND hwndTab)
{
    if (fCreate) {
        LPDOCUMENT lpDoc = GetCurrentDocument(hwndTab);
        HWND hwndEdit;
        if (hwndPage || !lpDoc)
            return NULL;                // the page exists and is shown again
        hwndEdit = CreateWindow(TEXT("EDIT"), lpDoc->lpszText,
            WS_CHILD | WS_VSCROLL | WS_TABSTOP | ES_MULTILINE | ES_WANTRETURN | ES_AUTOVSCROLL | ES_NOHIDESEL,
            0, 0, 0, 0, hwndOwner, (HMENU) IDC_EDIT, g_hInst, NULL);
        lpDoc->hwndEdit = hwndEdit;
        free(lpDoc->lpszText);
        lpDoc->lpszText = NULL;
        SetWindowSubclass(hwndEdit, EditProc, 1, 0);
        SendMessage(hwndEdit, WM_SETFONT, (WPARAM) GetProp(hwndOwner, TEXT("EditFont")), FALSE);
        Edit_LimitText(hwndEdit, 0);
        SendMessage(hwndEdit, EM_SETMODIFY, lpDoc->fModified, 0);
        SftDarkMode_ApplyToControl(hwndEdit);
        SftTabs_SetPageActive(hwndEdit, hwndTab, NULL);
        return hwndEdit;
    }
    if (hwndOwner)
        return hwndPage;                // another tab is current now, the page is kept
    DestroyWindow(hwndPage);            // the tab control is about to be destroyed
    return NULL;
}

// The menu of a tab moves it to a new window, which is on the desktop, as dragging it there does. A window's only tab
// doesn't need another window.
static void UpdateMoveCommand(HWND hwndTab)
{
    SftTabs_SetMoveTarget(hwndTab, GetDesktopWindow(), SftTabs_GetCount(hwndTab) > 1 ? TEXT("Move to New &Window") : NULL);
}

// Inserts a tab for the document (at the end if index is -1) and makes it the current tab.
static void AddDocument(HWND hwnd, LPDOCUMENT lpDoc, int index)
{
    HWND hwndTab = GetDlgItem(hwnd, IDC_TAB);
    SFTTABS_TAB Tab;

    if (!lpDoc)
        return;
    if (index < 0)
        index = SftTabs_GetCount(hwndTab);
    SftTabs_InsertTab(hwndTab, index, lpDoc->szName);
    SftTabs_GetTabInfo(hwndTab, index, &Tab);
    Tab.userData = (SFTTABS_DWORD_PTR) lpDoc;
    Tab.lpTabData = (SFTTABS_DWORD_PTR) Page_Callback;
    Tab.fHasCloseButton = TRUE;
    SftTabs_SetTabInfo(hwndTab, index, &Tab);
    if (index != SftTabs_GetCurrentTab(hwndTab))
        SftTabs_SetCurrentTab(hwndTab, index);
    else
        SftTabs_ActivatePage(hwnd, hwndTab, NULL, TRUE);    // the first tab is the current tab right away
    UpdateLabel(hwnd, hwndTab, lpDoc);
    UpdateMoveCommand(hwndTab);
    SetFocus(lpDoc->hwndEdit);
}

// Removes the tab of a document, which still exists afterwards. The window closes with its last tab.
static void RemoveDocument(HWND hwnd, LPDOCUMENT lpDoc)
{
    HWND hwndTab = GetDlgItem(hwnd, IDC_TAB);
    HWND hwndEdit = lpDoc->hwndEdit;
    int index = FindDocument(hwndTab, lpDoc);

    if (SftTabs_GetCount(hwndTab) == 1) {
        SFTTABS_TAB Tab;
        SftTabs_GetTabInfo(hwndTab, index, &Tab);
        Tab.userData = 0;
        SftTabs_SetTabInfo(hwndTab, index, &Tab);
        ShowWindow(hwnd, SW_HIDE);
        PostMessage(hwnd, WM_APP_CLOSEWINDOW, 0, 0);
        return;
    }
    if (index == SftTabs_GetCurrentTab(hwndTab))
        SftTabs_SetCurrentTab(hwndTab, index < SftTabs_GetCount(hwndTab) - 1 ? index + 1 : index - 1);
    SftTabs_DeleteTab(hwndTab, index);
    UpdateMoveCommand(hwndTab);
    if (hwndEdit)
        DestroyWindow(hwndEdit);
}

static void MoveDocument(HWND hwndFrom, LPDOCUMENT lpDoc, HWND hwndTo, int index)
{
    LPTSTR lpszText = GetDocumentText(lpDoc);
    DWORD start = 0, end = 0;

    if (!lpszText)
        return;
    if (lpDoc->hwndEdit)
        SendMessage(lpDoc->hwndEdit, EM_GETSEL, (WPARAM) &start, (LPARAM) &end);
    RemoveDocument(hwndFrom, lpDoc);
    lpDoc->hwndEdit = NULL;
    free(lpDoc->lpszText);
    lpDoc->lpszText = lpszText;
    AddDocument(hwndTo, lpDoc, index);
    Edit_SetSel(lpDoc->hwndEdit, start, end);
    Edit_ScrollCaret(lpDoc->hwndEdit);
    SetForegroundWindow(hwndTo);
}

/**********************************************************************/
/*                             Commands                               */
/**********************************************************************/

static HWND CreateEditorWindow(HWND hwndFrom, LPPOINT lpPoint);

static BOOL ChooseFile(HWND hwnd, BOOL fSave, LPTSTR lpszPath, int size)
{
    OPENFILENAME ofn = { sizeof(ofn) };
    ofn.hwndOwner = hwnd;
    ofn.lpstrFilter = TEXT("Text Files (*.txt)\0*.txt\0All Files (*.*)\0*.*\0");
    ofn.lpstrFile = lpszPath;
    ofn.nMaxFile = size;
    ofn.lpstrDefExt = TEXT("txt");
    ofn.Flags = OFN_EXPLORER | OFN_HIDEREADONLY | OFN_NOCHANGEDIR;
    if (fSave) {
        ofn.Flags |= OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;
        return GetSaveFileName(&ofn);
    }
    ofn.Flags |= OFN_ALLOWMULTISELECT | OFN_FILEMUSTEXIST;
    return GetOpenFileName(&ofn);
}

static void OpenPath(HWND hwnd, LPCTSTR lpszPath)
{
    HWND hwndTab = GetDlgItem(hwnd, IDC_TAB);
    int i;
    for (i = 0; i < SftTabs_GetCount(hwndTab); ++i) {
        if (!lstrcmpi(GetDocument(hwndTab, i)->szPath, lpszPath)) {
            SftTabs_SetCurrentTab(hwndTab, i);  // the file is already open
            return;
        }
    }
    AddDocument(hwnd, ReadDocument(hwnd, lpszPath), -1);
}

static void OpenFiles(HWND hwnd)
{
    static TCHAR szFiles[8000];
    LPTSTR lpszName;

    szFiles[0] = 0;
    if (!ChooseFile(hwnd, FALSE, szFiles, 8000))
        return;
    lpszName = szFiles + lstrlen(szFiles) + 1;
    if (!*lpszName)
        OpenPath(hwnd, szFiles);        // a single file
    for ( ; *lpszName; lpszName += lstrlen(lpszName) + 1) {
        TCHAR szPath[MAX_PATH];         // the folder comes first, then the names of the files
        if (PathCombine(szPath, szFiles, lpszName))
            OpenPath(hwnd, szPath);
    }
}

static BOOL SaveDocument(HWND hwnd, LPDOCUMENT lpDoc, BOOL fSaveAs)
{
    TCHAR szPath[MAX_PATH];

    lstrcpy(szPath, lpDoc->szPath[0] ? lpDoc->szPath : lpDoc->szName);
    if ((fSaveAs || !lpDoc->szPath[0]) && !ChooseFile(hwnd, TRUE, szPath, MAX_PATH))
        return FALSE;
    if (!WriteDocument(hwnd, lpDoc, szPath))
        return FALSE;
    SetPath(lpDoc, szPath);
    lpDoc->fModified = FALSE;
    if (lpDoc->hwndEdit)
        SendMessage(lpDoc->hwndEdit, EM_SETMODIFY, FALSE, 0);
    UpdateLabel(hwnd, GetDlgItem(hwnd, IDC_TAB), lpDoc);
    return TRUE;
}

// Returns FALSE if the user wants to keep the document open.
static BOOL CanClose(HWND hwnd, LPDOCUMENT lpDoc)
{
    TCHAR szMessage[MAX_PATH + 60];

    if (!lpDoc->fModified)
        return TRUE;
    SftTabs_SetCurrentTab(GetDlgItem(hwnd, IDC_TAB), FindDocument(GetDlgItem(hwnd, IDC_TAB), lpDoc));
    wsprintf(szMessage, TEXT("Do you want to save the changes to %s?"), lpDoc->szName);
    switch (MessageBox(hwnd, szMessage, g_szTitle, MB_YESNOCANCEL | MB_ICONWARNING)) {
    case IDYES:
        return SaveDocument(hwnd, lpDoc, FALSE);
    case IDNO:
        return TRUE;
    }
    return FALSE;
}

static void CloseDocument(HWND hwnd, LPDOCUMENT lpDoc)
{
    if (FindDocument(GetDlgItem(hwnd, IDC_TAB), lpDoc) >= 0 && CanClose(hwnd, lpDoc)) {
        RemoveDocument(hwnd, lpDoc);
        FreeDocument(lpDoc);
        SetFocus(hwnd);                 // on to the text of the current tab
    }
}

static BOOL CanCloseAll(HWND hwnd)
{
    HWND hwndTab = GetDlgItem(hwnd, IDC_TAB);
    int i;
    for (i = 0; i < SftTabs_GetCount(hwndTab); ++i)
        if (!CanClose(hwnd, GetDocument(hwndTab, i)))
            return FALSE;
    return TRUE;
}

static void OnCommand(HWND hwnd, int id)
{
    HWND hwndTab = GetDlgItem(hwnd, IDC_TAB);
    LPDOCUMENT lpDoc = GetCurrentDocument(hwndTab);
    int current = SftTabs_GetCurrentTab(hwndTab), count = SftTabs_GetCount(hwndTab);

    if (!lpDoc)
        return;
    switch (id) {
    case IDM_NEW:
        AddDocument(hwnd, NewDocument(NULL, TEXT("")), -1);
        break;
    case IDM_NEWWINDOW:
        AddDocument(CreateEditorWindow(hwnd, NULL), NewDocument(NULL, TEXT("")), -1);
        break;
    case IDM_OPEN:
        OpenFiles(hwnd);
        break;
    case IDM_SAVE:
    case IDM_SAVEAS:
        SaveDocument(hwnd, lpDoc, id == IDM_SAVEAS);
        break;
    case IDM_CLOSETAB:
        CloseDocument(hwnd, lpDoc);
        break;
    case IDM_EXIT:
        PostMessage(hwnd, WM_CLOSE, 0, 0);
        break;
    case IDM_UNDO:
        SendMessage(lpDoc->hwndEdit, WM_UNDO, 0, 0);
        break;
    case IDM_CUT:
        SendMessage(lpDoc->hwndEdit, WM_CUT, 0, 0);
        break;
    case IDM_COPY:
        SendMessage(lpDoc->hwndEdit, WM_COPY, 0, 0);
        break;
    case IDM_PASTE:
        SendMessage(lpDoc->hwndEdit, WM_PASTE, 0, 0);
        break;
    case IDM_SELECTALL:
        Edit_SetSel(lpDoc->hwndEdit, 0, -1);
        break;
    case IDM_NEXTTAB:
    case IDM_PREVIOUSTAB:
        SftTabs_SetCurrentTab(hwndTab, (current + (id == IDM_NEXTTAB ? 1 : count - 1)) % count);
        break;
    case IDM_SELECTTABS:
        SetFocus(GetFocus() == hwndTab ? lpDoc->hwndEdit : hwndTab);
        break;
    case IDM_MOVELEFT:
        SftTabs_MoveTab(hwndTab, current, current - 1);
        break;
    case IDM_MOVERIGHT:
        SftTabs_MoveTab(hwndTab, current, current + 2); // in front of the tab after the next one
        break;
    case IDM_MOVETOWINDOW:
        if (count > 1)
            MoveDocument(hwnd, lpDoc, CreateEditorWindow(hwnd, NULL), -1);
        break;
    }
}

static void OnInitMenu(HWND hwnd, HMENU hMenu)
{
    HWND hwndTab = GetDlgItem(hwnd, IDC_TAB);
    LPDOCUMENT lpDoc = GetCurrentDocument(hwndTab);
    int current = SftTabs_GetCurrentTab(hwndTab), count = SftTabs_GetCount(hwndTab);
    DWORD start = 0, end = 0;

    if (!lpDoc)
        return;
    SendMessage(lpDoc->hwndEdit, EM_GETSEL, (WPARAM) &start, (LPARAM) &end);
    EnableMenuItem(hMenu, IDM_UNDO, SendMessage(lpDoc->hwndEdit, EM_CANUNDO, 0, 0) ? MF_ENABLED : MF_GRAYED);
    EnableMenuItem(hMenu, IDM_CUT, start != end ? MF_ENABLED : MF_GRAYED);
    EnableMenuItem(hMenu, IDM_COPY, start != end ? MF_ENABLED : MF_GRAYED);
    EnableMenuItem(hMenu, IDM_PASTE, IsClipboardFormatAvailable(CF_UNICODETEXT) ? MF_ENABLED : MF_GRAYED);
    EnableMenuItem(hMenu, IDM_NEXTTAB, count > 1 ? MF_ENABLED : MF_GRAYED);
    EnableMenuItem(hMenu, IDM_PREVIOUSTAB, count > 1 ? MF_ENABLED : MF_GRAYED);
    EnableMenuItem(hMenu, IDM_MOVELEFT, current > 0 ? MF_ENABLED : MF_GRAYED);
    EnableMenuItem(hMenu, IDM_MOVERIGHT, current < count - 1 ? MF_ENABLED : MF_GRAYED);
    EnableMenuItem(hMenu, IDM_MOVETOWINDOW, count > 1 ? MF_ENABLED : MF_GRAYED);
}

/**********************************************************************/
/*                        Tab Control Events                          */
/**********************************************************************/

static void OnTabNotify(HWND hwnd, HWND hwndTab, int code)
{
    static BOOL s_fFocusOnPage;         // the input focus follows from one page to the next
    LPDOCUMENT lpDoc = GetCurrentDocument(hwndTab);

    switch (code) {
    case SFTTABSN_SWITCHING:
        // Ctrl+Tab moves the input focus to the tab control before it switches
        s_fFocusOnPage = GetKeyState(VK_CONTROL) < 0 || (lpDoc && GetFocus() == lpDoc->hwndEdit);
        if (!SftTabs_DeactivatePage(hwnd, hwndTab))
            SendMessage(hwndTab, WM_CANCELMODE, 0, 0);
        break;
    case SFTTABSN_SWITCHED:
        SftTabs_ActivatePage(hwnd, hwndTab, NULL, FALSE);
        if (lpDoc) {
            UpdateLabel(hwnd, hwndTab, lpDoc);
            if (s_fFocusOnPage)
                SetFocus(lpDoc->hwndEdit);
        }
        break;

    case SFTTABSN_LBUTTONDBLCLK:        // next to the last tab
        PostMessage(hwnd, WM_COMMAND, IDM_NEW, 0);
        break;
    case SFTTABSN_LBUTTONDOWN_IMAGE2:   // a tab's close button
    case SFTTABSN_LBUTTONDBLCLK_IMAGE2:
        PostMessage(hwnd, WM_APP_CLOSETAB, 0, (LPARAM) GetDocument(hwndTab, SftTabs_GetNextTab(hwndTab)));
        SendMessage(hwndTab, WM_CANCELMODE, 0, 0);  // the click doesn't switch to another tab
        break;
    case SFTTABSN_MBUTTONDOWN: {
        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hwndTab, &pt);
        PostMessage(hwnd, WM_APP_CLOSETAB, 0, (LPARAM) GetDocument(hwndTab, SftTabs_HitTest(hwndTab, pt.x, pt.y)));
        break;
     }

    case SFTTABSN_DRAGMOVE: {
        SFTTABS_DRAGINFO dragInfo;
        SftTabs_GetDragInfo(hwndTab, &dragInfo);
        if (dragInfo.targetWindow != hwndTab && SftTabs_GetCount(hwndTab) == 1 && !IsEditorWindow(GetAncestor(dragInfo.targetWindow, GA_ROOT))) {
            dragInfo.targetAllowed = FALSE;     // a window's only tab doesn't need another window
            SftTabs_SetDragInfo(hwndTab, &dragInfo);
        }
        break;
     }
    case SFTTABSN_DRAGDROP: {
        SFTTABS_DRAGINFO dragInfo;
        HWND hwndTarget;
        SftTabs_GetDragInfo(hwndTab, &dragInfo);
        hwndTarget = GetAncestor(dragInfo.targetWindow, GA_ROOT);
        if (!dragInfo.targetAllowed)
            break;
        lpDoc = GetDocument(hwndTab, dragInfo.reorderTab);
        if (dragInfo.targetWindow == hwndTab)
            SftTabs_MoveTab(hwndTab, dragInfo.reorderTab, dragInfo.targetTab);
        else if (hwndTarget != hwnd && IsEditorWindow(hwndTarget))
            MoveDocument(hwnd, lpDoc, hwndTarget, dragInfo.targetIsTabControl ? dragInfo.targetTab : -1);
        else if (SftTabs_GetCount(hwndTab) > 1)
            MoveDocument(hwnd, lpDoc, CreateEditorWindow(hwnd, dragInfo.targetWindow == GetDesktopWindow() ? NULL : &dragInfo.targetCursorPoint), -1);
        break;
     }
    }
}

/**********************************************************************/
/*                          Initialization                            */
/**********************************************************************/

static void InitTabs(HWND hwnd)
{
    HWND hwndTab = CreateWindow(TEXT(SFTTABS_CLASS), TEXT(""), WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_CLIPSIBLINGS, 0, 0, 0, 0,
        hwnd, (HMENU) IDC_TAB, g_hInst, NULL);
    SFTTABS_CONTROL Ctl;

    SftTabs_SetVersion(hwndTab, SFTTABS_7_0);
    SftTabs_SetImageScaling(hwndTab, SFTTABS_IMAGESCALING_STRETCH);
    SftTabs_SetAccessibleName(hwndTab, TEXT("Documents"));
    SftTabs_SetCommandKeys(hwndTab, SFTTABS_KEY_DEFAULT | SFTTABS_KEY_CLOSEINPAGE);
    SftTabs_SetTabMenu(hwndTab, TRUE);
    SftTabs_GetControlInfo(hwndTab, &Ctl);
    Ctl.style = SFTTABSSTYLE_MODERN_I;
    Ctl.nRows = 1;
    Ctl.fScrollable = TRUE;
    Ctl.fCondScrollButtons = TRUE;
    Ctl.buttonStyle = BMBUTTONSTYLE_THEME_SCROLL;
    Ctl.fClientArea = TRUE;
    Ctl.fDialog = TRUE;
    Ctl.fAllowThemes = TRUE;
    Ctl.fUseExactRegion = TRUE;
    Ctl.fNoTruncatePattern = TRUE;
    Ctl.fToolTips = TRUE;
    Ctl.fFlyby = TRUE;
    Ctl.fShowFocusRectangle = TRUE;
    Ctl.fReorder = TRUE;
    Ctl.fDragDrop = TRUE;               // to other windows
    Ctl.nDarkMode = SFTTABS_DARKMODE_AUTO;
    Ctl.nHighContrastMode = SFTTABS_HIGHCONTRAST_AUTO;
    SftTabs_SetControlInfo(hwndTab, &Ctl);
}

// Creates the fonts for the DPI of the monitor that shows the window.
static void SetFonts(HWND hwnd)
{
    HWND hwndTab = GetDlgItem(hwnd, IDC_TAB);
    HFONT hOldFont = (HFONT) GetProp(hwnd, TEXT("TabFont")), hOldEditFont = (HFONT) GetProp(hwnd, TEXT("EditFont"));
    HFONT hFont, hEditFont;
    NONCLIENTMETRICS ncm = { sizeof(ncm) };
    LOGFONT lf = { 0 };
    HDC hDC = GetDC(NULL);
    int dpi = SftTabs_GetDPI(hwndTab), systemDpi = GetDeviceCaps(hDC, LOGPIXELSY), i;

    ReleaseDC(NULL, hDC);
    SystemParametersInfo(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0);
    ncm.lfMessageFont.lfHeight = MulDiv(ncm.lfMessageFont.lfHeight, dpi, systemDpi);
    hFont = CreateFontIndirect(&ncm.lfMessageFont);
    lf.lfHeight = -MulDiv(11, dpi, 72);
    lf.lfCharSet = DEFAULT_CHARSET;
    lf.lfPitchAndFamily = FIXED_PITCH | FF_MODERN;
    lstrcpy(lf.lfFaceName, TEXT("Consolas"));
    hEditFont = CreateFontIndirect(&lf);

    SetProp(hwnd, TEXT("TabFont"), hFont);
    SetProp(hwnd, TEXT("EditFont"), hEditFont);
    SendMessage(hwndTab, WM_SETFONT, (WPARAM) hFont, TRUE);
    for (i = 0; i < SftTabs_GetCount(hwndTab); ++i) {
        LPDOCUMENT lpDoc = GetDocument(hwndTab, i);
        if (lpDoc && lpDoc->hwndEdit)
            SendMessage(lpDoc->hwndEdit, WM_SETFONT, (WPARAM) hEditFont, TRUE);
    }
    if (hOldFont)
        DeleteObject(hOldFont);
    if (hOldEditFont)
        DeleteObject(hOldEditFont);
}

static void AddFirstDocuments(HWND hwnd)
{
    AddDocument(hwnd, NewDocument(TEXT("Welcome"),
        TEXT("Every tab of this window is a document, and its page is an edit control.\r\n\r\n")
        TEXT("- Drag a tab to move it. Drop it on another window of this editor to move the document there, or anywhere else to give it a window of its own. ")
        TEXT("The Tabs menu does the same with the keyboard.\r\n")
        TEXT("- Click a tab's close button, click the tab with the middle mouse button or press Ctrl+W to close it.\r\n")
        TEXT("- Click a tab with the right mouse button for its menu.\r\n")
        TEXT("- Double-click next to the last tab or press Ctrl+N to start a new document.\r\n")
        TEXT("- Press Ctrl+Tab to go to the next tab, and F6 to go from the text to the tabs and back.\r\n")
        TEXT("- Drop files on the window to open them.\r\n")), -1);
    AddDocument(hwnd, NewDocument(TEXT("Release checklist"),
        TEXT("Freeze the translations\r\nBuild the installer\r\nInstall it on a clean computer\r\nUpdate the product page\r\nTell the support team\r\n")), -1);
    AddDocument(hwnd, NewDocument(TEXT("Meeting notes"),
        TEXT("Marketing, Tuesday\r\n\r\nAnna presents the new brochure.\r\nThe trade show booth is booked.\r\nNext meeting: in two weeks.\r\n")), -1);
    SftTabs_SetCurrentTab(GetDlgItem(hwnd, IDC_TAB), 0);
}

/**********************************************************************/
/*                           Window Proc                              */
/**********************************************************************/

LRESULT CALLBACK EditorWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    HWND hwndTab = GetDlgItem(hwnd, IDC_TAB);
    LRESULT lResult;

    switch (msg) {
    case WM_CREATE:
        ++g_windows;
        InitTabs(hwnd);
        SetFonts(hwnd);
        SftDarkMode_ApplyToWindow(hwnd);
        SftTabs_RegisterWindow(hwnd);   // for Ctrl+Tab
        DragAcceptFiles(hwnd, TRUE);
        return 0;

    case WM_DESTROY: {
        int i;
        SftTabs_UnregisterWindow(hwnd);
        for (i = 0; i < SftTabs_GetCount(hwndTab); ++i) {
            LPDOCUMENT lpDoc = GetDocument(hwndTab, i);
            if (lpDoc)
                FreeDocument(lpDoc);
        }
        SftTabs_Destroy(hwnd, hwndTab); // destroys the pages
        DeleteObject(RemoveProp(hwnd, TEXT("TabFont")));
        DeleteObject(RemoveProp(hwnd, TEXT("EditFont")));
        if (--g_windows == 0)
            PostQuitMessage(0);
        return 0;
     }

    case WM_ERASEBKGND:                 // next to the tabs
        if (SftDarkMode_IsActive()) {
            RECT rect;
            GetClientRect(hwnd, &rect);
            SetDCBrushColor((HDC) wParam, SFTDARKMODE_BG_COLOR);
            FillRect((HDC) wParam, &rect, (HBRUSH) GetStockObject(DC_BRUSH));
            return 1;
        }
        break;

    case WM_SIZE:
        MoveWindow(hwndTab, 0, 0, LOWORD(lParam), HIWORD(lParam), TRUE);
        return 0;

    case WM_DPICHANGED: {
        LPRECT lpRect = (LPRECT) lParam;
        SetWindowPos(hwnd, NULL, lpRect->left, lpRect->top, lpRect->right - lpRect->left, lpRect->bottom - lpRect->top, SWP_NOZORDER | SWP_NOACTIVATE);
        SetFonts(hwnd);
        return 0;
     }

    case WM_SETFOCUS: {
        LPDOCUMENT lpDoc = GetCurrentDocument(hwndTab);
        SetFocus(lpDoc && lpDoc->hwndEdit ? lpDoc->hwndEdit : hwndTab);
        return 0;
     }
    case WM_ACTIVATE: {
        // the control that had the input focus gets it back when the window is active again
        static const TCHAR szFocus[] = TEXT("LastFocus");
        if (LOWORD(wParam) == WA_INACTIVE)
            SetProp(hwnd, szFocus, GetFocus());
        else if (IsChild(hwnd, (HWND) GetProp(hwnd, szFocus)))
            SetFocus((HWND) GetProp(hwnd, szFocus));
        else
            break;
        return 0;
     }

    case WM_NEXTDLGCTL:                 // sent by IsDialogMessage
        SetFocus(LOWORD(lParam) ? (HWND) wParam : GetNextDlgTabItem(hwnd, GetFocus(), (BOOL) wParam));
        return 0;

    case WM_INITMENUPOPUP:
        OnInitMenu(hwnd, (HMENU) wParam);
        break;

    case WM_COMMAND:
        if ((HWND) lParam == hwndTab && hwndTab)
            OnTabNotify(hwnd, hwndTab, HIWORD(wParam));
        else if (LOWORD(wParam) == IDC_EDIT) {
            LPDOCUMENT lpDoc = GetCurrentDocument(hwndTab);
            if (HIWORD(wParam) == EN_CHANGE && lpDoc && lpDoc->hwndEdit == (HWND) lParam) {
                BOOL fModified = (BOOL) SendMessage(lpDoc->hwndEdit, EM_GETMODIFY, 0, 0);
                if (fModified != lpDoc->fModified) {
                    lpDoc->fModified = fModified;
                    UpdateLabel(hwnd, hwndTab, lpDoc);
                }
            }
        } else if (!lParam)
            OnCommand(hwnd, LOWORD(wParam));
        return 0;

    case WM_DROPFILES: {
        HDROP hDrop = (HDROP) wParam;
        TCHAR szPath[MAX_PATH];
        UINT i;
        for (i = 0; DragQueryFile(hDrop, i, szPath, MAX_PATH); ++i)
            OpenPath(hwnd, szPath);
        DragFinish(hDrop);
        return 0;
     }

    case WM_APP_CLOSETAB:
        CloseDocument(hwnd, (LPDOCUMENT) lParam);
        return 0;
    case WM_APP_CLOSEWINDOW:
        DestroyWindow(hwnd);
        return 0;
    case WM_CLOSE:
        if (CanCloseAll(hwnd))
            DestroyWindow(hwnd);
        return 0;
    case WM_QUERYENDSESSION:
        return CanCloseAll(hwnd);
    }

    if (SftTabs_HandleWindowMessage(hwnd, msg, wParam, lParam, &lResult))
        return lResult;
    if (SftDarkMode_HandleWindowMessage(hwnd, msg, wParam, lParam, &lResult))
        return lResult;
    if (SftDarkMode_HandleMenuMessage(hwnd, msg, wParam, lParam, &lResult))
        return lResult;
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

// Creates a window without documents, at a point of the screen or next to another window.
static HWND CreateEditorWindow(HWND hwndFrom, LPPOINT lpPoint)
{
    HWND hwnd = CreateWindow(g_szClass, g_szTitle, WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        NULL, NULL, g_hInst, NULL);

    if (hwndFrom) {
        RECT rect;
        int offset = MulDiv(24, SftTabs_GetDPI(GetDlgItem(hwndFrom, IDC_TAB)), 96);
        WINDOWPLACEMENT placement = { sizeof(placement) };
        GetWindowPlacement(hwndFrom, &placement);
        rect = placement.rcNormalPosition;
        if (lpPoint)
            SetWindowPos(hwnd, NULL, lpPoint->x - 2 * offset, lpPoint->y - offset, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        else
            SetWindowPos(hwnd, NULL, rect.left + offset, rect.top + offset, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        SetWindowPos(hwnd, NULL, 0, 0, MulDiv(rect.right - rect.left, SftTabs_GetDPI(GetDlgItem(hwnd, IDC_TAB)), SftTabs_GetDPI(GetDlgItem(hwndFrom, IDC_TAB))),
            MulDiv(rect.bottom - rect.top, SftTabs_GetDPI(GetDlgItem(hwnd, IDC_TAB)), SftTabs_GetDPI(GetDlgItem(hwndFrom, IDC_TAB))),
            SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        ShowWindow(hwnd, SW_SHOW);
    } else {
        int dpi = SftTabs_GetDPI(GetDlgItem(hwnd, IDC_TAB));
        SetWindowPos(hwnd, NULL, 0, 0, MulDiv(760, dpi, 96), MulDiv(500, dpi, 96), SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
    return hwnd;
}

/**********************************************************************/
/*                              WinMain                               */
/**********************************************************************/

int PASCAL WinMain(HINSTANCE hinst, HINSTANCE hinstPrev, LPSTR lpszCmdLine, int cmdShow)
{
    WNDCLASS wc = { 0 };
    HACCEL hAccel;
    HWND hwnd;
    MSG msg;
    LPWSTR* lpszArguments;
    int i, count = 0;

    g_hInst = hinst;

    CoInitialize(NULL);
    SftDarkMode_Init();                 /* Dark mode support */
    SftTabs_RegisterApp(hinst);         /* Register with SftTabs/DLL */

    wc.lpfnWndProc = EditorWndProc;
    wc.hInstance = hinst;
    wc.hIcon = LoadIcon(hinst, MAKEINTRESOURCE(IDI_APP));
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH) (COLOR_BTNFACE + 1);
    wc.lpszMenuName = MAKEINTRESOURCE(IDR_MENU);
    wc.lpszClassName = g_szClass;
    RegisterClass(&wc);

    hwnd = CreateEditorWindow(NULL, NULL);
    lpszArguments = CommandLineToArgvW(GetCommandLine(), &count);
    for (i = 1; i < count; ++i)
        OpenPath(hwnd, lpszArguments[i]);
    LocalFree(lpszArguments);
    if (SftTabs_GetCount(GetDlgItem(hwnd, IDC_TAB)) == 0)
        AddFirstDocuments(hwnd);
    ShowWindow(hwnd, cmdShow);

    hAccel = LoadAccelerators(hinst, MAKEINTRESOURCE(IDR_ACCELERATORS));
    while (GetMessage(&msg, NULL, 0, 0) > 0) {
        HWND hwndTop = msg.hwnd ? GetAncestor(msg.hwnd, GA_ROOT) : NULL;
        if (hwndTop && IsEditorWindow(hwndTop)) {
            if (TranslateAccelerator(hwndTop, hAccel, &msg))
                continue;
            // SftTabs/DLL sees Ctrl+Tab in the messages that IsDialogMessage handles
            if (IsDialogMessage(hwndTop, &msg))
                continue;
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    SftTabs_UnregisterApp(hinst);       /* Unregister from SftTabs/DLL */
    CoUninitialize();

    return (int) msg.wParam;
}
