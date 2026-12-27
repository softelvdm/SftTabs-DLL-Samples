/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/
/* SftTabs/DLL 7.0 sample. Guide: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0.txt, API reference: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0-reference.txt - see AGENTS.md. */

#include "stdafx.h"
#include "TextDoc.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTextDoc

IMPLEMENT_DYNCREATE(CTextDoc, CDocument)

CTextDoc::CTextDoc()
{
    m_encoding = ENCODING_UTF8;
    m_fUnixLines = FALSE;
}

CView* CTextDoc::GetView()
{
    POSITION pos = GetFirstViewPosition();
    return GetNextView(pos);
}

// The tab shows whether the document has unsaved changes.
void CTextDoc::SetModifiedFlag(BOOL bModified)
{
    BOOL fChanged = bModified != IsModified();
    CDocument::SetModifiedFlag(bModified);
    if (fChanged)
        UpdateFrameCounts();            // calls OnUpdateFrameTitle of the child window
}

// Shows the document before the user is asked to save it.
BOOL CTextDoc::SaveModified()
{
    if (IsModified())
        GetView()->GetParentFrame()->ActivateFrame();
    return CDocument::SaveModified();
}

/////////////////////////////////////////////////////////////////////////////
// Files

void CTextDoc::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
        Write(*ar.GetFile());
    else
        Read(*ar.GetFile());
}

void CTextDoc::Read(CFile& file)
{
    CByteArray data;
    CString strText;

    if (file.GetLength() > 100 * 1024 * 1024)
        AfxThrowMemoryException();      // too much for an edit control
    data.SetSize((INT_PTR) file.GetLength());
    int size = (int) file.Read(data.GetData(), (UINT) data.GetSize());
    LPCSTR lpData = (LPCSTR) data.GetData();

    m_encoding = ENCODING_UTF8;
    if (size >= 3 && !memcmp(lpData, "\xef\xbb\xbf", 3))
        m_encoding = ENCODING_UTF8_BOM;
    else if (size >= 2 && !memcmp(lpData, "\xff\xfe", 2))
        m_encoding = ENCODING_UTF16;
    else if (size > 0 && !MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, lpData, size, NULL, 0))
        m_encoding = ENCODING_ANSI;

    if (m_encoding == ENCODING_UTF16)
        strText = CString((LPCWSTR) lpData + 1, size / 2 - 1);
    else if (size > 0) {
        UINT codePage = m_encoding == ENCODING_ANSI ? CP_ACP : CP_UTF8;
        int skip = m_encoding == ENCODING_UTF8_BOM ? 3 : 0;
        int length = MultiByteToWideChar(codePage, 0, lpData + skip, size - skip, NULL, 0);
        MultiByteToWideChar(codePage, 0, lpData + skip, size - skip, strText.GetBuffer(length), length);
        strText.ReleaseBuffer(length);
    }

    // edit controls need CR LF at the end of a line
    m_fUnixLines = strText.Find(_T('\n')) >= 0 && strText.Find(_T("\r\n")) < 0;
    strText.Replace(_T("\r\n"), _T("\n"));
    strText.Replace(_T("\n"), _T("\r\n"));
    GetView()->SetWindowText(strText);
}

void CTextDoc::Write(CFile& file)
{
    CString strText;

    GetView()->GetWindowText(strText);
    if (m_fUnixLines)
        strText.Replace(_T("\r\n"), _T("\n"));
    int length = strText.GetLength();
    if (m_encoding == ENCODING_ANSI) {
        BOOL fLost = FALSE;
        WideCharToMultiByte(CP_ACP, 0, strText, length, NULL, 0, NULL, &fLost);
        if (fLost)
            m_encoding = ENCODING_UTF8; // the text has characters the old encoding doesn't have
    }
    if (m_encoding == ENCODING_UTF16) {
        file.Write("\xff\xfe", 2);
        file.Write((LPCTSTR) strText, length * sizeof(TCHAR));
        return;
    }
    CByteArray data;
    UINT codePage = m_encoding == ENCODING_ANSI ? CP_ACP : CP_UTF8;
    int size = WideCharToMultiByte(codePage, 0, strText, length, NULL, 0, NULL, NULL);
    data.SetSize(size);
    WideCharToMultiByte(codePage, 0, strText, length, (LPSTR) data.GetData(), size, NULL, NULL);
    if (m_encoding == ENCODING_UTF8_BOM)
        file.Write("\xef\xbb\xbf", 3);
    file.Write(data.GetData(), size);
}
