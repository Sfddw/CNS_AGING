#pragma once
#include "afxwin.h"


// CModelScenario 대화 상자입니다.

class CModelScenario : public CDialog {
	DECLARE_DYNAMIC(CModelScenario)

public:
	CModelScenario(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CModelScenario();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_MODEL_SCENARIO };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnBnClickedChkSceCheckStep1();
	afx_msg void OnBnClickedChkSceCheckStep2();
	afx_msg void OnBnClickedChkSceCheckStep3();
	afx_msg void OnBnClickedChkSceCheckStep4();
	afx_msg void OnBnClickedChkSceCheckStep5();
	afx_msg void OnBnClickedChkSceCheckStep6();
	afx_msg void OnBnClickedChkSceCheckStep7();
	afx_msg void OnBnClickedChkSceCheckStep8();
	afx_msg void OnBnClickedChkSceCheckStep9();
	afx_msg void OnBnClickedChkSceCheckStep10();
	afx_msg void OnBnClickedChkSceCheckStep11();
	afx_msg void OnBnClickedChkSceCheckStep12();
	afx_msg void OnBnClickedChkSceCheckStep13();
	afx_msg void OnBnClickedChkSceCheckStep14();
	afx_msg void OnBnClickedChkSceCheckStep15();
	afx_msg void OnBnClickedChkSceCheckStep16();
	afx_msg void OnBnClickedChkSceCheckStep17();
	afx_msg void OnBnClickedChkSceCheckStep18();
	afx_msg void OnBnClickedChkSceCheckStep19();
	afx_msg void OnBnClickedChkSceCheckStep20();
	afx_msg void OnBnClickedBtnSceDefVccCha();
	afx_msg void OnBnClickedBtnSceDefVccChb();
	afx_msg void OnBnClickedBtnSceDefVddCha();
	afx_msg void OnBnClickedBtnSceDefVddChb();
	afx_msg void OnBnClickedBtnSceDefMclkCha();
	afx_msg void OnBnClickedBtnSceDefMclkChb();

protected:
	void Lf_initPatternGroup();
	void Lf_initScenarioInfo();
	void Lf_setDataScenarioInfo(int step);
	void Lf_enableScenarioStep(int step, BOOL enable);
	void Lf_initLocalValue();
	void Lf_initFontset();
	void Lf_itemEnableDisable(BOOL enb);

	LPMODELINFO		lpModelInfo;
	LPSYSTEMINFO	lpSystemInfo;
	LPWORKINFO		lpWorkInfo;

	CButton* m_pChkStepCheck[SCE_MAX_STEP];
	CEdit* m_pEdtStepTime[SCE_MAX_STEP];
	CComboBox* m_pCmbStepPattern[SCE_MAX_STEP];
	CEdit* m_pEdtStepVccChA[SCE_MAX_STEP];
	CEdit* m_pEdtStepVccChB[SCE_MAX_STEP];
	CEdit* m_pEdtStepVddChA[SCE_MAX_STEP];
	CEdit* m_pEdtStepVddChB[SCE_MAX_STEP];
	CEdit* m_pEdtStepVblMst[SCE_MAX_STEP];
	CEdit* m_pEdtStepVblSlv[SCE_MAX_STEP];
	CEdit* m_pEdtStepDotClkChA[SCE_MAX_STEP];
	CEdit* m_pEdtStepDotClkChB[SCE_MAX_STEP];
	CComboBox* m_pCmbStepOnOff[SCE_MAX_STEP];
	CEdit* m_pEdtStepDelay[SCE_MAX_STEP];

	//20-12-22 시나리오 추가 콤보박스
	CComboBox m_pCmbSelScenario;
	void Lf_initScenarioGroup();
	int lastSceIdx;

	BOOL _is_loaded = true;

public:
	void Gf_updateModelInfoScenario();
	void Gf_saveModelInfoScenario(CString groupName, CString modelName);

	CButton m_chkSceStep1;
	CButton m_chkSceStep2;
	CButton m_chkSceStep3;
	CButton m_chkSceStep4;
	CButton m_chkSceStep5;
	CButton m_chkSceStep6;
	CButton m_chkSceStep7;
	CButton m_chkSceStep8;
	CButton m_chkSceStep9;
	CButton m_chkSceStep10;
	CButton m_chkSceStep11;
	CButton m_chkSceStep12;
	CButton m_chkSceStep13;
	CButton m_chkSceStep14;
	CButton m_chkSceStep15;
	CButton m_chkSceStep16;
	CButton m_chkSceStep17;
	CButton m_chkSceStep18;
	CButton m_chkSceStep19;
	CButton m_chkSceStep20;
	CGradientStatic m_sttScenarioModeSetTit;

private:
	CFont mFont[FONT_IDX_MAX];
	CBrush Brush[COLOR_IDX_MAX];
public:
	afx_msg void OnBnClickedBtnSceDefVblMst();
	afx_msg void OnBnClickedBtnSceDefVblSlv();
	afx_msg void OnCbnSelchangeCmbSelsce();
	afx_msg void OnCbnEditchangeCmbSelsce();
	afx_msg void OnStnClickedSttSceTitTime();
	//	afx_msg void OnEnUpdateEdtSceTimeStep1();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep1();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep2();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep3();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep4();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep5();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep6();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep7();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep8();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep9();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep10();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep11();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep12();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep13();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep14();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep15();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep16();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep17();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep18();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep19();
	afx_msg void OnCbnSelchangeCmbSceOnoffStep20();
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
};
