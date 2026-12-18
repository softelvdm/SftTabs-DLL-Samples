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
// CPage2 dialog

CPage2::CPage2(CWnd* pParent /*=NULL*/)
    : CSftTabsPage(CPage2::IDD, pParent)
{
    //{{AFX_DATA_INIT(CPage2)
    //}}AFX_DATA_INIT

}

void CPage2::DoDataExchange(CDataExchange* pDX)
{
    CSftTabsPage::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CPage2)
    //}}AFX_DATA_MAP
}

BOOL CPage2::AllowSwitch()
{
    return TRUE;                        // Allow switching away from this page
}

BEGIN_MESSAGE_MAP(CPage2, CSftTabsPage)
    //{{AFX_MSG_MAP(CPage2)
    ON_BN_CLICKED(IDC_IMG_CHECKBOX, OnImgCheckbox)
    ON_BN_CLICKED(IDC_IMG_COLORSAMPLE, OnImgColorSample)
    ON_BN_CLICKED(IDC_IMG_IMAGELIST, OnImgImageList)
    ON_BN_CLICKED(IDC_IMG_ICON, OnImgIcon)
    ON_BN_CLICKED(IDC_IMG_BITMAP, OnImgBitmap)
    ON_BN_CLICKED(IDC_IMG_CLEAR, OnImgClear)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPage2 message handlers

BOOL CPage2::OnInitDialog()
{
    SftDarkMode_ApplyToDialog(m_hWnd);
    return CSftTabsPage::OnInitDialog();
}

void CPage2::OnImgCheckbox()
{
    CMainDlg* pMain = GetMainDialog();
    SFTTABS_TAB Tab;
    pMain->m_Tab.GetTabInfo(1, &Tab); // we're updating the second tab
    Tab.graph.location = SFTTABS_GRAPH_LEFT;
    Sft_SetPictureCheckBox(&Tab.TabPicture, 1, 16, 16, TRUE);
    pMain->m_Tab.SetTabInfo(1, &Tab);
}

void CPage2::OnImgColorSample()
{
    CMainDlg* pMain = GetMainDialog();
    SFTTABS_TAB Tab;
    pMain->m_Tab.GetTabInfo(1, &Tab); // we're updating the second tab
    Tab.graph.location = SFTTABS_GRAPH_BOTTOM;
    Sft_SetPictureColorSample(&Tab.TabPicture, 32, 16, RGB(0,255,0), RGB(128,128,128));
    pMain->m_Tab.SetTabInfo(1, &Tab);
}

void CPage2::OnImgImageList()
{
    CMainDlg* pMain = GetMainDialog();
    SFTTABS_TAB Tab;
    pMain->m_Tab.GetTabInfo(1, &Tab); // we're updating the second tab
    Tab.graph.location = SFTTABS_GRAPH_RIGHT;
    Sft_SetPictureImageList(&Tab.TabPicture, (HIMAGELIST) pMain->m_ImgList, 4, 1);
    pMain->m_Tab.SetTabInfo(1, &Tab);
}

void CPage2::OnImgIcon()
{
    CMainDlg* pMain = GetMainDialog();
    SFTTABS_TAB Tab;
    pMain->m_Tab.GetTabInfo(1, &Tab); // we're updating the second tab
    Tab.graph.location = SFTTABS_GRAPH_LEFT;
    Sft_SetPictureIcon(&Tab.TabPicture, pMain->m_hSampleIcon);
    pMain->m_Tab.SetTabInfo(1, &Tab);
}

void CPage2::OnImgBitmap()
{
    CMainDlg* pMain = GetMainDialog();
    SFTTABS_TAB Tab;
    pMain->m_Tab.GetTabInfo(1, &Tab); // we're updating the second tab
    Tab.graph.location = SFTTABS_GRAPH_LEFT;
    Sft_SetPictureBitmap(&Tab.TabPicture, (HBITMAP) pMain->m_SampleBitmap);
    pMain->m_Tab.SetTabInfo(1, &Tab);
}

void CPage2::OnImgClear()
{
    CMainDlg* pMain = GetMainDialog();
    SFTTABS_TAB Tab;
    pMain->m_Tab.GetTabInfo(1, &Tab); // we're updating the second tab
    Tab.graph.location = SFTTABS_GRAPH_NONE;
    Sft_ClearPicture(&Tab.TabPicture);
    Sft_ClearPicture(&Tab.TabPictureHot);
    Sft_ClearPicture(&Tab.TabPictureDisabled);
    pMain->m_Tab.SetTabInfo(1, &Tab);
}
