/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/
/* SftTabs/DLL 7.0 sample. Guide: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0.txt, API reference: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0-reference.txt - see AGENTS.md. */

#include "stdafx.h"
#include "TextEditor.h"

#include "MainFrm.h"
#include "ChildFrm.h"
#include "TextDoc.h"
#include "TextView.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEditorApp

BEGIN_MESSAGE_MAP(CEditorApp, CWinApp)
    ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
    ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// The one and only CEditorApp object

CEditorApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CEditorApp initialization

BOOL CEditorApp::InitInstance()
{
    CWinApp::InitInstance();
    SftDarkMode_Init();                  /* Dark mode support */
    CSftTabs::RegisterApp();             /* Register with SftTabs/DLL */

    AddDocTemplate(new CMultiDocTemplate(IDR_MAINFRAME, RUNTIME_CLASS(CTextDoc), RUNTIME_CLASS(CChildFrame), RUNTIME_CLASS(CTextView)));

    CMainFrame* pMainFrame = new CMainFrame;
    m_pMainWnd = pMainFrame;
    if (!pMainFrame->LoadFrame(IDR_MAINFRAME))
        return FALSE;
    pMainFrame->DragAcceptFiles();

    for (int i = 1; i < __argc; ++i)
        OpenDocumentFile(__targv[i]);
    if (!pMainFrame->MDIGetActive()) {
        AddDocument(_T("Welcome"),
            _T("Every tab of this window selects a document of this MDI application.\r\n\r\n")
            _T("- Drag a tab to move it. The Tabs menu does the same with the keyboard.\r\n")
            _T("- Click a tab's close button, click the tab with the middle mouse button or press Ctrl+W to close it.\r\n")
            _T("- Click a tab with the right mouse button for its menu.\r\n")
            _T("- Double-click next to the last tab or press Ctrl+N to start a new document.\r\n")
            _T("- Press Ctrl+Tab to go to the next tab, and F6 to go from the text to the tabs and back.\r\n")
            _T("- Drop files on the window to open them.\r\n"));
        AddDocument(_T("Release checklist"), _T("Freeze the translations\r\nBuild the installer\r\nInstall it on a clean computer\r\nUpdate the product page\r\nTell the support team\r\n"));
        AddDocument(_T("Meeting notes"), _T("Marketing, Tuesday\r\n\r\nAnna presents the new brochure.\r\nThe trade show booth is booked.\r\nNext meeting: in two weeks.\r\n"));
        pMainFrame->SelectTab(0);
    }
    pMainFrame->ShowWindow(m_nCmdShow);
    pMainFrame->UpdateWindow();
    return TRUE;
}

int CEditorApp::ExitInstance()
{
    CSftTabs::UnregisterApp();           /* Unregister from SftTabs/DLL */

    return CWinApp::ExitInstance();
}

void CEditorApp::AddDocument(LPCTSTR lpszTitle, LPCTSTR lpszText)
{
    POSITION pos = GetFirstDocTemplatePosition();
    CTextDoc* pDoc = (CTextDoc*) GetNextDocTemplate(pos)->OpenDocumentFile(NULL);
    if (pDoc) {
        pDoc->SetTitle(lpszTitle);
        pDoc->GetView()->SetWindowText(lpszText);
    }
}
