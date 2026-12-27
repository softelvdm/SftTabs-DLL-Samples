/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/
/* SftTabs/DLL 7.0 sample. Guide: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0.txt, API reference: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0-reference.txt - see AGENTS.md. */

#include "stdafx.h"
#include "Pages.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

static const struct { LPCTSTR lpszName; double size; } g_folders[FOLDERS] = {
    { _T("Documents"), 4.2 }, { _T("Pictures"), 18.6 }, { _T("Music"), 7.9 }, { _T("Desktop"), 0.3 },
};
static LPCTSTR g_frequencies[] = { _T("Every day"), _T("Every week"), _T("Every month") };
static LPCTSTR g_times[] = { _T("6:00 AM"), _T("12:00 PM"), _T("6:00 PM"), _T("11:00 PM") };

/////////////////////////////////////////////////////////////////////////////
// CWizardPage dialog. CSftTabsPage calls UpdateData when the user leaves a page, which saves its entries.

CWizardPage::CWizardPage(UINT id, LPCTSTR lpszTitle, BACKUP& backup, CWnd* pParent) : CSftTabsPage(id, pParent), m_backup(backup)
{
    m_lpszTitle = lpszTitle;
}

// The page is created when it is shown for the first time.
BOOL CWizardPage::OnInitDialog()
{
    CSftTabsPage::OnInitDialog();
    SftDarkMode_ApplyToDialog(m_hWnd);
    return FALSE;                       // the dialog sets the input focus
}

BOOL CWizardPage::ActivatePage(CWnd* pParent, CSftTabs* pTabCtl)
{
    BOOL fResult = CSftTabsPage::ActivatePage(pParent, pTabCtl);
    OnShow();
    return fResult;
}

BOOL CWizardPage::OnCommand(WPARAM wParam, LPARAM lParam)
{
    BOOL fResult = CSftTabsPage::OnCommand(wParam, lParam);
    if (lParam && HIWORD(wParam) == BN_CLICKED) {
        UpdateData(TRUE);
        SetModified();                  // tells the dialog, which updates the steps
    }
    return fResult;
}

BOOL CWizardPage::FailEdit(int id, LPCTSTR lpszMessage)
{
    CEdit* pEdit = (CEdit*) GetDlgItem(id);
    pEdit->SetFocus();
    pEdit->ShowBalloonTip(L"An entry is missing", CStringW(lpszMessage), TTI_WARNING);
    return FALSE;
}

/////////////////////////////////////////////////////////////////////////////
// CNamePage

void CNamePage::DoDataExchange(CDataExchange* pDX)
{
    CWizardPage::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_NAME, m_backup.strName);
}

BOOL CNamePage::IsComplete()
{
    return !m_backup.strName.IsEmpty() || FailEdit(IDC_NAME, _T("Enter a name for the backup."));
}

/////////////////////////////////////////////////////////////////////////////
// CFilesPage

BEGIN_MESSAGE_MAP(CFilesPage, CWizardPage)
    ON_CONTROL_RANGE(BN_CLICKED, IDC_FOLDER1, IDC_FOLDER4, OnFolder)
END_MESSAGE_MAP()

void CFilesPage::DoDataExchange(CDataExchange* pDX)
{
    CWizardPage::DoDataExchange(pDX);
    for (int i = 0; i < FOLDERS; ++i)
        DDX_Check(pDX, IDC_FOLDER1 + i, m_backup.fFolders[i]);
}

void CFilesPage::OnShow()
{
    CString strText;
    double size = 0;
    for (int i = 0; i < FOLDERS; ++i)
        if (m_backup.fFolders[i])
            size += g_folders[i].size;
    strText.Format(_T("Space needed: %.1f GB"), size);
    SetDlgItemText(IDC_TOTAL, strText);
}

void CFilesPage::OnFolder(UINT id)
{
    UpdateData(TRUE);
    OnShow();
}

BOOL CFilesPage::IsComplete()
{
    for (int i = 0; i < FOLDERS; ++i)
        if (m_backup.fFolders[i])
            return TRUE;
    AfxMessageBox(_T("Select at least one folder."), MB_OK | MB_ICONEXCLAMATION);
    GetDlgItem(IDC_FOLDER1)->SetFocus();
    return FALSE;
}

/////////////////////////////////////////////////////////////////////////////
// CDestinationPage

void CDestinationPage::DoDataExchange(CDataExchange* pDX)
{
    CWizardPage::DoDataExchange(pDX);
    DDX_Radio(pDX, IDC_DRIVE, m_backup.destination);
    DDX_Text(pDX, IDC_FOLDER, m_backup.strFolder);
    DDX_Check(pDX, IDC_REPEAT, m_backup.fRepeat);
}

BOOL CDestinationPage::IsComplete()
{
    return !m_backup.strFolder.IsEmpty() || FailEdit(IDC_FOLDER, _T("Enter the folder for the backup."));
}

/////////////////////////////////////////////////////////////////////////////
// CSchedulePage

BOOL CSchedulePage::OnInitDialog()
{
    for (LPCTSTR lpszText : g_frequencies)      // before the base class selects an item
        ((CComboBox*) GetDlgItem(IDC_FREQUENCY))->AddString(lpszText);
    for (LPCTSTR lpszText : g_times)
        ((CComboBox*) GetDlgItem(IDC_TIME))->AddString(lpszText);
    return CWizardPage::OnInitDialog();
}

void CSchedulePage::DoDataExchange(CDataExchange* pDX)
{
    CWizardPage::DoDataExchange(pDX);
    DDX_CBIndex(pDX, IDC_FREQUENCY, m_backup.frequency);
    DDX_CBIndex(pDX, IDC_TIME, m_backup.time);
    DDX_Check(pDX, IDC_KEEP, m_backup.fKeepTen);
}

/////////////////////////////////////////////////////////////////////////////
// CSummaryPage

void CSummaryPage::OnShow()
{
    CString strText, strFolders;

    for (int i = 0; i < FOLDERS; ++i) {
        if (m_backup.fFolders[i]) {
            if (!strFolders.IsEmpty())
                strFolders += _T(", ");
            strFolders += g_folders[i].lpszName;
        }
    }
    strText.Format(_T("Name: %s\n\nFolders: %s\n\nDestination: %s (%s)\n\nSchedule: "), (LPCTSTR) m_backup.strName, (LPCTSTR) strFolders,
        (LPCTSTR) m_backup.strFolder, m_backup.destination == 0 ? _T("external drive") : _T("network"));
    if (m_backup.fRepeat)
        strText.AppendFormat(_T("%s at %s%s"), g_frequencies[m_backup.frequency], g_times[m_backup.time], m_backup.fKeepTen ? _T(", keep ten backups") : _T(""));
    else
        strText += _T("once, right away");
    SetDlgItemText(IDC_SUMMARY, strText);
}
