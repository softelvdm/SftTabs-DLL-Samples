/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#if !defined(AFX_ATTRPAGE_H)
#define AFX_ATTRPAGE_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// AttrPage.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CAttrPage form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CSampleDoc;

class CAttrPage : public CFormView, public CSftTabsWindowPage
{
public:
    virtual BOOL AllowSwitch();
    CAttrPage();
    virtual ~CAttrPage();

    //{{AFX_DATA(CAttrPage)
    enum { IDD = IDD_ATTRIBUTES };
    CStatic m_CtlFontName;
    CButton m_CtlFontButton;
    float   m_BottomMargin;
    float   m_LeftMargin;
    float   m_RightMargin;
    float   m_TopMargin;
    //}}AFX_DATA

    void SaveContext(CCreateContext *pContext)
    {
        ASSERT(pContext);// need a valid pointer
        m_SavedContext = *pContext;
    }

// Overrides
    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL(CAttrPage)
    public:
    virtual void OnInitialUpdate();
    protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
    //}}AFX_VIRTUAL

// Implementation
protected:
    CCreateContext m_SavedContext;

    virtual BOOL ActivatePage(CWnd* pParent, CSftTabs* pTabCtl);// create/attach window
    virtual void DeactivatePage(CWnd* pParent, CSftTabs* pTabCtl, BOOL fFinal);// destroy/detach window

    CSampleDoc* GetDocument() const { return (CSampleDoc*) CFormView::GetDocument(); }

    DECLARE_DYNCREATE(CAttrPage)

protected:
#ifdef _DEBUG
    virtual void AssertValid() const;
    virtual void Dump(CDumpContext& dc) const;
#endif
    void SetFontInfo(CWnd& wnd, LOGFONT& lf);

    // Generated message map functions
    //{{AFX_MSG(CAttrPage)
    afx_msg void OnFontButtonClicked();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ATTRPAGE_H)
