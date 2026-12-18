/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"

/////////////////////////////////////////////////////////////////////////////
// CSampleDoc

IMPLEMENT_DYNCREATE(CSampleDoc, CDocument)

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

BEGIN_MESSAGE_MAP(CSampleDoc, CDocument)
    //{{AFX_MSG_MAP(CSampleDoc)
    ON_COMMAND(ID_FILE_SAVE, OnFileSave)
    ON_COMMAND(ID_FILE_SAVE_AS, OnFileSaveAs)
    ON_UPDATE_COMMAND_UI(ID_FILE_SAVE, OnUpdateFileSave)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSampleDoc construction/destruction

CSampleDoc::CSampleDoc()
{
    m_leftMargin = m_topMargin = m_rightMargin = m_bottomMargin = 1.0f; // 1 inch

    /* Create a decent font */
    HDC hDC = ::GetDC(NULL);             // Get a device context
    int height = MulDiv(8, ::GetDeviceCaps(hDC, LOGPIXELSY), 72);
                                         /* Convert point-size to pixels */
    m_Font.CreateFont(-height, 0, 0, 0, FW_NORMAL, 0, 0, 0, 0, 0, 0, 0, 0, _T("Courier New"));
    ::ReleaseDC(NULL, hDC);              // Release device context
}

CSampleDoc::~CSampleDoc()
{
}

BOOL CSampleDoc::OnNewDocument()
{
    if (!CDocument::OnNewDocument())
        return FALSE;

    return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CSampleDoc serialization

void CSampleDoc::Serialize(CArchive& ar)
{
    // Get the first view (i.e. CSampleView which has the tab control)
    POSITION pos = GetFirstViewPosition();
    CView* pFirstView = GetNextView(pos);
    ASSERT(pFirstView);

    if (ar.IsStoring())
    {

    }
    else
    {
        pFirstView->Serialize(ar);
    }
}

void CSampleDoc::DeleteContents()
{
    CDocument::DeleteContents();

    // Get the first view (i.e. CSampleView which has the tab control)
    POSITION pos = GetFirstViewPosition();
    if (pos) {
        CSampleView* pFirstView = (CSampleView*) GetNextView(pos);
        ASSERT(pFirstView);
        ASSERT(pFirstView->IsKindOf(RUNTIME_CLASS(CSampleView)));

        pFirstView->DoDeleteContents();
    }
    SetModifiedFlag(FALSE);
}

COurEdit& CSampleDoc::GetEditControl()
{
    // Return the edit control of the first view (i.e. CSampleView which has the tab control)
    // It holds the document data
    POSITION pos = GetFirstViewPosition();
    ASSERT(pos);
    CSampleView* pFirstView = (CSampleView*) GetNextView(pos);
    ASSERT(pFirstView);
    ASSERT(pFirstView->IsKindOf(RUNTIME_CLASS(CSampleView)));

    return pFirstView->GetEditControl();
}

/////////////////////////////////////////////////////////////////////////////
// CSampleDoc diagnostics

#ifdef _DEBUG
void CSampleDoc::AssertValid() const
{
    CDocument::AssertValid();
}

void CSampleDoc::Dump(CDumpContext& dc) const
{
    CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CSampleDoc commands

void CSampleDoc::OnFileSave()
{
    AfxMessageBox(_T("In this example, modifications cannot be saved."));
}

void CSampleDoc::OnUpdateFileSave(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(IsModified());
}

void CSampleDoc::OnFileSaveAs()
{
    AfxMessageBox(_T("In this example, modifications cannot be saved."));
}

BOOL CSampleDoc::SaveModified()
{
    return TRUE;
}

