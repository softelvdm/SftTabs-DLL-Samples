/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

class CPage2 : public CSftTabsPage
{
// Construction
public:
    CPage2(CWnd* pParent = NULL);   // standard constructor

    CMainDlg* GetMainDialog()
    {
        CMainDlg* pMainDlg = (CMainDlg*)GetParent();
        return pMainDlg;
    }

// Dialog Data
    //{{AFX_DATA(CPage2)
    enum { IDD = IDD_PAGE2 };
    //}}AFX_DATA

    virtual BOOL AllowSwitch();

// Implementation
protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    virtual BOOL OnInitDialog();

    // Generated message map functions
    //{{AFX_MSG(CPage2)
    afx_msg void OnImgCheckbox();
    afx_msg void OnImgColorSample();
    afx_msg void OnImgImageList();
    afx_msg void OnImgIcon();
    afx_msg void OnImgBitmap();
    afx_msg void OnImgClear();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};
