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

#define WM_APP_FONTS    (WM_APP + 1)

#define STEPS           5
#define STEP_SCHEDULE   3               // only used when the backup is repeated

/////////////////////////////////////////////////////////////////////////////
// CMainDlg dialog

BEGIN_MESSAGE_MAP(CMainDlg, CSftTabsDialog)
    ON_BN_CLICKED(IDC_BACK, OnBack)
    ON_BN_CLICKED(IDC_NEXT, OnNext)
    ON_SFTTABSN_SWITCHED(IDC_TAB, OnTabSwitched)
    ON_MESSAGE(WM_DPICHANGED, OnDpiChanged)
    ON_MESSAGE(WM_APP_FONTS, OnAppFonts)
END_MESSAGE_MAP()

CMainDlg::CMainDlg(CWnd* pParent) : CSftTabsDialog(CMainDlg::IDD, pParent)
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
    m_backup = { _T("My files"), { TRUE, TRUE, FALSE, FALSE }, 0, _T("E:\\Backup"), TRUE, 1, 3, TRUE };
}

void CMainDlg::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_TAB, m_Tab);
}

BOOL CMainDlg::OnInitDialog()
{
    SFTTABS_CONTROL Ctl;

    CSftTabsDialog::OnInitDialog();
    SetIcon(m_hIcon, TRUE);

    // Every step is a tab with a page. The wizard style never shows the tabs, so the buttons switch between them.
    CWizardPage* pPages[STEPS] = {
        new CNamePage(m_backup, this), new CFilesPage(m_backup, this), new CDestinationPage(m_backup, this),
        new CSchedulePage(m_backup, this), new CSummaryPage(m_backup, this),    // deleted when the dialog is destroyed
    };
    m_Tab.SetVersion(SFTTABS_7_0);
    for (CWizardPage* pPage : pPages)
        m_Tab.SetTabDialog(m_Tab.AddTab(pPage->m_lpszTitle), pPage);
    m_Tab.GetControlInfo(&Ctl);
    Ctl.style = SFTTABSSTYLE_WIZARD;
    Ctl.nRows = 1;
    Ctl.fClientArea = TRUE;
    Ctl.fDialog = TRUE;
    Ctl.nDarkMode = SFTTABS_DARKMODE_AUTO;
    Ctl.nHighContrastMode = SFTTABS_HIGHCONTRAST_AUTO;
    m_Tab.SetControlInfo(&Ctl);

    SetFonts();
    SftDarkMode_ApplyToDialog(m_hWnd);
    CenterWindow();
    InitializeTabControl(0, &m_Tab);    // shows the first page
    ShowPage();
    FocusPage();
    return FALSE;                       // FocusPage has set the input focus
}

// The title and the current step have fonts of their own, for the DPI of the monitor that shows the dialog.
void CMainDlg::SetFonts()
{
    CFont oldTitleFont, oldBoldFont;    // deleted when no control uses them any more
    LOGFONT lf;

    oldTitleFont.Attach(m_TitleFont.Detach());
    oldBoldFont.Attach(m_BoldFont.Detach());
    GetFont()->GetLogFont(&lf);
    lf.lfWeight = FW_BOLD;
    lf.lfHeight = -MulDiv(8, m_Tab.GetDPI(), 72);
    m_BoldFont.CreateFontIndirect(&lf);
    lf.lfHeight = -MulDiv(12, m_Tab.GetDPI(), 72);
    m_TitleFont.CreateFontIndirect(&lf);
    GetDlgItem(IDC_TITLE)->SetFont(&m_TitleFont);
    ShowSteps();
}

LRESULT CMainDlg::OnDpiChanged(WPARAM wParam, LPARAM lParam)
{
    PostMessage(WM_APP_FONTS);          // after Windows has changed the controls
    return Default();
}

LRESULT CMainDlg::OnAppFonts(WPARAM wParam, LPARAM lParam)
{
    SetFonts();
    return 0;
}

/////////////////////////////////////////////////////////////////////////////
// Steps

CWizardPage* CMainDlg::GetPage(int index)
{
    return (CWizardPage*) m_Tab.GetTabDialog(index);
}

BOOL CMainDlg::IsLastStep()
{
    return m_Tab.GetCurrentTab() == STEPS - 1;
}

// Lists the steps next to the page. A disabled tab is skipped, so it isn't listed.
void CMainDlg::ShowSteps()
{
    int step = 0;

    for (int i = 0; i < STEPS; ++i) {
        SFTTABS_TAB Tab;
        CString strText;
        m_Tab.GetTabInfo(i, &Tab);
        if (!Tab.fEnabled)
            continue;
        CWnd* pStep = GetDlgItem(IDC_STEP1 + step);
        strText.Format(_T("%d.  %s"), ++step, GetPage(i)->m_lpszTitle);
        pStep->SetWindowText(strText);
        pStep->SetFont(i == m_Tab.GetCurrentTab() ? &m_BoldFont : GetFont());
    }
    for ( ; step < STEPS; ++step)
        SetDlgItemText(IDC_STEP1 + step, _T(""));
}

// Updates everything that depends on the current page
void CMainDlg::ShowPage()
{
    ShowSteps();
    SetDlgItemText(IDC_TITLE, GetPage(m_Tab.GetCurrentTab())->m_lpszTitle);
    SetDlgItemText(IDC_NEXT, IsLastStep() ? _T("&Finish") : _T("&Next >"));
    GetDlgItem(IDC_BACK)->EnableWindow(m_Tab.GetCurrentTab() > 0);
}

// Sets the input focus to the first control of the current page
void CMainDlg::FocusPage()
{
    CWizardPage* pPage = GetPage(m_Tab.GetCurrentTab());
    CWnd* pFirst = pPage->GetNextDlgTabItem(NULL);

    GotoDlgCtrl(pFirst && pPage->IsChild(pFirst) ? pFirst : GetDlgItem(IDC_NEXT));
    m_Tab.Announce(pPage->m_lpszTitle); // for screen readers
}

// Called by the pages when the user changes an option
void CMainDlg::SetModified(BOOL fModified)
{
    SFTTABS_TAB Tab;

    CSftTabsDialog::SetModified(fModified);
    m_Tab.GetTabInfo(STEP_SCHEDULE, &Tab);
    if (Tab.fEnabled != m_backup.fRepeat) {
        Tab.fEnabled = m_backup.fRepeat;
        m_Tab.SetTabInfo(STEP_SCHEDULE, &Tab);
        ShowSteps();
    }
}

// Also called when a screen reader switches between the tabs, which aren't shown
void CMainDlg::OnTabSwitched()
{
    ShowPage();
}

void CMainDlg::OnBack()
{
    m_Tab.SwitchTab(FALSE);             // skips disabled tabs, the base class shows the page
    FocusPage();
}

// The entries are only checked on the way forward, so the user can always go back.
void CMainDlg::OnNext()
{
    CWizardPage* pPage = GetPage(m_Tab.GetCurrentTab());

    if (!pPage->UpdateData(TRUE) || !pPage->IsComplete())
        return;
    if (IsLastStep()) {
        AfxMessageBox(_T("The backup \"") + m_backup.strName + _T("\" is set up."), MB_OK | MB_ICONINFORMATION);
        EndDialog(IDOK);
    } else {
        m_Tab.SwitchTab(TRUE);
        FocusPage();
    }
}

void CMainDlg::OnOK()
{
    OnNext();                           // the Enter key
}
