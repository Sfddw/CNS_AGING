#pragma once

// CAlarmMessageView 대화 상자

class CAlarmMessageView : public CDialog {
	DECLARE_DYNAMIC(CAlarmMessageView)

public:
	CAlarmMessageView(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CAlarmMessageView();

	// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ALARM_MSG_VIEW };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

protected:
	LPMODELINFO		lpModelInfo;
	//LPSYSTEMINFO	lpSystemInfo;
	//LPWORKINFO		lpWorkInfo;

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	CListBox m_lstErrorMsg;
	int alarm_idx = 0;

protected:
	void Lf_initFontset();
	void Lf_initColorBrush();
	void Lf_initBtnDesign();

private:
	CFont mFont[FONT_IDX_MAX];
	CBrush mBrush[COLOR_IDX_MAX];

public:
	afx_msg void OnBnClickedBtnClose();
	CBitmapButton m_btnExit;
	void Lf_setMessageView();
};
