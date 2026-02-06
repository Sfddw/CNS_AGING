#pragma once
#include "afxwin.h"


// CModeInfoB 대화 상자입니다.

class CModeInfoB : public CDialog {
	DECLARE_DYNAMIC(CModeInfoB)

public:
	CModeInfoB(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CModeInfoB();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_MODEL_INFO_B };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnEnChangeEdtTimingHorActiveB();
	afx_msg void OnEnChangeEdtTimingVerActiveB();
	afx_msg void OnEnChangeEdtTimingHorWidthB();
	afx_msg void OnEnChangeEdtTimingVerWidthB();
	afx_msg void OnEnChangeEdtTimingHorBPorchB();
	afx_msg void OnEnChangeEdtTimingVerBPorchB();
	afx_msg void OnEnChangeEdtTimingHorFPorchB();
	afx_msg void OnEnChangeEdtTimingVerFPorchB();

protected:
	LPMODELINFO		lpModelInfo;
	LPSYSTEMINFO	lpSystemInfo;
	LPWORKINFO		lpWorkInfo;


public:
	void Gf_initControlItems();
	void Gf_saveModelData(CString groupName, CString modelName);
	BOOL Gf_getModelLimitValue();

	CEdit m_edtHorTotalChB;
	CEdit m_edtHorActiveChB;
	CEdit m_edtHorWidthChB;
	CEdit m_edtHorBackPorchChB;
	CEdit m_edtHorFrontPorchChB;
	CEdit m_edtVerTotalChB;
	CEdit m_edtVerActiveChB;
	CEdit m_edtVerWidthChB;
	CEdit m_edtVerBackPorchChB;
	CEdit m_edtVerFrontPorchChB;
	CEdit m_edtMClkChB;

	CComboBox m_cboSignalTypeChB;
	CComboBox m_cboSignalBitChB;
	CComboBox m_cboSignalPixelTypeChB;
	CComboBox m_cboBitSawpChB;
	CComboBox m_cboLvdsRsSelChB;
	CComboBox m_cboOddEvenSelChB;
	CComboBox m_cboDpModuleSetSlv;

	CEdit m_edtPwrVccChB;
	CEdit m_edtPwrVddChB;
	CEdit m_edtPwrVblChB;
	CEdit m_edtPwrVbrChB;
	CEdit m_edtPwrVccOffsetChB;
	CEdit m_edtPwrVddOffsetChB;
	CEdit m_edtPwrVblOffsetChB;
	CEdit m_edtPwrVccLowChB;
	CEdit m_edtPwrVccHighChB;
	CEdit m_edtPwrVddLowChB;
	CEdit m_edtPwrVddHighChB;
	CEdit m_edtPwrVblLowChB;
	CEdit m_edtPwrVblHighChB;
	CEdit m_edtPwrIccLowChB;
	CEdit m_edtPwrIccHighChB;
	CEdit m_edtPwrIddLowChB;
	CEdit m_edtPwrIddHighChB;
	CEdit m_edtPwrIblLowChB;
	CEdit m_edtPwrIblHighChB;

	CComboBox m_cboPwrOnSeqSel1ChB;
	CComboBox m_cboPwrOnSeqSel2ChB;
	CComboBox m_cboPwrOnSeqSel3ChB;
	CComboBox m_cboPwrOnSeqSel4ChB;
	CComboBox m_cboPwrOnSeqSel5ChB;
	CComboBox m_cboPwrOnSeqSel6ChB;
	CComboBox m_cboPwrOnSeqSel7ChB;
	CComboBox m_cboPwrOnSeqSel8ChB;
	CComboBox m_cboPwrOnSeqSel9ChB;
	CComboBox m_cboPwrOnSeqSel10ChB;
	CComboBox m_cboPwrOnSeqSel11ChB;

	CEdit m_edtPwrOnSeqDelay1ChB;
	CEdit m_edtPwrOnSeqDelay2ChB;
	CEdit m_edtPwrOnSeqDelay3ChB;
	CEdit m_edtPwrOnSeqDelay4ChB;
	CEdit m_edtPwrOnSeqDelay5ChB;
	CEdit m_edtPwrOnSeqDelay6ChB;
	CEdit m_edtPwrOnSeqDelay7ChB;
	CEdit m_edtPwrOnSeqDelay8ChB;
	CEdit m_edtPwrOnSeqDelay9ChB;
	CEdit m_edtPwrOnSeqDelay10ChB;

	CComboBox m_cboPwrOffSeqSel1ChB;
	CComboBox m_cboPwrOffSeqSel2ChB;
	CComboBox m_cboPwrOffSeqSel3ChB;
	CComboBox m_cboPwrOffSeqSel4ChB;
	CComboBox m_cboPwrOffSeqSel5ChB;
	CComboBox m_cboPwrOffSeqSel6ChB;
	CComboBox m_cboPwrOffSeqSel7ChB;
	CComboBox m_cboPwrOffSeqSel8ChB;
	CComboBox m_cboPwrOffSeqSel9ChB;
	CComboBox m_cboPwrOffSeqSel10ChB;
	CComboBox m_cboPwrOffSeqSel11ChB;

	CEdit m_edtPwrOffSeqDelay1ChB;
	CEdit m_edtPwrOffSeqDelay2ChB;
	CEdit m_edtPwrOffSeqDelay3ChB;
	CEdit m_edtPwrOffSeqDelay4ChB;
	CEdit m_edtPwrOffSeqDelay5ChB;
	CEdit m_edtPwrOffSeqDelay6ChB;
	CEdit m_edtPwrOffSeqDelay7ChB;
	CEdit m_edtPwrOffSeqDelay8ChB;
	CEdit m_edtPwrOffSeqDelay9ChB;
	CEdit m_edtPwrOffSeqDelay10ChB;

	CComboBox m_cboInvModeB;
	CComboBox m_cboDimSelectB;
	CEdit m_edtEvenStringCount;
	CEdit m_edtEvenStringCurrent;
	CEdit m_edtPwmFreqChB;
	CEdit m_edtPwmDutyChB;

	CComboBox m_cboUserCableCheckChB;

	CGradientStatic m_sttTimingSetTItChB;
	CGradientStatic m_sttLcmInfoSetTItChB;
	CGradientStatic m_sttPowerSetTItChB;
	CGradientStatic m_sttPowerSeqSetTItChB;
	CGradientStatic m_sttOthersSetTItChB;
	CGradientStatic m_sttInvPwmSetTItB;
	CGradientStatic m_sttGpioNameTItB;

	CEdit m_edtGpioNameB0;
	CEdit m_edtGpioNameB1;
	CEdit m_edtGpioNameB2;
	CEdit m_edtGpioNameB3;
	CEdit m_edtGpioNameB4;
	CEdit m_edtGpioNameB5;

	CEdit m_edtPowerOffDelay;

protected:
	void Lf_calcHorResolution();
	void Lf_calcVerResolution();
	void Lf_initFontset();
	void Lf_initDesign();
	void Lf_itemEnableDisable(BOOL enb);

private:
	CFont mFont[FONT_IDX_MAX];
	CBrush Brush[COLOR_IDX_MAX];

	virtual void OnOK();
	virtual void OnCancel();
};
