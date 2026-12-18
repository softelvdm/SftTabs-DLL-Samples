/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

class CPage1 : public CSftTabsPage
{
// Construction
public:
    CPage1(CWnd* pParent = NULL);   // standard constructor

    CMainDlg* GetMainDialog()
    {
        CMainDlg* pMainDlg = (CMainDlg*)GetParent();
        return pMainDlg;
    }
    void LoadAnImage(int type);

// Dialog Data
    //{{AFX_DATA(CPage1)
    enum { IDD = IDD_PAGE1 };
    CButton    m_CtlTab1Disabled;
    //}}AFX_DATA

// Implementation
protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    virtual BOOL AllowSwitch();

    virtual BOOL OnInitDialog();

    // Generated message map functions
    //{{AFX_MSG(CPage1)
    afx_msg void OnGdiLoad();
    afx_msg void OnGdiLoadHot();
    afx_msg void OnGdiLoadDisabled();
    afx_msg void OnTab1Disabled();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};
