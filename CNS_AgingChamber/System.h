#pragma once
#include "afxwin.h"


// CSystem 대화 상자입니다.

class CSystem : public CDialog {
	DECLARE_DYNAMIC(CSystem)

public:
	CSystem(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSystem();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_SYSTEM };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

protected:
	LPMODELINFO		lpModelInfo;
	LPSYSTEMINFO	lpSystemInfo;
	LPWORKINFO		lpWorkInfo;

protected:
	void Lf_initControlItems();
	void Lf_initBtnIcon();
	void Lf_initFontset();
	void Lf_initColorBrush();
	void Lf_itemEnableDisable(BOOL enb);

public:
	CComboBox m_cboComport;
	afx_msg void OnBnClickedBtnSave();
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	CComboBox m_cmbSysLogInterval;
	CEdit m_edtEqpName;
	CEdit m_edtEthInitTime;
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	CBitmapButton m_btnSysSave;
	CBitmapButton m_btnSysCancel;

private:
	CFont mFont[FONT_IDX_MAX];
	CBrush mBrush[COLOR_IDX_MAX];

public:
	CComboBox m_cboTurnoffAfterAging;
	CEdit m_edtTempHighLimit;
	CEdit m_edtTempLowLimit;
};
