/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#if !defined(AFX_STDAFX_H)
#define AFX_STDAFX_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define VC_EXTRALEAN        // Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
#ifndef _AFX_NO_AFXCMN_SUPPORT
# include <afxcmn.h>            // MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT

#if defined(USING_RICHEDIT)
#include <afxrich.h>        // Rich edit control
#define COurEdit CRichEditCtrl
#define COurEditView CRichEditView
#else
#define COurEdit CEdit
#define COurEditView CEditView
#endif

#include "SftDarkMode.h"                 // Dark mode support (must be before SftTb.h)
#include "sfttb.h"                       /* SftTabs/DLL Header File */
#include "MDITab.h"

#include "MDI.h"

#include "MainFrm.h"
#include "ChildFrm.h"

// Tab page IDs
#define IDC_EDIT    101
#define IDC_STATS   102
#define IDC_ATTR    103
#define IDC_LOGO    104

#include "TabEdit.h"
#include "StatPage.h"
#include "AttrPage.h"
#include "Logo.h"
#include "SmplView.h"

#include "SmplDoc.h"

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H)
