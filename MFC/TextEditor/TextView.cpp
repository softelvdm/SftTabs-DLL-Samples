/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/
/* SftTabs/DLL 7.0 sample. Guide: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0.txt, API reference: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0-reference.txt - see AGENTS.md. */

#include "stdafx.h"
#include "MainFrm.h"
#include "TextView.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTextView

IMPLEMENT_DYNCREATE(CTextView, CEditView)

BEGIN_MESSAGE_MAP(CTextView, CEditView)
    ON_WM_CREATE()
END_MESSAGE_MAP()

BOOL CTextView::PreCreateWindow(CREATESTRUCT& cs)
{
    cs.style &= ~WS_BORDER;
    if (!CEditView::PreCreateWindow(cs))
        return FALSE;
    cs.style &= ~(WS_HSCROLL | ES_AUTOHSCROLL); // long lines are wrapped
    return TRUE;
}

int CTextView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CEditView::OnCreate(lpCreateStruct) == -1)
        return -1;
    SetFont(&((CMainFrame*) AfxGetMainWnd())->m_EditFont);
    GetEditCtrl().SetLimitText(0);
    SftDarkMode_ApplyToControl(m_hWnd);
    return 0;
}
