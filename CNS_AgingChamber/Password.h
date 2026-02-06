#pragma once


// CPassword 대화 상자입니다.

class CPassword : public CDialog {
	DECLARE_DYNAMIC(CPassword)

public:
	CPassword(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CPassword();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_PASSWORD };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	void InitLocalValue();
	void InitFontset();
	void InitColorBrush();
	void InitButtonIcon();
	void InitDesignMenu();

	void Lf_confirmPassword();

	int m_nPwMode;

private:
	CFont mFont[FONT_IDX_MAX];
	CBrush mBrush[COLOR_IDX_MAX];

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnBnClickedBtnPasConfirm();
	afx_msg void OnBnClickedBtnPasClose();

	CEdit m_edtPasPassword;
	CButton m_btnPasConfirm;
	CButton m_btnPasClose;
	CStatic m_sttPasTitle;
};
