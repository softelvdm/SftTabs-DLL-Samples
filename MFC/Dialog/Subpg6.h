/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

class CSubPg6 : public CSftTabsPage
{
// Construction
public:
    CSubPg6(CWnd* pParent = NULL);  // standard constructor

// Dialog Data
    //{{AFX_DATA(CSubPg6)
    enum { IDD = IDD_PAGE6_PAGEX };
    CString m_Edit1;
    //}}AFX_DATA

    virtual BOOL AllowDestroy();        // Allow window to be destroyed

// Implementation
protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    // Generated message map functions
    //{{AFX_MSG(CSubPg6)
    afx_msg void OnButtonClick();
    virtual BOOL OnInitDialog();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};
