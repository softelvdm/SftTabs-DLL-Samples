/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#if !defined(AFX_WIZDLG_H)
#define AFX_WIZDLG_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CWizDlg dialog

class CWizDlg : public CSftTabsDialog
{
// Construction
public:
    CBitmap m_aBmps[3];
    afx_msg void OnTabSwitched();
    CWizDlg(CWnd* pParent = NULL);  // standard constructor
    CSftTabs m_Tab;                      // tab control

// Dialog Data
    //{{AFX_DATA(CWizDlg)
    enum { IDD = IDD_WIZARD_DIALOG };
    CStatic m_CtlFrame;
    CButton m_PreviousButton;
    CButton m_NextButton;
    CButton m_OKButton;
    //}}AFX_DATA

    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL(CWizDlg)
    protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    //}}AFX_VIRTUAL

// Implementation
protected:
    HICON m_hIcon;

    // Generated message map functions
    //{{AFX_MSG(CWizDlg)
    virtual BOOL OnInitDialog();
    afx_msg void OnPaint();
    afx_msg HCURSOR OnQueryDragIcon();
    virtual void OnOK();
    afx_msg void OnNext();
    afx_msg void OnPrevious();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WIZDLG_H)
