/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#if !defined(AFX_MDITAB_H)
#define AFX_MDITAB_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MDITab.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMDITab window

class CMDITab : public CSftTabs
{
// Construction
public:
    CMDITab();

// Attributes
public:

// Operations
public:

// Overrides
    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL(CMDITab)
    //}}AFX_VIRTUAL
    afx_msg LRESULT OnSizeParent(WPARAM wParam, LPARAM lParam);

// Implementation
public:
    virtual ~CMDITab();

    // Generated message map functions
protected:
    //{{AFX_MSG(CMDITab)
        // NOTE - the ClassWizard will add and remove member functions here.
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MDITAB_H)
