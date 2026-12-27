/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/
/* SftTabs/DLL 7.0 sample. Guide: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0.txt, API reference: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0-reference.txt - see AGENTS.md. */

#include "stdafx.h"
#include <math.h>
#include "MonitorDoc.h"
#include "resource.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

static const struct { LPCTSTR lpszName, lpszRole; int usualLoad, usualMemory; } g_servers[SERVERS] = {
    { _T("web-01"), _T("Web server"), 34, 48 },
    { _T("web-02"), _T("Web server"), 41, 52 },
    { _T("db-01"), _T("Database server"), 57, 71 },
    { _T("db-02"), _T("Database server"), 88, 83 },
    { _T("files-01"), _T("File server"), 12, 36 },
    { _T("mail-01"), _T("Mail server"), 23, 44 },
    { _T("build-01"), _T("Build server"), 66, 60 },
};
#define MAIL_SERVER 5

/////////////////////////////////////////////////////////////////////////////
// SERVER

int SERVER::GetAverage(MEASURE measure, int seconds) const
{
    int sum = 0, count = 0;
    for (int i = HISTORY - seconds; i < HISTORY; ++i) {
        if (values[measure][i] >= 0) {
            sum += values[measure][i];
            ++count;
        }
    }
    return count > 0 ? sum / count : -1;
}

int SERVER::GetHighest(MEASURE measure) const
{
    int highest = -1;
    for (int value : values[measure])
        highest = max(highest, value);
    return highest;
}

STATUS SERVER::GetStatus() const
{
    if (GetValue(MEASURE_LOAD) < 0)
        return STATUS_DOWN;
    return GetAverage(MEASURE_LOAD, 15) >= 80 ? STATUS_HIGH : STATUS_OK;
}

LPCTSTR SERVER::GetStatusText() const
{
    static LPCTSTR texts[] = { _T("running"), _T("high load"), _T("not responding") };
    return texts[GetStatus()];
}

/////////////////////////////////////////////////////////////////////////////
// CMonitorDoc

IMPLEMENT_DYNCREATE(CMonitorDoc, CDocument)

BEGIN_MESSAGE_MAP(CMonitorDoc, CDocument)
    ON_COMMAND(ID_PAUSE, OnPause)
    ON_UPDATE_COMMAND_UI(ID_PAUSE, OnUpdatePause)
END_MESSAGE_MAP()

BOOL CMonitorDoc::OnNewDocument()
{
    if (!CDocument::OnNewDocument())
        return FALSE;
    memset(m_servers, 0, sizeof(m_servers));
    for (int i = 0; i < SERVERS; ++i) {
        m_servers[i].lpszName = g_servers[i].lpszName;
        m_servers[i].lpszRole = g_servers[i].lpszRole;
        m_servers[i].usualLoad = g_servers[i].usualLoad;
        m_servers[i].usualMemory = g_servers[i].usualMemory;
    }
    m_fPaused = FALSE;
    for (m_seconds = 0; m_seconds < HISTORY; ++m_seconds)
        AddValues();
    return TRUE;
}

// These values are made up. A real application would ask the servers.
void CMonitorDoc::AddValues()
{
    for (int i = 0; i < SERVERS; ++i) {
        SERVER& server = m_servers[i];
        for (int measure = 0; measure < MEASURES; ++measure)
            memmove(server.values[measure], server.values[measure] + 1, (HISTORY - 1) * sizeof(int));

        double wave = sin((m_seconds + i * 40) / 14.0) * 6 + sin((m_seconds + i * 17) / 5.0) * 3;
        int load = min(100, max(1, server.usualLoad + (int) wave + rand() % 7 - 3));
        BOOL fDown = i == MAIL_SERVER && m_seconds % 180 >= 105;
        server.values[MEASURE_LOAD][HISTORY - 1] = fDown ? -1 : load;
        server.values[MEASURE_MEMORY][HISTORY - 1] = fDown ? -1 : server.usualMemory + (int) (wave / 3);
        server.values[MEASURE_REQUESTS][HISTORY - 1] = fDown ? -1 : load * (7 + i) + rand() % 20;
        server.values[MEASURE_RESPONSE][HISTORY - 1] = fDown ? -1 : 8 + load / 3 + rand() % 5;
    }
}

void CMonitorDoc::Measure()
{
    if (m_fPaused)
        return;
    AddValues();
    ++m_seconds;
    UpdateAllViews(NULL);
}

// Writes the report.
void CMonitorDoc::Serialize(CArchive& ar)
{
    if (!ar.IsStoring())
        return;
    CStringA strLine("Server,Role,Status,Load %,Average load %,Highest load %,Memory %\r\n");
    ar.Write((LPCSTR) strLine, strLine.GetLength());
    for (const SERVER& server : m_servers) {
        CStringA strLoad, strMemory;                // empty for a server that isn't responding
        if (server.GetValue(MEASURE_LOAD) >= 0) {
            strLoad.Format("%d", server.GetValue(MEASURE_LOAD));
            strMemory.Format("%d", server.GetValue(MEASURE_MEMORY));
        }
        strLine.Format("%s,%s,%s,%s,%d,%d,%s\r\n", (LPCSTR) CStringA(server.lpszName), (LPCSTR) CStringA(server.lpszRole), (LPCSTR) CStringA(server.GetStatusText()),
            (LPCSTR) strLoad, server.GetAverage(MEASURE_LOAD), server.GetHighest(MEASURE_LOAD), (LPCSTR) strMemory);
        ar.Write((LPCSTR) strLine, strLine.GetLength());
    }
}

void CMonitorDoc::OnPause()
{
    m_fPaused = !m_fPaused;
}

void CMonitorDoc::OnUpdatePause(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(m_fPaused);
}
