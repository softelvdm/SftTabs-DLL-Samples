/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/
/* SftTabs/DLL 7.0 sample. Guide: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0.txt, API reference: https://softelvdm.com/Vault/Softelvdm.com/llms/SftTabs-DLL-7.0-reference.txt - see AGENTS.md. */

#include "stdafx.h"
#include "Pages.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

static LPCTSTR g_languages[] = { _T("English"), _T("French"), _T("German"), _T("Spanish") };
static LPCTSTR g_tones[] = { _T("Bell"), _T("Chime"), _T("Drop") };
static LPCTSTR g_securities[] = { _T("SSL/TLS"), _T("STARTTLS"), _T("None") };

void InitTabControl(CSftTabs& tab, LPCTSTR lpszName, int style)
{
    SFTTABS_CONTROL Ctl;
    BOOL fEffects = TRUE;

    tab.SetVersion(SFTTABS_7_0);
    tab.SetAccessibleName(lpszName);
    tab.GetControlInfo(&Ctl);
    Ctl.style = style;
    Ctl.nRows = 1;
    Ctl.fFixed = style == SFTTABSSTYLE_MODERN_I;    // tabs of the same width
    Ctl.fClientArea = TRUE;
    Ctl.fDialog = TRUE;
    Ctl.fAllowThemes = TRUE;
    Ctl.fUseExactRegion = TRUE;
    Ctl.fFlyby = TRUE;
    Ctl.fShowFocusRectangle = TRUE;
    Ctl.nDarkMode = SFTTABS_DARKMODE_AUTO;
    Ctl.nHighContrastMode = SFTTABS_HIGHCONTRAST_AUTO;
    SystemParametersInfo(SPI_GETCLIENTAREAANIMATION, 0, &fEffects, 0);
    if (fEffects) {                     // the user wants animation
        Ctl.defaultAnimationTimeShow = 150;
        Ctl.defaultAnimationStyleShow = SFTTABS_SLIDE_FROM_RIGHT;
    }
    tab.SetControlInfo(&Ctl);
}

/////////////////////////////////////////////////////////////////////////////
// Validation. The first entry that isn't valid gets the input focus and tells what is wrong. UpdateData then returns FALSE.

static void FailEdit(CDataExchange* pDX, int id, LPCTSTR lpszMessage)
{
    CEdit* pEdit = (CEdit*) pDX->m_pDlgWnd->GetDlgItem(id);
    pEdit->SetFocus();
    pEdit->SetSel(0, -1);
    pEdit->ShowBalloonTip(L"This entry is not valid", CStringW(lpszMessage), TTI_WARNING);
    pDX->PrepareEditCtrl(id);
    pDX->Fail();
}

static void DDX_RequiredText(CDataExchange* pDX, int id, CString& strText)
{
    DDX_Text(pDX, id, strText);
    if (pDX->m_bSaveAndValidate && strText.IsEmpty())
        FailEdit(pDX, id, _T("Enter a text."));
}

static void DDX_Email(CDataExchange* pDX, int id, CString& strText)
{
    DDX_Text(pDX, id, strText);
    int at = strText.ReverseFind(_T('@'));
    if (pDX->m_bSaveAndValidate && (at <= 0 || at == strText.GetLength() - 1))
        FailEdit(pDX, id, _T("Enter an e-mail address such as name@contoso.com."));
}

static void DDX_Number(CDataExchange* pDX, int id, int& number, int min, int max)
{
    if (!pDX->m_bSaveAndValidate) {
        ((CEdit*) pDX->m_pDlgWnd->GetDlgItem(id))->SetLimitText(5);
        pDX->m_pDlgWnd->SetDlgItemInt(id, number, FALSE);
        return;
    }
    int value = (int) pDX->m_pDlgWnd->GetDlgItemInt(id, NULL, FALSE);
    if (value < min || value > max) {
        CString strMessage;
        strMessage.Format(_T("Enter a number between %d and %d."), min, max);
        FailEdit(pDX, id, strMessage);
    }
    number = value;
}

/////////////////////////////////////////////////////////////////////////////
// CSettingsPage dialog. CSftTabsPage calls UpdateData when the user leaves a page, which checks and saves its entries.

CSettingsPage::CSettingsPage(UINT id, SETTINGS& settings, CWnd* pParent) : CSftTabsPage(id, pParent), m_settings(settings)
{
    m_fLoading = TRUE;
}

// The page is created when its tab is current for the first time.
BOOL CSettingsPage::OnInitDialog()
{
    CSftTabsPage::OnInitDialog();
    SftDarkMode_ApplyToDialog(m_hWnd);
    m_fLoading = FALSE;
    return FALSE;                       // the input focus stays where it is
}

BOOL CSettingsPage::OnCommand(WPARAM wParam, LPARAM lParam)
{
    int code = HIWORD(wParam);
    if (lParam && !m_fLoading && !SftTabs_IsTabControl((HWND) lParam) && (code == EN_CHANGE || code == CBN_SELCHANGE || code == BN_CLICKED))
        SetModified();                  // tells the dialog
    return CSftTabsPage::OnCommand(wParam, lParam);
}

