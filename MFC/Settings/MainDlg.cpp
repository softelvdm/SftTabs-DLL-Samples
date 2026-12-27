/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/
/* SftTabs/DLL 7.0 sample. Guide: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0.txt, API reference: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0-reference.txt - see AGENTS.md. */

#include "stdafx.h"
#include "MainDlg.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

// The settings of the application
static SETTINGS g_settings = {
    _T("Anna Berg"), _T("anna.berg@contoso.com"), 0, TRUE, TRUE,
    TRUE, TRUE, 1, 15,
    365, 2000, FALSE,
    _T("imap.contoso.com"), 993, 0,
    _T("smtp.contoso.com"), 465, 0, TRUE,
};

static const SHSTOCKICONID g_icons[] = { SIID_DESKTOPPC, SIID_INFO, SIID_USERS, SIID_DRIVEFIXED };

// Windows' own icons are available in every size, so they are sharp at any DPI.
static HICON LoadStockIcon(SHSTOCKICONID id, int size)
{
    SHSTOCKICONINFO info = { sizeof(info) };
    HICON hIcon = NULL;
    if (SUCCEEDED(SHGetStockIconInfo(id, SHGSI_ICONLOCATION, &info)))
        SHDefExtractIconW(info.szPath, info.iIcon, 0, &hIcon, NULL, (UINT) size);
    return hIcon;
}

/////////////////////////////////////////////////////////////////////////////
// CMainDlg dialog

BEGIN_MESSAGE_MAP(CMainDlg, CSftTabsDialog)
    ON_BN_CLICKED(IDC_APPLY, OnApply)
    ON_SFTTABSN_DPI_CHANGED(IDC_TAB, OnTabDpiChanged)
    ON_WM_DESTROY()
END_MESSAGE_MAP()

CMainDlg::CMainDlg(CWnd* pParent) : CSftTabsDialog(CMainDlg::IDD, pParent)
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
    memset(m_hIcons, 0, sizeof(m_hIcons));
    m_settings = g_settings;
}

void CMainDlg::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_TAB, m_Tab);
}

BOOL CMainDlg::OnInitDialog()
{
    CSftTabsDialog::OnInitDialog();
    SetIcon(m_hIcon, TRUE);

    // the pages are deleted when the dialog is destroyed
    m_Tab.SetTabDialog(m_Tab.AddTab(_T("&General")), new CGeneralPage(m_settings, this));
    m_Tab.SetTabDialog(m_Tab.AddTab(_T("&Notifications")), new CNotificationsPage(m_settings, this));
    m_Tab.SetTabDialog(m_Tab.AddTab(_T("A&ccounts")), new CAccountsPage(m_settings, this));
    m_Tab.SetTabDialog(m_Tab.AddTab(_T("&Storage")), new CStoragePage(m_settings, this));
    InitTabControl(m_Tab, _T("Settings"), SFTTABSSTYLE_BUTTONS_LEFT);
    SetTabIcons();
    SftDarkMode_ApplyToDialog(m_hWnd);
    CenterWindow();
    InitializeTabControl(0, &m_Tab);    // shows the first tab and its page
    return TRUE;
}

void CMainDlg::OnDestroy()
{
    CSftTabsDialog::OnDestroy();
    for (HICON hIcon : m_hIcons)
        DestroyIcon(hIcon);
}

// Gives the tabs icons for the DPI of the monitor that shows the tab control.
void CMainDlg::SetTabIcons()
{
    int size = MulDiv(24, m_Tab.GetDPI(), 96);

    for (int i = 0; i < _countof(m_hIcons); ++i) {
        HICON hOldIcon = m_hIcons[i];
        SFTTABS_TAB Tab;
        m_hIcons[i] = LoadStockIcon(g_icons[i], size);
        m_Tab.GetTabInfo(i, &Tab);
        Tab.graph.location = SFTTABS_GRAPH_LEFTVALIGN;
        Sft_SetPictureIcon(&Tab.TabPicture, m_hIcons[i]);
        m_Tab.SetTabInfo(i, &Tab);
        if (hOldIcon)
            DestroyIcon(hOldIcon);
    }
}

void CMainDlg::OnTabDpiChanged()
{
    SetTabIcons();
}

// Called by the pages when the user changes an entry
void CMainDlg::SetModified(BOOL fModified)
{
    CSftTabsDialog::SetModified(fModified);
    if (!fModified && GetFocus() == GetDlgItem(IDC_APPLY))
        GotoDlgCtrl(GetDlgItem(IDOK));  // a disabled button can't have the input focus
    GetDlgItem(IDC_APPLY)->EnableWindow(fModified);
}

// All other pages were saved when the user left them.
BOOL CMainDlg::Apply()
{
    if (!ClosePossible())
        return FALSE;                   // the current page has an entry that isn't valid
    g_settings = m_settings;
    SetModified(FALSE);
    return TRUE;
}

void CMainDlg::OnApply()
{
    Apply();
}

void CMainDlg::OnOK()
{
    if (Apply())
        EndDialog(IDOK);
}
