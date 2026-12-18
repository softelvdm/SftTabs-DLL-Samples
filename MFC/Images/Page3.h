/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

class CPage3 : public CSftTabsPage
{
// Construction
public:
    CPage3(CWnd* pParent = NULL);   // standard constructor

    CMainDlg* GetMainDialog()
    {
        CMainDlg* pMainDlg = (CMainDlg*)GetParent();
        return pMainDlg;
    }

// Dialog Data
    //{{AFX_DATA(CPage3)
    enum { IDD = IDD_PAGE3 };
    //}}AFX_DATA

    virtual BOOL AllowDestroy();        // Allow window to be destroyed
// Implementation
protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    // Generated message map functions
    //{{AFX_MSG(CPage3)
    virtual BOOL OnInitDialog();
    afx_msg void OnSwitchStyle();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};
