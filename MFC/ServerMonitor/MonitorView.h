/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

class CMonitorView : public CFormView, public CSftTabsWindowSheet
{
    DECLARE_DYNCREATE(CMonitorView)

protected:
    CMonitorView();

    enum { IDD = IDD_MONITOR };
    CSftTabs m_Tab;
    CFont m_Font;
    CServerPage* m_pPages[SERVERS];
    STATUS m_statuses[SERVERS];         // the tab texts tell screen readers this status

    CMonitorDoc* GetDocument() const { return (CMonitorDoc*) m_pDocument; }
    void InitTabs();
    void SetFonts();
    void Layout();
    void ShowStatus(int index);
    void DrawTab(CDC& dc, const SERVER& server, LPSFTTABS_DRAWINFO lpInfo);
    static void CALLBACK DrawTabProc(HWND hwnd, int iTab, SFTTABS_DWORD_PTR UserData, LPSFTTABS_DRAWINFO lpInfo);

    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual void OnInitialUpdate();
    virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

    afx_msg void OnTabSwitching();
    afx_msg void OnTabSwitched();
    afx_msg void OnTabDpiChanged();
    afx_msg void OnNextProblem();
    afx_msg void OnUpdateNextProblem(CCmdUI* pCmdUI);
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnDestroy();
    DECLARE_MESSAGE_MAP()
};
