#pragma once
#include "afxwin.h"


// CErrorMassgeView 대화 상자입니다.

class CErrorMassgeView : public CDialog {
	DECLARE_DYNAMIC(CErrorMassgeView)

public:
	CErrorMassgeView(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CErrorMassgeView();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_ERROR_MSG_VIEW };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
protected:
	LPMODELINFO		lpModelInfo;
	LPSYSTEMINFO	lpSystemInfo;
	LPWORKINFO		lpWorkInfo;

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	CListBox m_lstErrorMsg;

protected:
	CString Lf_getMeasErrorName(int errIdx);
	CString Lf_getLimitSetValue(int ch, int name, int res);
	CString Lf_getLimitErrValue(int name, int val);
	void Lf_setMassageView();
	void Lf_initFontset();
	void Lf_initColorBrush();
	void Lf_initBtnDesign();

private:
	CFont mFont[FONT_IDX_MAX];
	CBrush mBrush[COLOR_IDX_MAX];

public:
	afx_msg void OnBnClickedBtnClose();
	CBitmapButton m_btnExit;
};
