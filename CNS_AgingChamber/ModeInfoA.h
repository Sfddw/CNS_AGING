#pragma once
#include "afxwin.h"


// CModeInfoA 대화 상자입니다.

class CModeInfoA : public CDialog {
	DECLARE_DYNAMIC(CModeInfoA)

public:
	CModeInfoA(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CModeInfoA();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_MODEL_INFO_A };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnEnChangeEdtTimingHorActiveA();
	afx_msg void OnEnChangeEdtTimingVerActiveA();
	afx_msg void OnEnChangeEdtTimingHorWidthA();
	afx_msg void OnEnChangeEdtTimingVerWidthA();
	afx_msg void OnEnChangeEdtTimingHorBPorchA();
	afx_msg void OnEnChangeEdtTimingVerBPorchA();
	afx_msg void OnEnChangeEdtTimingHorFPorchA();
	afx_msg void OnEnChangeEdtTimingVerFPorchA();
	afx_msg void OnEnChangeEdtAgingTotalTimeHourA();
	afx_msg void OnEnChangeEdtAgingTotalTimeMinA();
protected:
	LPMODELINFO		lpModelInfo;
	LPSYSTEMINFO	lpSystemInfo;
	LPWORKINFO		lpWorkInfo;

public:
	void Gf_initControlItems();
	void Gf_saveModelData(CString groupName, CString modelName);
	void Gf_copyMstToSlv(CString groupName, CString modelName);
	BOOL Gf_getModelLimitValue();

	CEdit m_edtHorTotalChA;
	CEdit m_edtHorActiveChA;
	CEdit m_edtHorWidthChA;
	CEdit m_edtHorBackPorchChA;
	CEdit m_edtHorFrontPorchChA;
	CEdit m_edtVerTotalChA;
	CEdit m_edtVerActiveChA;
	CEdit m_edtVerWidthChA;
	CEdit m_edtVerBackPorchChA;
	CEdit m_edtVerFrontPorchChA;
	CEdit m_edtMClkChA;

	CComboBox m_cboSignalTypeChA;
	CComboBox m_cboSignalBitChA;
	CComboBox m_cboSignalPixelTypeChA;
	CComboBox m_cboBitSawpChA;
	CComboBox m_cboLvdsRsSelChA;
	CComboBox m_cboOddEvenSelChA;
	CComboBox m_cboDpModuleSetMst;

	CEdit m_edtPwrVccChA;
	CEdit m_edtPwrVddChA;
	CEdit m_edtPwrVblChA;
	CEdit m_edtPwrVbrChA;
	CEdit m_edtPwrVccOffsetChA;
	CEdit m_edtPwrVddOffsetChA;
	CEdit m_edtPwrVblOffsetChA;
	CEdit m_edtPwrVccLowChA;
	CEdit m_edtPwrVccHighChA;
	CEdit m_edtPwrVddLowChA;
	CEdit m_edtPwrVddHighChA;
	CEdit m_edtPwrVblLowChA;
	CEdit m_edtPwrVblHighChA;
	CEdit m_edtPwrIccLowChA;
	CEdit m_edtPwrIccHighChA;
	CEdit m_edtPwrIddLowChA;
	CEdit m_edtPwrIddHighChA;
	CEdit m_edtPwrIblLowChA;
	CEdit m_edtPwrIblHighChA;

	CComboBox m_cboPwrOnSeqSel1ChA;
	CComboBox m_cboPwrOnSeqSel2ChA;
	CComboBox m_cboPwrOnSeqSel3ChA;
	CComboBox m_cboPwrOnSeqSel4ChA;
	CComboBox m_cboPwrOnSeqSel5ChA;
	CComboBox m_cboPwrOnSeqSel6ChA;
	CComboBox m_cboPwrOnSeqSel7ChA;
	CComboBox m_cboPwrOnSeqSel8ChA;
	CComboBox m_cboPwrOnSeqSel9ChA;
	CComboBox m_cboPwrOnSeqSel10ChA;
	CComboBox m_cboPwrOnSeqSel11ChA;

	CEdit m_edtPwrOnSeqDelay1ChA;
	CEdit m_edtPwrOnSeqDelay2ChA;
	CEdit m_edtPwrOnSeqDelay3ChA;
	CEdit m_edtPwrOnSeqDelay4ChA;
	CEdit m_edtPwrOnSeqDelay5ChA;
	CEdit m_edtPwrOnSeqDelay6ChA;
	CEdit m_edtPwrOnSeqDelay7ChA;
	CEdit m_edtPwrOnSeqDelay8ChA;
	CEdit m_edtPwrOnSeqDelay9ChA;
	CEdit m_edtPwrOnSeqDelay10ChA;

