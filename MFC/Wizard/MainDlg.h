/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "resource.h"
#include "Pages.h"

/////////////////////////////////////////////////////////////////////////////
// CMainDlg dialog

class CMainDlg : public CSftTabsDialog
{
public:
    CMainDlg(CWnd* pParent = NULL);

    enum { IDD = IDD_MAIN };
    CSftTabs m_Tab;

    virtual void SetModified(BOOL fModified = TRUE);

protected:
    HICON m_hIcon;
    CFont m_TitleFont, m_BoldFont;
    BACKUP m_backup;                    // filled in by the pages

    CWizardPage* GetPage(int index);
    BOOL IsLastStep();
    void SetFonts();
    void ShowSteps();
    void ShowPage();
    void FocusPage();

    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual void OnOK();

    afx_msg void OnBack();
    afx_msg void OnNext();
    afx_msg void OnTabSwitched();
    afx_msg LRESULT OnDpiChanged(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnAppFonts(WPARAM wParam, LPARAM lParam);
    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