void CSettingsPage::FillCombo(int id, LPCTSTR* lpszItems, int count)
{
    for (int i = 0; i < count; ++i)
        ((CComboBox*) GetDlgItem(id))->AddString(lpszItems[i]);
}

/////////////////////////////////////////////////////////////////////////////
// CGeneralPage

BOOL CGeneralPage::OnInitDialog()
{
    FillCombo(IDC_LANGUAGE, g_languages, _countof(g_languages));    // before the base class selects an item
    return CSettingsPage::OnInitDialog();
}

void CGeneralPage::DoDataExchange(CDataExchange* pDX)
{
    CSettingsPage::DoDataExchange(pDX);
    DDX_RequiredText(pDX, IDC_NAME, m_settings.strName);
    DDX_Email(pDX, IDC_EMAIL, m_settings.strEmail);
    DDX_CBIndex(pDX, IDC_LANGUAGE, m_settings.language);
    DDX_Check(pDX, IDC_START, m_settings.fStart);
    DDX_Check(pDX, IDC_UPDATES, m_settings.fUpdates);
}

/////////////////////////////////////////////////////////////////////////////
// CNotificationsPage

BOOL CNotificationsPage::OnInitDialog()
{
    FillCombo(IDC_TONE, g_tones, _countof(g_tones));
    return CSettingsPage::OnInitDialog();
}

void CNotificationsPage::DoDataExchange(CDataExchange* pDX)
{
    CSettingsPage::DoDataExchange(pDX);
    DDX_Check(pDX, IDC_BANNER, m_settings.fBanner);
    DDX_Check(pDX, IDC_SOUND, m_settings.fSound);
    DDX_CBIndex(pDX, IDC_TONE, m_settings.tone);
    DDX_Number(pDX, IDC_REMINDER, m_settings.reminder, 1, 120);
}

/////////////////////////////////////////////////////////////////////////////
// CAccountsPage, with a tab control of its own

BOOL CAccountsPage::OnInitDialog()
{
    CSettingsPage::OnInitDialog();
    m_Tab.SetTabDialog(m_Tab.AddTab(_T("&Incoming")), new CIncomingPage(m_settings, this));
    m_Tab.SetTabDialog(m_Tab.AddTab(_T("&Outgoing")), new COutgoingPage(m_settings, this));
    InitTabControl(m_Tab, _T("Servers"), SFTTABSSTYLE_MODERN_I);
    InitializeTabControl(0, &m_Tab);    // shows the first tab and its page
    return FALSE;
}

void CAccountsPage::DoDataExchange(CDataExchange* pDX)
{
    CSettingsPage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_ACCOUNTTAB, m_Tab);
}

// The current page of this page's tab control also has to agree.
BOOL CAccountsPage::AllowSwitch()
{
    return ClosePossible() && CSettingsPage::AllowSwitch();
}

/////////////////////////////////////////////////////////////////////////////
// CStoragePage

void CStoragePage::DoDataExchange(CDataExchange* pDX)
{
    CSettingsPage::DoDataExchange(pDX);
    DDX_Number(pDX, IDC_KEEP, m_settings.keep, 1, 3650);
    DDX_Number(pDX, IDC_CACHE, m_settings.cache, 50, 20000);
    DDX_Check(pDX, IDC_COMPRESS, m_settings.fCompress);
}

/////////////////////////////////////////////////////////////////////////////
// CIncomingPage

BOOL CIncomingPage::OnInitDialog()
{
    FillCombo(IDC_INSECURITY, g_securities, _countof(g_securities));
    return CSettingsPage::OnInitDialog();
}

void CIncomingPage::DoDataExchange(CDataExchange* pDX)
{
    CSettingsPage::DoDataExchange(pDX);
    DDX_RequiredText(pDX, IDC_INSERVER, m_settings.strInServer);
    DDX_Number(pDX, IDC_INPORT, m_settings.inPort, 1, 65535);
    DDX_CBIndex(pDX, IDC_INSECURITY, m_settings.inSecurity);
}

/////////////////////////////////////////////////////////////////////////////
// COutgoingPage

BOOL COutgoingPage::OnInitDialog()
{
    FillCombo(IDC_OUTSECURITY, g_securities, _countof(g_securities));
    return CSettingsPage::OnInitDialog();
}

void COutgoingPage::DoDataExchange(CDataExchange* pDX)
{
    CSettingsPage::DoDataExchange(pDX);
    DDX_RequiredText(pDX, IDC_OUTSERVER, m_settings.strOutServer);
    DDX_Number(pDX, IDC_OUTPORT, m_settings.outPort, 1, 65535);
    DDX_CBIndex(pDX, IDC_OUTSECURITY, m_settings.outSecurity);
    DDX_Check(pDX, IDC_OUTSIGNIN, m_settings.fOutSignIn);
}