	CComboBox m_cboPwrOffSeqSel1ChA;
	CComboBox m_cboPwrOffSeqSel2ChA;
	CComboBox m_cboPwrOffSeqSel3ChA;
	CComboBox m_cboPwrOffSeqSel4ChA;
	CComboBox m_cboPwrOffSeqSel5ChA;
	CComboBox m_cboPwrOffSeqSel6ChA;
	CComboBox m_cboPwrOffSeqSel7ChA;
	CComboBox m_cboPwrOffSeqSel8ChA;
	CComboBox m_cboPwrOffSeqSel9ChA;
	CComboBox m_cboPwrOffSeqSel10ChA;
	CComboBox m_cboPwrOffSeqSel11ChA;

	CEdit m_edtPwrOffSeqDelay1ChA;
	CEdit m_edtPwrOffSeqDelay2ChA;
	CEdit m_edtPwrOffSeqDelay3ChA;
	CEdit m_edtPwrOffSeqDelay4ChA;
	CEdit m_edtPwrOffSeqDelay5ChA;
	CEdit m_edtPwrOffSeqDelay6ChA;
	CEdit m_edtPwrOffSeqDelay7ChA;
	CEdit m_edtPwrOffSeqDelay8ChA;
	CEdit m_edtPwrOffSeqDelay9ChA;
	CEdit m_edtPwrOffSeqDelay10ChA;

	CComboBox m_cboOddInvMode;
	CComboBox m_cboOddDimSelect;
	CEdit m_edtOddStringCount;
	CEdit m_edtOddStringCurrent;
	CEdit m_edtPwmFreqChA;
	CEdit m_edtPwmDutyChA;
	CComboBox m_cboUserCableCheckChA;

	CEdit m_edtAgingTotalTimeChA;
	CEdit m_edtAgingTotalTimeHourChA;
	CEdit m_edtAgingTotalTimeMinChA;

	CGradientStatic m_sttTimingSetTIt;
	CGradientStatic m_sttLcmInfoSetTIt;
	CGradientStatic m_sttPowerSetTIt;
	CGradientStatic m_sttPowerSeqSetTIt;
	CGradientStatic m_sttOthersSetTIt;
	CGradientStatic m_sttAgingSetTIt;
	CGradientStatic m_sttInvPwmSetTIt;
	CGradientStatic m_sttGpioNameTIt;

	CEdit m_edtGpioNameA0;
	CEdit m_edtGpioNameA1;
	CEdit m_edtGpioNameA2;
	CEdit m_edtGpioNameA3;
	CEdit m_edtGpioNameA4;
	CEdit m_edtGpioNameA5;

	CEdit m_edtPowerOffDelay;

	CEdit m_edtAlarmTotalTimeChA[MAX_ALARM];
	CEdit m_edtAlarmTotalTimeHourChA[MAX_ALARM];
	CEdit m_edtAlarmTotalTimeMinChA[MAX_ALARM];

protected:
	void Lf_calcHorResolution();
	void Lf_calcVerResolution();
	void Lf_initFontset();
	void Lf_initDesign();
	void Lf_itemEnableDisable(BOOL enb);
private:
	CFont mFont[FONT_IDX_MAX];
	CBrush Brush[COLOR_IDX_MAX];
public:
	virtual void OnOK();
	virtual void OnCancel();

	void OnEnChangeEdtAlarmTotalTime(int idx);
	afx_msg void OnEnChangeEdtAlarmTotalTimeHourA();
	afx_msg void OnEnChangeEdtAlarmTotalTimeHourA2();
	afx_msg void OnEnChangeEdtAlarmTotalTimeHourA3();
	afx_msg void OnEnChangeEdtAlarmTotalTimeHourA4();
	afx_msg void OnEnChangeEdtAlarmTotalTimeHourA5();
	afx_msg void OnEnChangeEdtAlarmTotalTimeMinA();
	afx_msg void OnEnChangeEdtAlarmTotalTimeMinA2();
	afx_msg void OnEnChangeEdtAlarmTotalTimeMinA3();
	afx_msg void OnEnChangeEdtAlarmTotalTimeMinA4();
	afx_msg void OnEnChangeEdtAlarmTotalTimeMinA5();
};
