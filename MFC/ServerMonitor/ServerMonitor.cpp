/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/
/* SftTabs/DLL 7.0 sample. Guide: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0.txt, API reference: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0-reference.txt - see AGENTS.md. */

#include "stdafx.h"
#include "ServerMonitor.h"

#include "MainFrm.h"
#include "MonitorDoc.h"
#include "ServerPage.h"
#include "MonitorView.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// The one and only CMonitorApp object

CMonitorApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CMonitorApp initialization

BOOL CMonitorApp::InitInstance()
{
    CWinApp::InitInstance();
    Gdiplus::GdiplusStartupInput input;
    Gdiplus::GdiplusStartup(&m_gdiplusToken, &input, NULL);
    SftDarkMode_Init();                  /* Dark mode support */
    CSftTabs::RegisterApp();             /* Register with SftTabs/DLL */

    AddDocTemplate(new CSingleDocTemplate(IDR_MAINFRAME, RUNTIME_CLASS(CMonitorDoc), RUNTIME_CLASS(CMainFrame), RUNTIME_CLASS(CMonitorView)));
    OnFileNew();
    if (!m_pMainWnd)
        return FALSE;
    m_pMainWnd->ShowWindow(m_nCmdShow);
    m_pMainWnd->UpdateWindow();
    return TRUE;
}

int CMonitorApp::ExitInstance()
{
    CSftTabs::UnregisterApp();           /* Unregister from SftTabs/DLL */
    Gdiplus::GdiplusShutdown(m_gdiplusToken);

    return CWinApp::ExitInstance();
}
