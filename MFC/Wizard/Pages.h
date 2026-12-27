/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#pragma once

#include "resource.h"

#define FOLDERS     4

struct BACKUP {
    CString strName;
    BOOL fFolders[FOLDERS];
    int destination;                    // 0 external drive, 1 network
    CString strFolder;
    BOOL fRepeat;                       // the Schedule page is used
    int frequency, time;
    BOOL fKeepTen;
};

/////////////////////////////////////////////////////////////////////////////
// CWizardPage dialog, the base class of all pages

class CWizardPage : public CSftTabsPage
{
public:
    CWizardPage(UINT id, LPCTSTR lpszTitle, BACKUP& backup, CWnd* pParent);

    LPCTSTR m_lpszTitle;

    virtual void OnShow() { }           // the page is about to be shown
    virtual BOOL IsComplete() { return TRUE; }  // FALSE if an entry is missing
    virtual BOOL ActivatePage(CWnd* pParent, CSftTabs* pTabCtl);

protected:
    BACKUP& m_backup;                   // shared by all pages

    BOOL FailEdit(int id, LPCTSTR lpszMessage);

    virtual BOOL OnInitDialog();
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
};

/////////////////////////////////////////////////////////////////////////////
// The pages

class CNamePage : public CWizardPage
{
public:
    CNamePage(BACKUP& backup, CWnd* pParent) : CWizardPage(IDD_NAME, _T("Name"), backup, pParent) { }
    virtual BOOL IsComplete();

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
};

class CFilesPage : public CWizardPage
{
public:
    CFilesPage(BACKUP& backup, CWnd* pParent) : CWizardPage(IDD_FILES, _T("Files"), backup, pParent) { }
    virtual void OnShow();
    virtual BOOL IsComplete();

protected:
    virtual void DoDataExchange(CDataExchange* pDX);

    afx_msg void OnFolder(UINT id);
    DECLARE_MESSAGE_MAP()
};

class CDestinationPage : public CWizardPage
{
public:
    CDestinationPage(BACKUP& backup, CWnd* pParent) : CWizardPage(IDD_DESTINATION, _T("Destination"), backup, pParent) { }
    virtual BOOL IsComplete();

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
};

class CSchedulePage : public CWizardPage
{
public:
    CSchedulePage(BACKUP& backup, CWnd* pParent) : CWizardPage(IDD_SCHEDULE, _T("Schedule"), backup, pParent) { }

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
};

class CSummaryPage : public CWizardPage
{
public:
    CSummaryPage(BACKUP& backup, CWnd* pParent) : CWizardPage(IDD_SUMMARY, _T("Summary"), backup, pParent) { }
    virtual void OnShow();
};

/////////////////////////////////////////////////////////////////////////////
