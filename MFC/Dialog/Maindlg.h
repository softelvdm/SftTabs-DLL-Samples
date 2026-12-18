/****************************************************************************/
/* SftTabs/DLL 7.0 - Tab Control for C/C++                                  */
/* Copyright (C) 1994, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

class CMainDlg : public CSftTabsDialog
{
// Construction
public:
    CMainDlg(CWnd* pParent = NULL);     // standard constructor

    CSftTabs m_Tab;                      /* tab control */
    // bitmaps and icons for tab control.  Remember, they must
    // not be deleted while in use by SftTabs
    CBitmap m_SampleBitmap;              /* A sample bitmap */
    HICON m_hSampleIcon;                 /* A sample icon */
    HICON m_hIcon;                       /* App icon */

// Dialog Data
    //{{AFX_DATA(CMainDlg)
    enum { IDD = IDD_DIALOG1 };
        // NOTE: the ClassWizard will add data members here
    //}}AFX_DATA

// Implementation
protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    // Generated message map functions
    //{{AFX_MSG(CMainDlg)
    virtual BOOL OnInitDialog();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};
