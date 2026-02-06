#pragma once
#include "afxwin.h"


// CSensorView 대화 상자입니다.

class CSensorView : public CDialog {
	DECLARE_DYNAMIC(CSensorView)

public:
	CSensorView(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSensorView();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_SENSOR_VIEW };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
protected:
	LPMODELINFO		lpModelInfo;
	LPSYSTEMINFO	lpSystemInfo;
	LPWORKINFO		lpWorkInfo;

public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnDestroy();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnBnClickedBtnExit();
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	virtual BOOL OnInitDialog();

protected:
	void Lf_initBtnIcon();
	void Lf_initFontset();
	void Lf_initControlItem();
	void Lf_initColorBrush();

	CStatic* p_sttSideTemp[12];
	CStatic* p_sttTopTemp[12];

private:
	CFont mFont[FONT_IDX_MAX];
	CBrush mBrush[COLOR_IDX_MAX];

public:
	CBitmapButton m_btnExit;
	CStatic m_picSensorPosition;
};
