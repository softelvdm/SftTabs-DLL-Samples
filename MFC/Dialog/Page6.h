/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

class CPage6 : public CSftTabsPage
{
// Construction
public:
    CPage6(CWnd* pParent = NULL);   // standard constructor

    CSftTabs m_Tab1;                     /* Tab Control 1 */
    CSftTabs m_Tab2;                     /* Tab Control 2 */

// Dialog Data
    //{{AFX_DATA(CPage6)
    enum { IDD = IDD_PAGE6 };
        // NOTE: the ClassWizard will add data members here
    //}}AFX_DATA

// Implementation
protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    // Generated message map functions
    //{{AFX_MSG(CPage6)
    virtual BOOL OnInitDialog();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

