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
    HICON m_hIcons[4];                  // one for each tab
    SETTINGS m_settings;                // the copy the pages work with

    void SetTabIcons();
    BOOL Apply();

    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual void OnOK();

    afx_msg void OnApply();
    afx_msg void OnTabDpiChanged();
    afx_msg void OnDestroy();
    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
