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
    CWizDlg(CWnd* pParent = NULL);  // standard constructor
    CSftTabs m_Tab;                 // tab control

    CBrush m_brWindow;              // Window background (rebuilt for dark mode)
    BOOL m_brWindowIsDark;          // current m_brWindow color matches dark mode
    CFont m_fontMainTitle;          // Font used for titles on welcome/final pages
    CFont m_fontIntTitle;           // Font used for titles on interior pages

    HBRUSH GetWindowBackground();   // returns dark-mode-aware brush
    CFont* GetMainTitleFont() { return &m_fontMainTitle; }
    CFont* GetInteriorTitleFont() { return &m_fontIntTitle; }

// Dialog Data
    //{{AFX_DATA(CWizDlg)
    enum { IDD = IDD_WIZARD_DIALOG };
    CStatic m_CtlFrame;
    CButton m_BackButton;
    CButton m_NextButton;
    CButton m_CancelButton;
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
    afx_msg void OnBack();
    afx_msg void OnSysColorChange();
    //}}AFX_MSG
    afx_msg void OnTabSwitched();

    DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WIZDLG_H)
