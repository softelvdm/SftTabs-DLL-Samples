/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

class CMainDlg : public CSftTabsDialog
{
// Construction
public:
    CMainDlg(CWnd* pParent = NULL);     // standard constructor
    ~CMainDlg();

    CSftTabs m_Tab;                      /* tab control */
    // bitmaps and icons for tab control.  Remember, they must
    // not be deleted while in use by SftTabs
    CBitmap m_SampleBitmap;              /* A sample bitmap */
    HICON m_hSampleIcon;                 /* A sample icon */
    CImageList m_ImgList;                /* Imagelist control */

    Gdiplus::Image* m_GDIPlusImage;     // GDI+ images
    Gdiplus::Image* m_GDIPlusImageHot;
    Gdiplus::Image* m_GDIPlusImageDisabled;

    HICON m_hIcon;                       /* Application icon */

// Dialog Data
    //{{AFX_DATA(CMainDlg)
    enum { IDD = IDD_DIALOG1 };
    CButton    m_CtlNext;
    CButton    m_CtlBack;
    //}}AFX_DATA

// Implementation
protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    // Generated message map functions
    //{{AFX_MSG(CMainDlg)
    virtual BOOL OnInitDialog();
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
    afx_msg void OnBack();
    afx_msg void OnNext();
    //}}AFX_MSG
    afx_msg void OnTabSwitched();
    afx_msg void OnTabImageClicked();
    afx_msg void OnTabImageDblClicked();
    DECLARE_MESSAGE_MAP()
};
