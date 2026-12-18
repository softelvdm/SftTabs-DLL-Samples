/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#if !defined(AFX_SAMPLEVIEW_H)
#define AFX_SAMPLEVIEW_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CSampleDoc;

class CSampleView : public CFormView, public CSftTabsWindowSheet
{
protected: // create from serialization only
    CSampleView();
    DECLARE_DYNCREATE(CSampleView)

    CSftTabs m_MainTab;                  // tab control

    CTabEdit* m_pTabEdit;                // Edit Tab View
    CStatsPage* m_pTabStats;             // Statistics Tab
    CAttrPage* m_pTabAttr;               // Attributes Tab
    CLogo* m_pTabLogo;                   // Logo page
    CCreateContext m_SavedContext;

    //{{AFX_DATA(CSampleView)
    enum{ IDD = IDD_MAINFORM };
        // NOTE: the ClassWizard will add data members here
    //}}AFX_DATA

// Attributes
public:
    CSampleDoc* GetDocument();

// Operations
public:

// Overrides
    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL(CSampleView)
    public:
    virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext = NULL);
    virtual void Serialize(CArchive& ar);
    protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    virtual void OnInitialUpdate(); // called first time after construct
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
    //}}AFX_VIRTUAL
    afx_msg void OnTabSwitching();
    afx_msg void OnTabSwitched();
    afx_msg void OnTabSetFocus();
    afx_msg int OnMouseActivate(CWnd* pDesktopWnd, UINT nHitTest, UINT message);

// Implementation
public:
    virtual COurEdit& GetEditControl();
    virtual void DoDeleteContents();
    virtual ~CSampleView();
#ifdef _DEBUG
    virtual void AssertValid() const;
    virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
    //{{AFX_MSG(CSampleView)
    afx_msg void OnDestroy();
    afx_msg void OnSize(UINT nType, int cx, int cy);
    //}}AFX_MSG

    DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in SampleView.cpp
inline CSampleDoc* CSampleView::GetDocument()
   { return (CSampleDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SAMPLEVIEW_H)
