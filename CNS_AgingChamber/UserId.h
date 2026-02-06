#pragma once
#include "afxwin.h"


// CUserId 대화 상자입니다.

class CUserId : public CDialog {
	DECLARE_DYNAMIC(CUserId)

public:
	CUserId(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CUserId();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_USER_ID };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

protected:
	LPMODELINFO		lpModelInfo;
	LPSYSTEMINFO	lpSystemInfo;
	LPWORKINFO		lpWorkInfo;

protected:
	void Lf_initColorBrush();
	void Lf_initFontset();
	void Lf_initBtnIcon();

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnBnClickedBtnOk();

	CString m_sUserId;
	CStatic m_picUserID;

private:
	CFont mFont[FONT_IDX_MAX];
	CBrush mBrush[COLOR_IDX_MAX];



public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};
