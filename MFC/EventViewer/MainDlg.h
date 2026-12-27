/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "resource.h"
#include "DialogLayout.h"

#define PAGES   7

/////////////////////////////////////////////////////////////////////////////
// CEventList list view

class CEventList : public CListCtrl
{
public:
    void Init();
    void ApplyColors();
    void SizeColumns();

protected:
    virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
};

/////////////////////////////////////////////////////////////////////////////
// CTabPage dialog, the page of a tab

class CTabPage : public CSftTabsPage
{
public:
    CTabPage(int page, CWnd* pParent);

    enum { IDD = IDD_PAGE };
    int m_page;                         // index in the table of pages
    BOOL m_fReviewComplete;

    virtual BOOL AllowSwitch();

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();

    afx_msg void OnComplete();
    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
// CMainDlg dialog

class CMainDlg : public CSftTabsDialog
{
public:
    CMainDlg(CWnd* pParent = NULL);

    enum { IDD = IDD_MAIN };
    CSftTabs m_Tab;
    CEventList m_Events;

protected:
    HICON m_hIcon;
    CDialogLayout m_Layout;
    HICON m_hIcons[PAGES];
    CString m_strLastEvent;             // the last event logged, so repeated events are collapsed
    BOOL m_fLastEventDup;

    CTabPage* GetPage(int index);
    BOOL IsSwitchRefused();
    void AddEvent(LPCTSTR lpszTitle, LPCTSTR lpszData);
    void ClearEvents();
    CString TabName(int index);
    void LogNotification(int code);
    void SetTabIcons();
    void SetHidden(int index, BOOL fHidden);
    void CloseTab(int index);
    void InitTabs();

    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual void OnOK();
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);

    afx_msg void OnClear();
    afx_msg void OnRestoreTabs();
    afx_msg void OnTabSwitching();
    afx_msg void OnTabCloseButton();
    afx_msg void OnCloseButton();
    afx_msg void OnMinimizeButton();
    afx_msg void OnRestoreButton();
    afx_msg void OnTabDropped();
    afx_msg void OnTabDpiChanged();
    afx_msg void OnDestroy();
    afx_msg void OnSize(UINT type, int cx, int cy);
    afx_msg void OnGetMinMaxInfo(MINMAXINFO* lpInfo);
    afx_msg LRESULT OnDpiChanged(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnAppLayout(WPARAM wParam, LPARAM lParam);
    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
