/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "resource.h"
#include "DialogLayout.h"

#define PAGES       8
#define ROWS        9

// One tab and its page. The columns of a row are separated by tab characters.
struct PAGE {
    LPCTSTR lpszLabel;
    LPCTSTR lpszMultiline;              // the label in two lines
    LPCTSTR lpszToolTip;
    SHSTOCKICONID icon;
    COLORREF color;
    LPCTSTR lpszColumns;
    LPCTSTR lpszRows[ROWS];
};

/////////////////////////////////////////////////////////////////////////////
// CPageList list view

class CPageList : public CListCtrl
{
public:
    void Fill(const PAGE* pPage);
    void SizeColumns();
    void ApplyColors();

protected:
    virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
};

/////////////////////////////////////////////////////////////////////////////
// CTabPage dialog, the page of a tab

class CTabPage : public CSftTabsPage
{
public:
    CTabPage(const PAGE* pPage, CWnd* pParent);

    enum { IDD = IDD_PAGE };
    const PAGE* m_pPage;
    CPageList m_List;

    void ApplyDarkMode();

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

    afx_msg void OnSize(UINT type, int cx, int cy);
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

protected:
    HICON m_hIcon;
    CDialogLayout m_Layout;
    HICON m_hIcons[PAGES];
    LPSFTTABS_STYLETABLEA m_lpStyles;   // all tab styles

    CTabPage* GetPage(int index);
    BOOL IsChecked(int id);
    int GetChoice(int id);
    void LoadIcons();
    void FreeIcons(HICON hIcons[PAGES]);
    int AddTab(const PAGE* pPage);
    void SetHidden(int index, BOOL fHidden);
    void CloseTab(int index);
    void ShowCurrentTab();
    void UpdateTabs();
    void ApplyOptions();
    void ApplyDarkMode();
    void FillCombo(int id, LPCTSTR* lpszItems, int count, int sel);
    void FillStyles();

    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual void OnOK();
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

    afx_msg void OnOption(UINT id);
    afx_msg void OnAddTab();
    afx_msg void OnCloseTab();
    afx_msg void OnShowAll();
    afx_msg void OnTabSwitched();
    afx_msg void OnTabCloseButton();
    afx_msg void OnMinimizeButton();
    afx_msg void OnRestoreButton();
    afx_msg void OnTabDropped();
    afx_msg void OnColorsChanged();
    afx_msg void OnTabDpiChanged();
    afx_msg void OnDestroy();
    afx_msg void OnSize(UINT type, int cx, int cy);
    afx_msg void OnGetMinMaxInfo(MINMAXINFO* lpInfo);
    afx_msg LRESULT OnDpiChanged(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnAppLayout(WPARAM wParam, LPARAM lParam);
    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
