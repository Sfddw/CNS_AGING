#pragma once
#include "afxwin.h"


// CBmpInfo 대화 상자입니다.

class CBmpInfo : public CDialog {
	DECLARE_DYNAMIC(CBmpInfo)

public:
	CBmpInfo(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CBmpInfo();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_BMP_INFO };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

	LPMODELINFO		lpModelInfo;
	LPSYSTEMINFO	lpSystemInfo;
	LPWORKINFO		lpWorkInfo;

	CStatic* m_psttBmpStatusMst[10];
	CStatic* m_psttBmpStatusSlv[10];
	CStatic* m_psttMainBg[10];

private:
	CFont mFont[FONT_IDX_MAX];
	CBrush mBrush[COLOR_IDX_MAX];

protected:
	void Lf_initVariable();
	void Lf_initDesign();
	void Lf_initFont();
	void Lf_initColorBrush();
	void Lf_initBtnIcon();
	void Lf_initRegistrationPatternList();
	void Lf_initTotalPatternListBmp();
	void Lf_setPreviewArea(CRect* rc);
	void Lf_drawPatternPreview(CString pattern);
	void Lf_addedItemMstListControl(CString ptnName);
	void Lf_deleteItemListControl();
	void Lf_upItemListControl();
	void Lf_downItemListControl();
	void Lf_updateItemNumber();

	void Lf_addedItemSlvListControl(CString ptnName);
	void Lf_deleteItemSlvListControl();
	void Lf_upItemSlvListControl();
	void Lf_downItemSlvListControl();
	void Lf_updateSlvItemNumber();
	void Lf_setDoncheck(int channel);

	BOOL Lf_setBMPDownloadToPG(int nID);

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnBnClickedCancel();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnLbnSelchangeListBmpPattern();
	afx_msg void OnBnClickedBtnMstAdd();
	afx_msg void OnBnClickedBtnMstDel();
	afx_msg void OnBnClickedBtnMstUp();
	afx_msg void OnBnClickedBtnMstDown();
	afx_msg void OnBnClickedBtnSlvAdd();
	afx_msg void OnBnClickedBtnSlvDel();
	afx_msg void OnBnClickedBtnSlvUp();
	afx_msg void OnBnClickedBtnSlvDown();
	afx_msg void OnBnClickedBtnMstStart();
	afx_msg void OnBnClickedBtnSlvStart();

	CProgressCtrl m_progBmpUpload;

	CListBox m_lstBmpList;

	CListCtrl m_lcMstRegPattern;
	CListCtrl m_lcSlvRegPattern;

	CStatic m_sttPercentage;
	CStatic m_picPtnPreview;
	CStatic m_sttStatusBar;

	CGradientStatic m_sttBmpFileListTit;
	CGradientStatic m_sttMstRegableTit;
	CGradientStatic m_sttSlvRegableTit;
	CGradientStatic m_sttBmpPreview;

	CBitmapButton m_btnBmpCancel;
	afx_msg void OnBnClickedBtnMstslvStart();
};
