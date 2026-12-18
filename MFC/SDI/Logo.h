/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#if !defined(AFX_LOGO_H)
#define AFX_LOGO_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Logo.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CLogo window

class CLogo : public CWnd, public CSftTabsWindowPage
{
public:
    CLogo();
    virtual ~CLogo();

    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL(CLogo)
    //}}AFX_VIRTUAL

    virtual BOOL ActivatePage(CWnd* pParent, CSftTabs* pTabCtl);// create/attach window
    virtual void DeactivatePage(CWnd* pParent, CSftTabs* pTabCtl, BOOL fFinal);// destroy/detach window

protected:
    CBitmap m_LogoBitmap;
    CBitmap m_LogoBitmapDark;

    //{{AFX_MSG(CLogo)
    afx_msg void OnPaint();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LOGO_H)
