/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "stdafx.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPage1 dialog


CPage1::CPage1(CWnd* pParent /*=NULL*/)
    : CSftTabsPage(CPage1::IDD, pParent)
{
    //{{AFX_DATA_INIT(CPage1)
    //}}AFX_DATA_INIT
}

void CPage1::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsPage::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CPage1)
    DDX_Control(pDX, IDC_TAB1_DISABLED, m_CtlTab1Disabled);
    //}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CPage1, CSftTabsPage)
    //{{AFX_MSG_MAP(CPage1)
    ON_BN_CLICKED(IDC_GDI_LOAD, OnGdiLoad)
    ON_BN_CLICKED(IDC_GDI_LOAD_HOT, OnGdiLoadHot)
    ON_BN_CLICKED(IDC_GDI_LOAD_DISABLED, OnGdiLoadDisabled)
    ON_BN_CLICKED(IDC_TAB1_DISABLED, OnTab1Disabled)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPage1 message handlers

BOOL CPage1::OnInitDialog()
{
    SftDarkMode_ApplyToDialog(m_hWnd);
    return CSftTabsPage::OnInitDialog();
}

void CPage1::LoadAnImage(int type)
{
    CFileDialog cf(TRUE);
    cf.m_ofn.lpstrFilter = TEXT("All\0*.*\0");
    if (IDOK == cf.DoModal()) {
        Gdiplus::Image* lpImage = (Gdiplus::Image*) SftTabs_LoadGDIPlusImageFromFile(cf.GetPathName());
        if (lpImage) {
            CMainDlg* pMain = GetMainDialog();
            SFTTABS_TAB Tab;
            pMain->m_Tab.GetTabInfo(0, &Tab); // we're updating the first tab
            if (type == 0)
                Sft_SetPictureGDIPlusImage(&Tab.TabPicture, lpImage);
            else if (type == 1)
                Sft_SetPictureGDIPlusImage(&Tab.TabPictureHot, lpImage);
            else
                Sft_SetPictureGDIPlusImage(&Tab.TabPictureDisabled, lpImage);
            pMain->m_Tab.SetTabInfo(0, &Tab);

            if (type == 0) {
                delete pMain->m_GDIPlusImage; // delete the current image
                pMain->m_GDIPlusImage = lpImage;
            } else if (type == 1) {
                delete pMain->m_GDIPlusImageHot; // delete the current image
                pMain->m_GDIPlusImageHot = lpImage;
            } else {
                delete pMain->m_GDIPlusImageDisabled; // delete the current image
                pMain->m_GDIPlusImageDisabled = lpImage;
            }
        }
    }
}

void CPage1::OnGdiLoad()
{
    LoadAnImage(0); // 0 = regular image
}

void CPage1::OnGdiLoadHot()
{
    LoadAnImage(1); // 1 = hot image
}

void CPage1::OnGdiLoadDisabled()
{
    LoadAnImage(2); // 2 = disabled image
}

void CPage1::OnTab1Disabled()
{
    CMainDlg* pMain = GetMainDialog();
    SFTTABS_TAB Tab;
    pMain->m_Tab.GetTabInfo(0, &Tab); // we're updating the first tab
    Tab.fEnabled = !m_CtlTab1Disabled.GetCheck();
    pMain->m_Tab.SetTabInfo(0, &Tab);
}

BOOL CPage1::AllowSwitch()
{
    if (!CSftTabsPage::AllowSwitch()) return FALSE;
    // reset checkbox as we're switching away from this tab
    m_CtlTab1Disabled.SetCheck(FALSE);
    // always enable the first tab so we can return to it
    CMainDlg* pMain = GetMainDialog();
    SFTTABS_TAB Tab;
    pMain->m_Tab.GetTabInfo(0, &Tab);
    Tab.fEnabled = TRUE;
    pMain->m_Tab.SetTabInfo(0, &Tab);
    return TRUE;
}