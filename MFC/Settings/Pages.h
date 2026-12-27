/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#pragma once

#include "resource.h"

struct SETTINGS {
    CString strName, strEmail;
    int language;
    BOOL fStart, fUpdates;
    BOOL fBanner, fSound;
    int tone, reminder;
    int keep, cache;
    BOOL fCompress;
    CString strInServer;
    int inPort, inSecurity;
    CString strOutServer;
    int outPort, outSecurity;
    BOOL fOutSignIn;
};

// Sets the options the tab control of the dialog and the one on the Accounts page have in common.
void InitTabControl(CSftTabs& tab, LPCTSTR lpszName, int style);

/////////////////////////////////////////////////////////////////////////////
// CSettingsPage dialog, the base class of all pages

class CSettingsPage : public CSftTabsPage
{
public:
    CSettingsPage(UINT id, SETTINGS& settings, CWnd* pParent);

protected:
    SETTINGS& m_settings;               // shared by all pages
    BOOL m_fLoading;                    // the application changes the controls, not the user

    void FillCombo(int id, LPCTSTR* lpszItems, int count);

    virtual BOOL OnInitDialog();
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
};

/////////////////////////////////////////////////////////////////////////////
// The pages

class CGeneralPage : public CSettingsPage
{
public:
    CGeneralPage(SETTINGS& settings, CWnd* pParent) : CSettingsPage(IDD_GENERAL, settings, pParent) { }

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
};

class CNotificationsPage : public CSettingsPage
{
public:
    CNotificationsPage(SETTINGS& settings, CWnd* pParent) : CSettingsPage(IDD_NOTIFICATIONS, settings, pParent) { }

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
};

class CAccountsPage : public CSettingsPage
{
public:
    CAccountsPage(SETTINGS& settings, CWnd* pParent) : CSettingsPage(IDD_ACCOUNTS, settings, pParent) { }

    CSftTabs m_Tab;                     // a tab control on a page of another one

    virtual BOOL AllowSwitch();

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
};

class CStoragePage : public CSettingsPage
{
public:
    CStoragePage(SETTINGS& settings, CWnd* pParent) : CSettingsPage(IDD_STORAGE, settings, pParent) { }

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
};

class CIncomingPage : public CSettingsPage
{
public:
    CIncomingPage(SETTINGS& settings, CWnd* pParent) : CSettingsPage(IDD_INCOMING, settings, pParent) { }

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
};

class COutgoingPage : public CSettingsPage
{
public:
    COutgoingPage(SETTINGS& settings, CWnd* pParent) : CSettingsPage(IDD_OUTGOING, settings, pParent) { }

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
};

/////////////////////////////////////////////////////////////////////////////
