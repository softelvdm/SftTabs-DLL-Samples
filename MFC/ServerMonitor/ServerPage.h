/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#pragma once

#include "MonitorDoc.h"

COLORREF GetStatusColor(STATUS status, BOOL fDark);

/////////////////////////////////////////////////////////////////////////////
// CValueList list view

class CValueList : public CListCtrl
{
public:
    void ApplyColors();                 // dark mode

protected:
    virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
};

/////////////////////////////////////////////////////////////////////////////
// CServerPage window, the page of a server: a chart and a list with everything that is measured

class CServerPage : public CWnd, public CSftTabsWindowPage
{
public:
    CServerPage(const SERVER& server);

    void ShowValues();                  // the server has new values
    void SetFonts();                    // the tab control has a new font

protected:
    const SERVER& m_server;
    CSftTabs* m_pTabCtl;
    CStatic m_ListName;
    CValueList m_List;
    CFont m_TitleFont;
    MEASURE m_measure;                  // shown by the chart
    int m_dpi;

    CRect GetChartRect();
    void Layout();
    void DrawChart(CDC& dc, CRect rect, COLORREF text, COLORREF line);

    virtual BOOL ActivatePage(CWnd* pParent, CSftTabs* pTabCtl);
    virtual void DeactivatePage(CWnd* pParent, CSftTabs* pTabCtl, BOOL fFinal);
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

    afx_msg void OnPaint();
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnItemChanged(NMHDR* pNMHDR, LRESULT* pResult);
    DECLARE_MESSAGE_MAP()
};
