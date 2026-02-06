#pragma once


// CInitialize 대화 상자입니다.

class CInitialize : public CDialog {
	DECLARE_DYNAMIC(CInitialize)

public:
	CInitialize(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CInitialize();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_INITIALIZE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

protected:
	LPMODELINFO		lpModelInfo;
	LPSYSTEMINFO	lpSystemInfo;
	LPWORKINFO		lpWorkInfo;

	CStatic* m_psttGrpStatus[MAX_MAIN];

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT_PTR nIDEvent);

protected:
	void Lf_getEthernetConnected();
	void Lf_initVariable();
};
