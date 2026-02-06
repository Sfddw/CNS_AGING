#pragma once
#include "afxcmn.h"
#include "ModeInfoA.h"
#include "ModeInfoB.h"
#include "ModelScenario.h"
#include "XTabCtrl.h"
#include "afxwin.h"
// CModelBase 대화 상자입니다.

class CModelBase : public CDialog {
	DECLARE_DYNAMIC(CModelBase)

public:
	CModelBase(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CModelBase();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_MODEL_BASE };
	CModeInfoA* m_pModelInfoMst;
	CModeInfoB* m_pModelInfoSlv;
	CModelScenario* m_pModelInfoScenario;

	CWnd* m_pwndShow;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

protected:
	LPMODELINFO		lpModelInfo;
	LPSYSTEMINFO	lpSystemInfo;
	LPWORKINFO		lpWorkInfo;

public:
	virtual BOOL OnInitDialog();

	CXTabCtrl m_tabModelInfo;

protected:
	void Lf_initButtonIcon();
	void Lf_initTabControl();
	void Lf_initFontset();
	void Lf_initColorBrush();
	void Lf_saveModelInformation();
	void Lf_saveModelGroup(CString groupName);
	void Lf_loadCmbModModelGroup(BOOL bSelLastGroup);
	void Lf_loadCmbModModelList(BOOL bSelLastModel);

private:
	CFont mFontH1[FONT_IDX_MAX];
	CBrush Brush[COLOR_IDX_MAX];

public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	CComboBox m_cmbModModelGroup;
	CComboBox m_cmbModModelList;

	afx_msg void OnCbnEditchangeCmbModelGroup();
	afx_msg void OnCbnSelchangeCmbModelGroup();
	afx_msg void OnCbnEditchangeCmbModelName();
	afx_msg void OnCbnSelchangeCmbModelName();
	afx_msg void OnBnClickedBtnSave();
	afx_msg void OnBnClickedCancel();
	CBitmapButton m_btnSave;
	CBitmapButton m_btnCancel;
	CBitmapButton m_btnCopy;
	afx_msg void OnBnClickedBtnCopy();
};
