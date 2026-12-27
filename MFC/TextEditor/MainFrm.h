/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#pragma once

/////////////////////////////////////////////////////////////////////////////
// CDocumentTabs tab control. It takes its place at the top of the main window like a toolbar.

class CDocumentTabs : public CSftTabs
{
protected:
    afx_msg LRESULT OnSizeParent(WPARAM wParam, LPARAM lParam);
    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
// CMDIClient, the window that has the MDI child windows

class CMDIClient : public CWnd
{
protected:
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnStyleChanging(int nStyleType, LPSTYLESTRUCT lpStyleStruct);
    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
// CMainFrame

class CMainFrame : public CMDIFrameWnd
{
    DECLARE_DYNCREATE(CMainFrame)

public:
    CFont m_EditFont;

    void SelectTab(int index);
    void SelectTab(CMDIChildWnd* pChild);   // adds the tab for a new child window
    void UpdateTab(CMDIChildWnd* pChild);
    void RemoveTab(CMDIChildWnd* pChild);

protected:
    CDocumentTabs m_Tab;
    CFont m_TabFont;
    CMDIClient m_Client;

    CMDIChildWnd* GetChild(int index);  // the child window of a tab
    int FindTab(CMDIChildWnd* pChild);
    void InitTabs();
    void SetFonts();
    void CloseTab(int index);

    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg LRESULT OnDpiChanged(WPARAM wParam, LPARAM lParam);
    afx_msg void OnTabSwitched();
    afx_msg void OnTabDoubleClick();
    afx_msg void OnTabCloseButton();
    afx_msg void OnTabMiddleButton();
    afx_msg void OnTabDragDrop();
    afx_msg void OnTabDpiChanged();
    afx_msg void OnNextTab(UINT id);
    afx_msg void OnSelectTabs();
    afx_msg void OnMoveTab(UINT id);
    afx_msg void OnUpdateTabCommand(CCmdUI* pCmdUI);
    DECLARE_MESSAGE_MAP()
};
