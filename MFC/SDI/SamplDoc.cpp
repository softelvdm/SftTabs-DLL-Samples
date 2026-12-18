/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"

/////////////////////////////////////////////////////////////////////////////
// SDIDoc

IMPLEMENT_DYNCREATE(SDIDoc, CDocument)

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

BEGIN_MESSAGE_MAP(SDIDoc, CDocument)
    //{{AFX_MSG_MAP(SDIDoc)
    ON_COMMAND(ID_FILE_SAVE, OnFileSave)
    ON_COMMAND(ID_FILE_SAVE_AS, OnFileSaveAs)
    ON_UPDATE_COMMAND_UI(ID_FILE_SAVE, OnUpdateFileSave)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// SDIDoc construction/destruction

SDIDoc::SDIDoc()
{
    m_leftMargin = m_topMargin = m_rightMargin = m_bottomMargin = 1.0f; // 1 inch

    /* Create a decent font */
    HDC hDC = ::GetDC(NULL);             // Get a device context
    int height = MulDiv(8, ::GetDeviceCaps(hDC, LOGPIXELSY), 72);
                                         /* Convert point-size to pixels */
    m_Font.CreateFont(-height, 0, 0, 0, FW_NORMAL, 0, 0, 0, 0, 0, 0, 0, 0, _T("Courier New"));
    ::ReleaseDC(NULL, hDC);              // Release device context
}

SDIDoc::~SDIDoc()
{
}

BOOL SDIDoc::OnNewDocument()
{
    if (!CDocument::OnNewDocument())
        return FALSE;

    return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// SDIDoc serialization

void SDIDoc::Serialize(CArchive& ar)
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

void SDIDoc::DeleteContents()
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

COurEdit& SDIDoc::GetEditControl()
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
// SDIDoc diagnostics

#ifdef _DEBUG
void SDIDoc::AssertValid() const
{
    CDocument::AssertValid();
}

void SDIDoc::Dump(CDumpContext& dc) const
{
    CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// SDIDoc commands


void SDIDoc::OnFileSave()
{
    AfxMessageBox(_T("In this example, modifications cannot be saved."));
}

void SDIDoc::OnUpdateFileSave(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(IsModified());
}

void SDIDoc::OnFileSaveAs()
{
    AfxMessageBox(_T("In this example, modifications cannot be saved."));
}

BOOL SDIDoc::SaveModified()
{
    return TRUE;
}

