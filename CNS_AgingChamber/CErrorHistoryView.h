#pragma once
#include "afxwin.h"

class CErrorHistoryView : public CDialog {
	DECLARE_DYNAMIC(CErrorHistoryView)

public:
	CErrorHistoryView(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CErrorHistoryView();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_ERROR_HSTR_VIEW };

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
	void Lf_setMassageView();
	void Lf_initFontset();
	void Lf_initColorBrush();
	void Lf_initBtnDesign();
	void read_log_file(COleDateTime date, CStringList& list);
	void open_log_file();

private:
	CFont mFont[FONT_IDX_MAX];
	CBrush mBrush[COLOR_IDX_MAX];

	const int SORT_ASC = 0;
	const int SORT_DESC = 1;
	int list_sort = SORT_ASC;

	CString current_file_name;

public:
	afx_msg void OnBnClickedBtnClose();
	CBitmapButton m_btnExit;
	afx_msg void OnDtnDatetimechangeLogdatepicker(NMHDR* pNMHDR, LRESULT* pResult);
	CDateTimeCtrl m_ctrlLogDateTime;
	CButton m_btn_sort;
	afx_msg void OnBnClickedBtnSort();
	afx_msg void OnBnClickedBtnOpen();
};
