/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#if !defined(AFX_STATSPAGE_H)
#define AFX_STATSPAGE_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// StatsPage.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CStatsPage form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CSampleDoc;

class CStatsPage : public CFormView, public CSftTabsWindowPage
{
public:
    CStatsPage();
    virtual ~CStatsPage();

    //{{AFX_DATA(CStatsPage)
    enum { IDD = IDD_STATISTICS };
    CStatic m_CtlWords;
    CStatic m_CtlLines;
    //}}AFX_DATA

    void SaveContext(CCreateContext *pContext)
    {
        ASSERT(pContext);// need a valid pointer
        m_SavedContext = *pContext;
    }

    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL(CStatsPage)
    protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
    //}}AFX_VIRTUAL

protected:
    CCreateContext m_SavedContext;

    virtual BOOL ActivatePage(CWnd* pParent, CSftTabs* pTabCtl);// create/attach window
    virtual void DeactivatePage(CWnd* pParent, CSftTabs* pTabCtl, BOOL fFinal);// destroy/detach window

    CSampleDoc* GetDocument() const { return (CSampleDoc*) CFormView::GetDocument(); }

    DECLARE_DYNCREATE(CStatsPage)

// Implementation
protected:
#ifdef _DEBUG
    virtual void AssertValid() const;
    virtual void Dump(CDumpContext& dc) const;
#endif

    // Generated message map functions
    //{{AFX_MSG(CStatsPage)
    afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
    afx_msg void OnSetFocus(CWnd* pOldWnd);
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STATSPAGE_H)
