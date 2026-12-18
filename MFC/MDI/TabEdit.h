/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#if !defined(AFX_TABEDIT_H)
#define AFX_TABEDIT_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TabEdit.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTabEdit window

class CSampleDoc;

class CTabEdit : public COurEditView, public CSftTabsWindowPage
{
public:
    CTabEdit();
    virtual ~CTabEdit();
    void SaveContext(CCreateContext *pContext)
    {
        ASSERT(pContext);// need a valid pointer
        m_SavedContext = *pContext;
    }

    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL(CTabEdit)
    public:
    virtual BOOL PreTranslateMessage(MSG* pMsg);
    protected:
    virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
    virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
    //}}AFX_VIRTUAL

protected:
    CCreateContext m_SavedContext;
    virtual BOOL ActivatePage(CWnd* pParent, CSftTabs* pTabCtl);// create/attach window
    virtual void DeactivatePage(CWnd* pParent, CSftTabs* pTabCtl, BOOL fFinal);// destroy/detach window

#if defined(USING_RICHEDIT)
    // we want the document, not a CRichEditDoc, call CCtrlView directly
    CSampleDoc* GetDocument() const { return (CSampleDoc*) CCtrlView::GetDocument(); }
#else
    CSampleDoc* GetDocument() const { return (CSampleDoc*) COurEditView::GetDocument(); }
#endif

    //{{AFX_MSG(CTabEdit)
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnFilePrintPreview();
    afx_msg void OnFilePrint();
    afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
    afx_msg void OnUpdateEditCopy(CCmdUI* pCmdUI);
    afx_msg void OnUpdateEditCut(CCmdUI* pCmdUI);
    afx_msg void OnUpdateEditPaste(CCmdUI* pCmdUI);
    afx_msg void OnUpdateEditUndo(CCmdUI* pCmdUI);
    //}}AFX_MSG

    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TABEDIT_H)
