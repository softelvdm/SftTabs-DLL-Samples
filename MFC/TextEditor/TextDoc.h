/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#pragma once

/////////////////////////////////////////////////////////////////////////////
// CTextDoc document. The view, an edit control, has the text.

class CTextDoc : public CDocument
{
    DECLARE_DYNCREATE(CTextDoc)

public:
    CTextDoc();

    CView* GetView();

    virtual void SetModifiedFlag(BOOL bModified = TRUE);

protected:
    enum { ENCODING_UTF8, ENCODING_UTF8_BOM, ENCODING_UTF16, ENCODING_ANSI } m_encoding;    // the file is saved the way it was read
    BOOL m_fUnixLines;

    void Read(CFile& file);
    void Write(CFile& file);

    virtual void Serialize(CArchive& ar);
    virtual BOOL SaveModified();
};
