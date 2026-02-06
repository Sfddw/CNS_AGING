#pragma once
#include "afxwin.h"


// CPatternInfo 대화 상자입니다.

class CPatternInfo : public CDialog {
	DECLARE_DYNAMIC(CPatternInfo)

public:
	CPatternInfo(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CPatternInfo();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_PATTERN_INFO };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnLbnSelchangeLstPtnGroupList();
	afx_msg void OnLbnSelchangeLstPtnRegptnList();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnBnClickedBtnPtnAddpattern();
	afx_msg void OnBnClickedBtnPtnDelpattern();
	afx_msg void OnBnClickedBtnPtnUppattern();
	afx_msg void OnBnClickedBtnPtnDownpattern();

	CListBox m_lstPtnGroupList;
	CListBox m_lstPtnRegptnList;
	CListBox m_lstPtnPatternList;
	CStatic m_picPtnPatternPreview;

	// 	CButton m_btnPtnNewGroup;
	// 	CButton m_btnPtnDelGroup;
	// 	CButton m_btnPtnGroupReload;


	// 	CBitmapButton m_btnPtnMain;
	// 	CButton m_btnPtnAddPattern;
	// 	CButton m_btnPtnDelPattern;
	// 	CButton m_btnPtnUpPattern;
	// 	CButton m_btnPtnDownPattern;

protected:
	void Lf_initDesing();
	void Lf_initFontset();
	void Lf_initColorBrush();
	void Lf_initRegPatternListLogical();
	void Lf_initRegPatternListBMP();
	void Lf_initPatternGroupList();
	void Lf_initPatternArea();
	void Lf_getPreviewArea(CRect* rc);
	void Lf_drawPatternPreview(CString pattern);
	void Lf_loadPatternList(CString patternGroup);
	void Lf_savePatternList();

	void Lf_addedItemListControl(CString patternName);
	int Lf_deleteItemListControl();
	void Lf_upItemListControl();
	void Lf_downItemListControl();
	void Lf_createPatternGroup();
	void Lf_confirmPatternNew();
	void Lf_deletePatternGroup();

private:
	CFont mFont[FONT_IDX_MAX];
	CBrush mBrush[COLOR_IDX_MAX];

public:
	afx_msg void OnLbnSelchangeLstPtnPatternList();
	afx_msg void OnPaint();
	CGradientStatic m_sttPtnGrpListTit;
	CGradientStatic m_sttRegisterableListTit;
	CGradientStatic m_sttPtnListTit;
	CBitmapButton m_btnMain;
	afx_msg void OnBnClickedBtnPtnMain();
	afx_msg void OnBnClickedBtnPtnNewgroup();
	afx_msg void OnBnClickedBtnPtnDeletegroup();
	afx_msg void OnBnClickedBtnPtnReload();
};
