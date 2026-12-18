/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#if !defined(AFX_PAGE2_H)
#define AFX_PAGE2_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
//

/////////////////////////////////////////////////////////////////////////////
// CPage2 dialog

class CPage2 : public CSftTabsPage
{
// Construction
public:
    virtual BOOL AllowSwitch();
    CPage2(CWnd* pParent = NULL);   // standard constructor
    CWizDlg* GetMainDialog() const
    {
        return (CWizDlg*) GetParentDialog();
    }

// Dialog Data
    //{{AFX_DATA(CPage2)
    enum { IDD = IDD_PAGE2 };
    CStatic m_CtlTitle1;
    CStatic m_CtlSeparator;
    CStatic m_CtlIcon;
    //}}AFX_DATA


// Overrides
    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL(CPage2)
    protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    //}}AFX_VIRTUAL

// Implementation
protected:

    // Generated message map functions
    //{{AFX_MSG(CPage2)
    virtual BOOL OnInitDialog();
    afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnPaint();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PAGE2_H)
