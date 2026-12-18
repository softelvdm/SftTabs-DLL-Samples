/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

class CPage2 : public CSftTabsPage
{
// Construction
public:
    CPage2(CWnd* pParent = NULL);   // standard constructor

    CBitmap m_BackgroundBitmap;
    CBitmap m_BackgroundBitmapDark;
// Dialog Data
    //{{AFX_DATA(CPage2)
    enum { IDD = IDD_PAGE2 };
    BOOL    m_Check1;
    //}}AFX_DATA

    virtual BOOL AllowSwitch();

// Implementation
protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    // Generated message map functions
    //{{AFX_MSG(CPage2)
    virtual BOOL OnInitDialog();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};
