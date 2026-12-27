/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#ifndef __AFXWIN_H__
    #error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

/////////////////////////////////////////////////////////////////////////////
// CEditorApp

class CEditorApp : public CWinApp
{
public:
    virtual BOOL InitInstance();
    virtual int ExitInstance();

protected:
    void AddDocument(LPCTSTR lpszTitle, LPCTSTR lpszText);

    DECLARE_MESSAGE_MAP()
};
