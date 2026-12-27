/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#pragma once

#define SERVERS     7
#define HISTORY     120                 // seconds

enum MEASURE { MEASURE_LOAD, MEASURE_MEMORY, MEASURE_REQUESTS, MEASURE_RESPONSE, MEASURES };
enum STATUS { STATUS_OK, STATUS_HIGH, STATUS_DOWN };

struct SERVER {
    LPCTSTR lpszName, lpszRole;
    int usualLoad, usualMemory;         // percent
    int values[MEASURES][HISTORY];      // the newest value is the last one, -1 if the server didn't respond

    int GetValue(MEASURE measure) const { return values[measure][HISTORY - 1]; }
    int GetAverage(MEASURE measure, int seconds = HISTORY) const;
    int GetHighest(MEASURE measure) const;
    STATUS GetStatus() const;
    LPCTSTR GetStatusText() const;
};

/////////////////////////////////////////////////////////////////////////////
// CMonitorDoc document, the servers and what was measured

class CMonitorDoc : public CDocument
{
    DECLARE_DYNCREATE(CMonitorDoc)

public:
    SERVER m_servers[SERVERS];

    void Measure();                     // called once a second

protected:
    BOOL m_fPaused;
    int m_seconds;

    void AddValues();

    virtual BOOL OnNewDocument();
    virtual void Serialize(CArchive& ar);

    afx_msg void OnPause();
    afx_msg void OnUpdatePause(CCmdUI* pCmdUI);
    DECLARE_MESSAGE_MAP()
};
