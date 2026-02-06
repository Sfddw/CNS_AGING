// ModeInfoB.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "ModeInfoB.h"


// CModeInfoB 대화 상자입니다.

IMPLEMENT_DYNAMIC(CModeInfoB, CDialog)

CModeInfoB::CModeInfoB(CWnd* pParent /*=NULL*/) : CDialog(CModeInfoB::IDD, pParent) {}

CModeInfoB::~CModeInfoB() {}

void CModeInfoB::DoDataExchange(CDataExchange* pDX) {
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDT_TIMING_HOR_TOTAL_B, m_edtHorTotalChB);
	DDX_Control(pDX, IDC_EDT_TIMING_HOR_ACTIVE_B, m_edtHorActiveChB);
	DDX_Control(pDX, IDC_EDT_TIMING_HOR_WIDTH_B, m_edtHorWidthChB);
	DDX_Control(pDX, IDC_EDT_TIMING_HOR_B_PORCH_B, m_edtHorBackPorchChB);
	DDX_Control(pDX, IDC_EDT_TIMING_HOR_F_PORCH_B, m_edtHorFrontPorchChB);
	DDX_Control(pDX, IDC_EDT_TIMING_VER_TOTAL_B, m_edtVerTotalChB);
	DDX_Control(pDX, IDC_EDT_TIMING_VER_ACTIVE_B, m_edtVerActiveChB);
	DDX_Control(pDX, IDC_EDT_TIMING_VER_WIDTH_B, m_edtVerWidthChB);
	DDX_Control(pDX, IDC_EDT_TIMING_VER_B_PORCH_B, m_edtVerBackPorchChB);
	DDX_Control(pDX, IDC_EDT_TIMING_VER_F_PORCH_B, m_edtVerFrontPorchChB);
	DDX_Control(pDX, IDC_EDT_TIMING_MCLK_B, m_edtMClkChB);

	DDX_Control(pDX, IDC_CBO_SIGNAL_TYPE_B, m_cboSignalTypeChB);
	DDX_Control(pDX, IDC_CBO_SIGNAL_BIT_B, m_cboSignalBitChB);
	DDX_Control(pDX, IDC_CBO_SIGNAL_PIXEL_TYPE_B, m_cboSignalPixelTypeChB);
	DDX_Control(pDX, IDC_CBO_SIGNAL_MODE_B, m_cboBitSawpChB);
	DDX_Control(pDX, IDC_CBO_LVDS_RS_SEL_B, m_cboLvdsRsSelChB);
	DDX_Control(pDX, IDC_CBO_ODD_EVEN_B, m_cboOddEvenSelChB);
	DDX_Control(pDX, IDC_CBO_DP_MODULE_SET_SLV, m_cboDpModuleSetSlv);

	DDX_Control(pDX, IDC_EDT_PWR_VCC_B, m_edtPwrVccChB);
	DDX_Control(pDX, IDC_EDT_PWR_VDD_B, m_edtPwrVddChB);
	DDX_Control(pDX, IDC_EDT_PWR_VBL_B, m_edtPwrVblChB);
	DDX_Control(pDX, IDC_EDT_PWR_VCC_OFFSET_B, m_edtPwrVccOffsetChB);
	DDX_Control(pDX, IDC_EDT_PWR_VDD_OFFSET_B, m_edtPwrVddOffsetChB);
	DDX_Control(pDX, IDC_EDT_PWR_VBL_OFFSET_B, m_edtPwrVblOffsetChB);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_VCC_LOW_B, m_edtPwrVccLowChB);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_VCC_HIGH_B, m_edtPwrVccHighChB);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_VDD_LOW_B, m_edtPwrVddLowChB);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_VDD_HIGH_B, m_edtPwrVddHighChB);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_VBL_LOW_B, m_edtPwrVblLowChB);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_VBL_HIGH_B, m_edtPwrVblHighChB);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_ICC_LOW_B, m_edtPwrIccLowChB);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_ICC_HIGH_B, m_edtPwrIccHighChB);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_IDD_LOW_B, m_edtPwrIddLowChB);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_IDD_HIGH_B, m_edtPwrIddHighChB);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_IBL_LOW_B, m_edtPwrIblLowChB);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_IBL_HIGH_B, m_edtPwrIblHighChB);

	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ1_B, m_cboPwrOnSeqSel1ChB);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ2_B, m_cboPwrOnSeqSel2ChB);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ3_B, m_cboPwrOnSeqSel3ChB);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ4_B, m_cboPwrOnSeqSel4ChB);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ5_B, m_cboPwrOnSeqSel5ChB);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ6_B, m_cboPwrOnSeqSel6ChB);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ7_B, m_cboPwrOnSeqSel7ChB);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ8_B, m_cboPwrOnSeqSel8ChB);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ9_B, m_cboPwrOnSeqSel9ChB);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ10_B, m_cboPwrOnSeqSel10ChB);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ11_B, m_cboPwrOnSeqSel11ChB);
	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY1_B, m_edtPwrOnSeqDelay1ChB);
	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY2_B, m_edtPwrOnSeqDelay2ChB);
	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY3_B, m_edtPwrOnSeqDelay3ChB);
	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY4_B, m_edtPwrOnSeqDelay4ChB);
	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY5_B, m_edtPwrOnSeqDelay5ChB);
	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY6_B, m_edtPwrOnSeqDelay6ChB);
	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY7_B, m_edtPwrOnSeqDelay7ChB);
	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY8_B, m_edtPwrOnSeqDelay8ChB);
	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY9_B, m_edtPwrOnSeqDelay9ChB);
	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY10_B, m_edtPwrOnSeqDelay10ChB);

	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ1_B, m_cboPwrOffSeqSel1ChB);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ2_B, m_cboPwrOffSeqSel2ChB);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ3_B, m_cboPwrOffSeqSel3ChB);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ4_B, m_cboPwrOffSeqSel4ChB);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ5_B, m_cboPwrOffSeqSel5ChB);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ6_B, m_cboPwrOffSeqSel6ChB);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ7_B, m_cboPwrOffSeqSel7ChB);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ8_B, m_cboPwrOffSeqSel8ChB);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ9_B, m_cboPwrOffSeqSel9ChB);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ10_B, m_cboPwrOffSeqSel10ChB);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ11_B, m_cboPwrOffSeqSel11ChB);

	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY1_B, m_edtPwrOffSeqDelay1ChB);
	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY2_B, m_edtPwrOffSeqDelay2ChB);
	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY3_B, m_edtPwrOffSeqDelay3ChB);
	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY4_B, m_edtPwrOffSeqDelay4ChB);
	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY5_B, m_edtPwrOffSeqDelay5ChB);
	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY6_B, m_edtPwrOffSeqDelay6ChB);
	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY7_B, m_edtPwrOffSeqDelay7ChB);
	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY8_B, m_edtPwrOffSeqDelay8ChB);
	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY9_B, m_edtPwrOffSeqDelay9ChB);
	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY10_B, m_edtPwrOffSeqDelay10ChB);

	DDX_Control(pDX, IDC_EDT_PWM_FREQ_B, m_edtPwmFreqChB);
	DDX_Control(pDX, IDC_EDT_PWM_DUTY_B, m_edtPwmDutyChB);
	DDX_Control(pDX, IDC_CBO_USER_CABLE_CHECK_B, m_cboUserCableCheckChB);

	DDX_Control(pDX, IDC_STT_TIMING_TIT_B, m_sttTimingSetTItChB);
	DDX_Control(pDX, IDC_STT_LCM_INFO_SET_TIT_B, m_sttLcmInfoSetTItChB);
	DDX_Control(pDX, IDC_STT_POWER_SET_TIT_B, m_sttPowerSetTItChB);
	DDX_Control(pDX, IDC_STT_PWR_SEQ_SET_TIT_B, m_sttPowerSeqSetTItChB);
	DDX_Control(pDX, IDC_STT_OTER_SET_TIT_B, m_sttOthersSetTItChB);
	DDX_Control(pDX, IDC_EDT_PWR_VBR_B, m_edtPwrVbrChB);
	DDX_Control(pDX, IDC_STT_INVERTER_SET_TIT_B, m_sttInvPwmSetTItB);
	DDX_Control(pDX, IDC_STT_GPIO_NAME_SET_TIT_B, m_sttGpioNameTItB);
	DDX_Control(pDX, IDC_CBO_INV_MODE_B, m_cboInvModeB);
	DDX_Control(pDX, IDC_CBO_DIM_SELECT_B, m_cboDimSelectB);
	DDX_Control(pDX, IDC_EDT_LED_STRING_COUNT_B, m_edtEvenStringCount);
	DDX_Control(pDX, IDC_EDT_LED_STRING_CURRENT_B, m_edtEvenStringCurrent);

	DDX_Control(pDX, IDC_EDIT_GPIO_NAME_B0, m_edtGpioNameB0);
	DDX_Control(pDX, IDC_EDIT_GPIO_NAME_B1, m_edtGpioNameB1);
	DDX_Control(pDX, IDC_EDIT_GPIO_NAME_B2, m_edtGpioNameB2);
	DDX_Control(pDX, IDC_EDIT_GPIO_NAME_B3, m_edtGpioNameB3);
	DDX_Control(pDX, IDC_EDIT_GPIO_NAME_B4, m_edtGpioNameB4);
	DDX_Control(pDX, IDC_EDIT_GPIO_NAME_B5, m_edtGpioNameB5);

	DDX_Control(pDX, IDC_EDT_PWR_OFF_DELAY_S, m_edtPowerOffDelay);
}


BEGIN_MESSAGE_MAP(CModeInfoB, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_EN_CHANGE(IDC_EDT_TIMING_HOR_ACTIVE_B, &CModeInfoB::OnEnChangeEdtTimingHorActiveB)
	ON_EN_CHANGE(IDC_EDT_TIMING_VER_ACTIVE_B, &CModeInfoB::OnEnChangeEdtTimingVerActiveB)
	ON_EN_CHANGE(IDC_EDT_TIMING_HOR_WIDTH_B, &CModeInfoB::OnEnChangeEdtTimingHorWidthB)
	ON_EN_CHANGE(IDC_EDT_TIMING_VER_WIDTH_B, &CModeInfoB::OnEnChangeEdtTimingVerWidthB)
	ON_EN_CHANGE(IDC_EDT_TIMING_HOR_B_PORCH_B, &CModeInfoB::OnEnChangeEdtTimingHorBPorchB)
	ON_EN_CHANGE(IDC_EDT_TIMING_VER_B_PORCH_B, &CModeInfoB::OnEnChangeEdtTimingVerBPorchB)
	ON_EN_CHANGE(IDC_EDT_TIMING_HOR_F_PORCH_B, &CModeInfoB::OnEnChangeEdtTimingHorFPorchB)
	ON_EN_CHANGE(IDC_EDT_TIMING_VER_F_PORCH_B, &CModeInfoB::OnEnChangeEdtTimingVerFPorchB)
END_MESSAGE_MAP()


// CModeInfoB 메시지 처리기입니다.

BOOL CModeInfoB::OnInitDialog() {
	CDialog::OnInitDialog();

	lpSystemInfo = m_pApp->GetSystemInfo();
	lpModelInfo = m_pApp->GetModelInfo();
	lpWorkInfo = m_pApp->GetWorkInfo();

	Lf_initFontset();
	Lf_initDesign();
	Gf_initControlItems();

	if (m_pApp->m_bUserIdMaster == TRUE)
		Lf_itemEnableDisable(TRUE);
	else
		Lf_itemEnableDisable(FALSE);

	m_pApp->Gf_setGradientStatic02(&m_sttTimingSetTItChB, &mFont[6], TRUE);
	m_pApp->Gf_setGradientStatic02(&m_sttLcmInfoSetTItChB, &mFont[6], TRUE);
	m_pApp->Gf_setGradientStatic02(&m_sttPowerSetTItChB, &mFont[6], TRUE);
	m_pApp->Gf_setGradientStatic02(&m_sttPowerSeqSetTItChB, &mFont[6], TRUE);
	m_pApp->Gf_setGradientStatic02(&m_sttOthersSetTItChB, &mFont[6], TRUE);
	m_pApp->Gf_setGradientStatic02(&m_sttInvPwmSetTItB, &mFont[6], TRUE);
	m_pApp->Gf_setGradientStatic02(&m_sttGpioNameTItB, &mFont[6], TRUE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CModeInfoB::OnDestroy() {
	CDialog::OnDestroy();


	for (int i = 0; i < COLOR_IDX_MAX; i++)		Brush[i].DeleteObject();
	for (int i = 0; i < FONT_IDX_MAX; i++)		mFont[i].DeleteObject();
}

HBRUSH CModeInfoB::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	return hbr;
}

void CModeInfoB::Lf_initDesign() {
	CRect r;

	m_edtMClkChB.GetRect(r);
	r.left += 0;
	r.right += 0;
	r.top += 14;
	r.bottom += 2;
	m_edtMClkChB.SetRect(r);
}

void CModeInfoB::Lf_initFontset() {
	mFont[0].CreateFont(150, 70, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[1].CreateFont(60, 26, 0, 0, FW_BOLD, TRUE, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[2].CreateFont(40, 16, 0, 0, FW_BOLD, FALSE, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[3].CreateFont(30, 12, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[4].CreateFont(19, 8, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[5].CreateFont(26, 11, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[6].CreateFont(24, 9, 0, 0, FW_NORMAL, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[7].CreateFont(24, 9, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("Digital-7 Mono"));

	mFont[8].CreateFont(17, 7, 0, 0, FW_ULTRABOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("Digital-7 Mono"));

	mFont[9].CreateFont(17, 6, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
}

void CModeInfoB::Gf_initControlItems() {
	CString sdata = _T("");

	sdata.Format(_T("%d"), lpModelInfo->m_nEvenHorTotal);		m_edtHorTotalChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenHorActive);		m_edtHorActiveChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenHorWidth);		m_edtHorWidthChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenHorBackPorch);	m_edtHorBackPorchChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenHorFrontPorch);	m_edtHorFrontPorchChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenVerTotal);		m_edtVerTotalChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenVerActive);		m_edtVerActiveChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenVerWidth);		m_edtVerWidthChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenVerBackPorch);	m_edtVerBackPorchChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenVerFrontPorch);	m_edtVerFrontPorchChB.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenMainClock);	m_edtMClkChB.SetWindowText(sdata);

	m_cboSignalTypeChB.SetCurSel(lpModelInfo->m_nEvenSignalType);
	m_cboSignalBitChB.SetCurSel(lpModelInfo->m_nEvenSignalBit);
	m_cboSignalPixelTypeChB.SetCurSel(lpModelInfo->m_nEvenSignalPixel);
	m_cboBitSawpChB.SetCurSel(lpModelInfo->m_nEvenBitSwap);
	m_cboLvdsRsSelChB.SetCurSel(lpModelInfo->m_nEvenLvdsRsSel);
	m_cboOddEvenSelChB.SetCurSel(lpModelInfo->m_nEvenOddEvenSel);
	m_cboDpModuleSetSlv.SetCurSel(lpModelInfo->m_nSlvDpModuleSet);

	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenVoltVcc);			m_edtPwrVccChB.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenVoltVdd);			m_edtPwrVddChB.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenVoltVbl);			m_edtPwrVblChB.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenVoltVbr);			m_edtPwrVbrChB.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenVoltVccOffset);	m_edtPwrVccOffsetChB.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenVoltVddOffset);	m_edtPwrVddOffsetChB.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenVoltVblOffset);	m_edtPwrVblOffsetChB.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenLimitVccLow);		m_edtPwrVccLowChB.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenLimitVccHigh);		m_edtPwrVccHighChB.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenLimitVddLow);		m_edtPwrVddLowChB.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenLimitVddHigh);		m_edtPwrVddHighChB.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenLimitVblLow);		m_edtPwrVblLowChB.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenLimitVblHigh);		m_edtPwrVblHighChB.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenLimitIccLow);		m_edtPwrIccLowChB.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenLimitIccHigh);		m_edtPwrIccHighChB.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenLimitIddLow);		m_edtPwrIddLowChB.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenLimitIddHigh);		m_edtPwrIddHighChB.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenLimitIblLow);		m_edtPwrIblLowChB.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenLimitIblHigh);		m_edtPwrIblHighChB.SetWindowText(sdata);

	m_cboPwrOnSeqSel1ChB.SetCurSel(lpModelInfo->m_nEvenPwrOnSeqSel1);
	m_cboPwrOnSeqSel2ChB.SetCurSel(lpModelInfo->m_nEvenPwrOnSeqSel2);
	m_cboPwrOnSeqSel3ChB.SetCurSel(lpModelInfo->m_nEvenPwrOnSeqSel3);
	m_cboPwrOnSeqSel4ChB.SetCurSel(lpModelInfo->m_nEvenPwrOnSeqSel4);
	m_cboPwrOnSeqSel5ChB.SetCurSel(lpModelInfo->m_nEvenPwrOnSeqSel5);
	m_cboPwrOnSeqSel6ChB.SetCurSel(lpModelInfo->m_nEvenPwrOnSeqSel6);
	m_cboPwrOnSeqSel7ChB.SetCurSel(lpModelInfo->m_nEvenPwrOnSeqSel7);
	m_cboPwrOnSeqSel8ChB.SetCurSel(lpModelInfo->m_nEvenPwrOnSeqSel8);
	m_cboPwrOnSeqSel9ChB.SetCurSel(lpModelInfo->m_nEvenPwrOnSeqSel9);
	m_cboPwrOnSeqSel10ChB.SetCurSel(lpModelInfo->m_nEvenPwrOnSeqSel10);
	m_cboPwrOnSeqSel11ChB.SetCurSel(lpModelInfo->m_nEvenPwrOnSeqSel11);

	m_cboPwrOffSeqSel1ChB.SetCurSel(lpModelInfo->m_nEvenPwrOffSeqSel1);
	m_cboPwrOffSeqSel2ChB.SetCurSel(lpModelInfo->m_nEvenPwrOffSeqSel2);
	m_cboPwrOffSeqSel3ChB.SetCurSel(lpModelInfo->m_nEvenPwrOffSeqSel3);
	m_cboPwrOffSeqSel4ChB.SetCurSel(lpModelInfo->m_nEvenPwrOffSeqSel4);
	m_cboPwrOffSeqSel5ChB.SetCurSel(lpModelInfo->m_nEvenPwrOffSeqSel5);
	m_cboPwrOffSeqSel6ChB.SetCurSel(lpModelInfo->m_nEvenPwrOffSeqSel6);
	m_cboPwrOffSeqSel7ChB.SetCurSel(lpModelInfo->m_nEvenPwrOffSeqSel7);
	m_cboPwrOffSeqSel8ChB.SetCurSel(lpModelInfo->m_nEvenPwrOffSeqSel8);
	m_cboPwrOffSeqSel9ChB.SetCurSel(lpModelInfo->m_nEvenPwrOffSeqSel9);
	m_cboPwrOffSeqSel10ChB.SetCurSel(lpModelInfo->m_nEvenPwrOffSeqSel10);
	m_cboPwrOffSeqSel11ChB.SetCurSel(lpModelInfo->m_nEvenPwrOffSeqSel11);

	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOnSeqDelay1);		m_edtPwrOnSeqDelay1ChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOnSeqDelay2);		m_edtPwrOnSeqDelay2ChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOnSeqDelay3);		m_edtPwrOnSeqDelay3ChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOnSeqDelay4);		m_edtPwrOnSeqDelay4ChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOnSeqDelay5);		m_edtPwrOnSeqDelay5ChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOnSeqDelay6);		m_edtPwrOnSeqDelay6ChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOnSeqDelay7);		m_edtPwrOnSeqDelay7ChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOnSeqDelay8);		m_edtPwrOnSeqDelay8ChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOnSeqDelay9);		m_edtPwrOnSeqDelay9ChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOnSeqDelay10);	m_edtPwrOnSeqDelay10ChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOffSeqDelay1);	m_edtPwrOffSeqDelay1ChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOffSeqDelay2);	m_edtPwrOffSeqDelay2ChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOffSeqDelay3);	m_edtPwrOffSeqDelay3ChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOffSeqDelay4);	m_edtPwrOffSeqDelay4ChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOffSeqDelay5);	m_edtPwrOffSeqDelay5ChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOffSeqDelay6);	m_edtPwrOffSeqDelay6ChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOffSeqDelay7);	m_edtPwrOffSeqDelay7ChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOffSeqDelay8);	m_edtPwrOffSeqDelay8ChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOffSeqDelay9);	m_edtPwrOffSeqDelay9ChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwrOffSeqDelay10);	m_edtPwrOffSeqDelay10ChB.SetWindowText(sdata);

	sdata.Format(_T("%d"), lpModelInfo->m_nEvenStringCount);		m_edtEvenStringCount.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenStringCurrent);		m_edtEvenStringCurrent.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwmDuty);			m_edtPwmDutyChB.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nEvenPwmFreq);			m_edtPwmFreqChB.SetWindowText(sdata);
	m_cboUserCableCheckChB.SetCurSel(lpModelInfo->m_nEvenUserCableCheck);
	m_cboInvModeB.SetCurSel(lpModelInfo->m_nEvenInvMode);
	m_cboDimSelectB.SetCurSel(lpModelInfo->m_nEvenDimmingSelect);

	lpWorkInfo->m_dummyVccSlv.Format(_T("%.1f"), lpModelInfo->m_fEvenVoltVcc + lpModelInfo->m_fEvenVoltVccOffset);
	lpWorkInfo->m_dummyVddSlv.Format(_T("%.1f"), lpModelInfo->m_fEvenVoltVdd + lpModelInfo->m_fEvenVoltVddOffset);
	lpWorkInfo->m_dummyVblSlv.Format(_T("%.1f"), lpModelInfo->m_fEvenVoltVbl + lpModelInfo->m_fEvenVoltVblOffset);
	lpWorkInfo->m_dummyMClk_Even.Format(_T("%.2f"), lpModelInfo->m_fEvenMainClock);

	sdata.Format(_T("%s"), lpModelInfo->m_evenGPIO0Name);			m_edtGpioNameB0.SetWindowText(sdata);
	sdata.Format(_T("%s"), lpModelInfo->m_evenGPIO1Name);			m_edtGpioNameB1.SetWindowText(sdata);
	sdata.Format(_T("%s"), lpModelInfo->m_evenGPIO2Name);			m_edtGpioNameB2.SetWindowText(sdata);
	sdata.Format(_T("%s"), lpModelInfo->m_evenGPIO3Name);			m_edtGpioNameB3.SetWindowText(sdata);
	sdata.Format(_T("%s"), lpModelInfo->m_evenGPIO4Name);			m_edtGpioNameB4.SetWindowText(sdata);
	sdata.Format(_T("%s"), lpModelInfo->m_evenGPIO5Name);			m_edtGpioNameB5.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_EvenPwrOffDelay);			m_edtPowerOffDelay.SetWindowText(sdata);
}

void CModeInfoB::Gf_saveModelData(CString groupName, CString modelName) {
	CString sdata = _T("");

	m_edtMClkChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenMainClock = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("MAIN_CLOCK"), lpModelInfo->m_fEvenMainClock);

	m_edtHorTotalChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenHorTotal = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("HOR_TOTAL"), lpModelInfo->m_nEvenHorTotal);

	m_edtHorActiveChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenHorActive = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("HOR_ACTIVE"), lpModelInfo->m_nEvenHorActive);

	m_edtHorWidthChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenHorWidth = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("HOR_WIDTH"), lpModelInfo->m_nEvenHorWidth);

	m_edtHorBackPorchChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenHorBackPorch = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("HOR_BACKPORCH"), lpModelInfo->m_nEvenHorBackPorch);

	m_edtHorFrontPorchChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenHorFrontPorch = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("HOR_FRONTPORCH"), lpModelInfo->m_nEvenHorFrontPorch);

	m_edtVerTotalChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenVerTotal = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VER_TOTAL"), lpModelInfo->m_nEvenVerTotal);

	m_edtVerActiveChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenVerActive = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VER_ACTIVE"), lpModelInfo->m_nEvenVerActive);

	m_edtVerWidthChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenVerWidth = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VER_WIDTH"), lpModelInfo->m_nEvenVerWidth);

	m_edtVerBackPorchChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenVerBackPorch = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VER_BACKPORCH"), lpModelInfo->m_nEvenVerBackPorch);

	m_edtVerFrontPorchChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenVerFrontPorch = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VER_FRONTPORCH"), lpModelInfo->m_nEvenVerFrontPorch);

	lpModelInfo->m_nEvenSignalType = m_cboSignalTypeChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("SIGNAL_TYPE"), lpModelInfo->m_nEvenSignalType);

	lpModelInfo->m_nEvenSignalBit = m_cboSignalBitChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("SIGNAL_BIT"), lpModelInfo->m_nEvenSignalBit);

	lpModelInfo->m_nEvenSignalPixel = m_cboSignalPixelTypeChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("SIGNAL_PIXEL"), lpModelInfo->m_nEvenSignalPixel);

	lpModelInfo->m_nEvenBitSwap = m_cboBitSawpChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("BIT_SWAP"), lpModelInfo->m_nEvenBitSwap);

	lpModelInfo->m_nEvenLvdsRsSel = m_cboLvdsRsSelChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LVDS_RS_SEL"), lpModelInfo->m_nEvenLvdsRsSel);

	lpModelInfo->m_nEvenOddEvenSel = m_cboOddEvenSelChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ODD_EVEN_SEL"), lpModelInfo->m_nEvenOddEvenSel);

	lpModelInfo->m_nSlvDpModuleSet = m_cboDpModuleSetSlv.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("DP_MODULE_SET"), lpModelInfo->m_nSlvDpModuleSet);

	m_edtPwrVccChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenVoltVcc = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VCC"), lpModelInfo->m_fEvenVoltVcc);

	m_edtPwrVddChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenVoltVdd = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VDD"), lpModelInfo->m_fEvenVoltVdd);

	m_edtPwrVblChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenVoltVbl = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VBL"), lpModelInfo->m_fEvenVoltVbl);

	m_edtPwrVbrChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenVoltVbr = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VBR"), lpModelInfo->m_fEvenVoltVbr);

	m_edtPwrVccOffsetChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenVoltVccOffset = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VCC_OFFSET"), lpModelInfo->m_fEvenVoltVccOffset);

	m_edtPwrVddOffsetChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenVoltVddOffset = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VDD_OFFSET"), lpModelInfo->m_fEvenVoltVddOffset);

	m_edtPwrVblOffsetChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenVoltVblOffset = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VBL_OFFSET"), lpModelInfo->m_fEvenVoltVblOffset);

	m_edtPwrVccLowChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenLimitVccLow = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_VCC_LOW"), lpModelInfo->m_fEvenLimitVccLow);

	m_edtPwrVccHighChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenLimitVccHigh = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_VCC_HIGH"), lpModelInfo->m_fEvenLimitVccHigh);

	m_edtPwrVddLowChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenLimitVddLow = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_VDD_LOW"), lpModelInfo->m_fEvenLimitVddLow);

	m_edtPwrVddHighChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenLimitVddHigh = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_VDD_HIGH"), lpModelInfo->m_fEvenLimitVddHigh);

	m_edtPwrVblLowChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenLimitVblLow = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_VBL_LOW"), lpModelInfo->m_fEvenLimitVblLow);

	m_edtPwrVblHighChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenLimitVblHigh = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_VBL_HIGH"), lpModelInfo->m_fEvenLimitVblHigh);

	m_edtPwrIccLowChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenLimitIccLow = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_ICC_LOW"), lpModelInfo->m_fEvenLimitIccLow);

	m_edtPwrIccHighChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenLimitIccHigh = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_ICC_HIGH"), lpModelInfo->m_fEvenLimitIccHigh);

	m_edtPwrIddLowChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenLimitIddLow = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_IDD_LOW"), lpModelInfo->m_fEvenLimitIddLow);

	m_edtPwrIddHighChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenLimitIddHigh = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_IDD_HIGH"), lpModelInfo->m_fEvenLimitIddHigh);

	m_edtPwrIblLowChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenLimitIblLow = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_IBL_LOW"), lpModelInfo->m_fEvenLimitIblLow);

	m_edtPwrIblHighChB.GetWindowText(sdata);
	lpModelInfo->m_fEvenLimitIblHigh = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_IBL_HIGH"), lpModelInfo->m_fEvenLimitIblHigh);

	lpModelInfo->m_nEvenPwrOnSeqSel1 = m_cboPwrOnSeqSel1ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL1"), lpModelInfo->m_nEvenPwrOnSeqSel1);

	lpModelInfo->m_nEvenPwrOnSeqSel2 = m_cboPwrOnSeqSel2ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL2"), lpModelInfo->m_nEvenPwrOnSeqSel2);

	lpModelInfo->m_nEvenPwrOnSeqSel3 = m_cboPwrOnSeqSel3ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL3"), lpModelInfo->m_nEvenPwrOnSeqSel3);

	lpModelInfo->m_nEvenPwrOnSeqSel4 = m_cboPwrOnSeqSel4ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL4"), lpModelInfo->m_nEvenPwrOnSeqSel4);

	lpModelInfo->m_nEvenPwrOnSeqSel5 = m_cboPwrOnSeqSel5ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL5"), lpModelInfo->m_nEvenPwrOnSeqSel5);

	lpModelInfo->m_nEvenPwrOnSeqSel6 = m_cboPwrOnSeqSel6ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL6"), lpModelInfo->m_nEvenPwrOnSeqSel6);

	lpModelInfo->m_nEvenPwrOnSeqSel7 = m_cboPwrOnSeqSel7ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL7"), lpModelInfo->m_nEvenPwrOnSeqSel7);

	lpModelInfo->m_nEvenPwrOnSeqSel8 = m_cboPwrOnSeqSel8ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL8"), lpModelInfo->m_nEvenPwrOnSeqSel8);

	lpModelInfo->m_nEvenPwrOnSeqSel9 = m_cboPwrOnSeqSel9ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL9"), lpModelInfo->m_nEvenPwrOnSeqSel9);

	lpModelInfo->m_nEvenPwrOnSeqSel10 = m_cboPwrOnSeqSel10ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL10"), lpModelInfo->m_nEvenPwrOnSeqSel10);

	lpModelInfo->m_nEvenPwrOnSeqSel11 = m_cboPwrOnSeqSel11ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL11"), lpModelInfo->m_nEvenPwrOnSeqSel11);

	m_edtPwrOnSeqDelay1ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOnSeqDelay1 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY1"), lpModelInfo->m_nEvenPwrOnSeqDelay1);

	m_edtPwrOnSeqDelay2ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOnSeqDelay2 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY2"), lpModelInfo->m_nEvenPwrOnSeqDelay2);

	m_edtPwrOnSeqDelay3ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOnSeqDelay3 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY3"), lpModelInfo->m_nEvenPwrOnSeqDelay3);

	m_edtPwrOnSeqDelay4ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOnSeqDelay4 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY4"), lpModelInfo->m_nEvenPwrOnSeqDelay4);

	m_edtPwrOnSeqDelay5ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOnSeqDelay5 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY5"), lpModelInfo->m_nEvenPwrOnSeqDelay5);

	m_edtPwrOnSeqDelay6ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOnSeqDelay6 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY6"), lpModelInfo->m_nEvenPwrOnSeqDelay6);

	m_edtPwrOnSeqDelay7ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOnSeqDelay7 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY7"), lpModelInfo->m_nEvenPwrOnSeqDelay7);

	m_edtPwrOnSeqDelay8ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOnSeqDelay8 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY8"), lpModelInfo->m_nEvenPwrOnSeqDelay8);

	m_edtPwrOnSeqDelay9ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOnSeqDelay9 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY9"), lpModelInfo->m_nEvenPwrOnSeqDelay9);

	m_edtPwrOnSeqDelay10ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOnSeqDelay10 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY10"), lpModelInfo->m_nEvenPwrOnSeqDelay10);

	lpModelInfo->m_nEvenPwrOffSeqSel1 = m_cboPwrOffSeqSel1ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL1"), lpModelInfo->m_nEvenPwrOffSeqSel1);

	lpModelInfo->m_nEvenPwrOffSeqSel2 = m_cboPwrOffSeqSel2ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL2"), lpModelInfo->m_nEvenPwrOffSeqSel2);

	lpModelInfo->m_nEvenPwrOffSeqSel3 = m_cboPwrOffSeqSel3ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL3"), lpModelInfo->m_nEvenPwrOffSeqSel3);

	lpModelInfo->m_nEvenPwrOffSeqSel4 = m_cboPwrOffSeqSel4ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL4"), lpModelInfo->m_nEvenPwrOffSeqSel4);

	lpModelInfo->m_nEvenPwrOffSeqSel5 = m_cboPwrOffSeqSel5ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL5"), lpModelInfo->m_nEvenPwrOffSeqSel5);

	lpModelInfo->m_nEvenPwrOffSeqSel6 = m_cboPwrOffSeqSel6ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL6"), lpModelInfo->m_nEvenPwrOffSeqSel6);

	lpModelInfo->m_nEvenPwrOffSeqSel7 = m_cboPwrOffSeqSel7ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL7"), lpModelInfo->m_nEvenPwrOffSeqSel7);

	lpModelInfo->m_nEvenPwrOffSeqSel8 = m_cboPwrOffSeqSel8ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL8"), lpModelInfo->m_nEvenPwrOffSeqSel8);

	lpModelInfo->m_nEvenPwrOffSeqSel9 = m_cboPwrOffSeqSel9ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL9"), lpModelInfo->m_nEvenPwrOffSeqSel9);

	lpModelInfo->m_nEvenPwrOffSeqSel10 = m_cboPwrOffSeqSel10ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL10"), lpModelInfo->m_nEvenPwrOffSeqSel10);

	lpModelInfo->m_nEvenPwrOffSeqSel11 = m_cboPwrOffSeqSel11ChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL11"), lpModelInfo->m_nEvenPwrOffSeqSel11);

	m_edtPwrOffSeqDelay1ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOffSeqDelay1 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY1"), lpModelInfo->m_nEvenPwrOffSeqDelay1);

	m_edtPwrOffSeqDelay2ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOffSeqDelay2 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY2"), lpModelInfo->m_nEvenPwrOffSeqDelay2);

	m_edtPwrOffSeqDelay3ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOffSeqDelay3 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY3"), lpModelInfo->m_nEvenPwrOffSeqDelay3);

	m_edtPwrOffSeqDelay4ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOffSeqDelay4 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY4"), lpModelInfo->m_nEvenPwrOffSeqDelay4);

	m_edtPwrOffSeqDelay5ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOffSeqDelay5 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY5"), lpModelInfo->m_nEvenPwrOffSeqDelay5);

	m_edtPwrOffSeqDelay6ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOffSeqDelay6 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY6"), lpModelInfo->m_nEvenPwrOffSeqDelay6);

	m_edtPwrOffSeqDelay7ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOffSeqDelay7 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY7"), lpModelInfo->m_nEvenPwrOffSeqDelay7);

	m_edtPwrOffSeqDelay8ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOffSeqDelay8 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY8"), lpModelInfo->m_nEvenPwrOffSeqDelay8);

	m_edtPwrOffSeqDelay9ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOffSeqDelay9 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY9"), lpModelInfo->m_nEvenPwrOffSeqDelay9);

	m_edtPwrOffSeqDelay10ChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwrOffSeqDelay10 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY10"), lpModelInfo->m_nEvenPwrOffSeqDelay10);


	lpModelInfo->m_nEvenInvMode = m_cboInvModeB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("INV_MODE"), lpModelInfo->m_nEvenInvMode);

	lpModelInfo->m_nEvenDimmingSelect = m_cboDimSelectB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("DIMMING_SELECT"), lpModelInfo->m_nEvenDimmingSelect);

	m_edtPwmFreqChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwmFreq = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("PWM_FREQ"), lpModelInfo->m_nEvenPwmFreq);

	m_edtPwmDutyChB.GetWindowText(sdata);
	lpModelInfo->m_nEvenPwmDuty = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("PWM_DUTY"), lpModelInfo->m_nEvenPwmDuty);

	m_edtEvenStringCount.GetWindowText(sdata);
	lpModelInfo->m_nEvenStringCount = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("STRING_COUNT"), lpModelInfo->m_nEvenStringCount);

	m_edtEvenStringCurrent.GetWindowText(sdata);
	lpModelInfo->m_nEvenStringCurrent = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("STRING_CURRENT"), lpModelInfo->m_nEvenStringCurrent);

	lpModelInfo->m_nEvenUserCableCheck = m_cboUserCableCheckChB.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("USER_CABLE_CHECK"), lpModelInfo->m_nEvenUserCableCheck);

	m_edtGpioNameB0.GetWindowText(sdata);
	lpModelInfo->m_oddGPIO0Name = sdata;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("GPIO_0_NAME"), lpModelInfo->m_oddGPIO0Name);

	m_edtGpioNameB1.GetWindowText(sdata);
	lpModelInfo->m_oddGPIO1Name = sdata;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("GPIO_1_NAME"), lpModelInfo->m_oddGPIO1Name);

	m_edtGpioNameB2.GetWindowText(sdata);
	lpModelInfo->m_oddGPIO2Name = sdata;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("GPIO_2_NAME"), lpModelInfo->m_oddGPIO2Name);

	m_edtGpioNameB3.GetWindowText(sdata);
	lpModelInfo->m_oddGPIO3Name = sdata;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("GPIO_3_NAME"), lpModelInfo->m_oddGPIO3Name);

	m_edtGpioNameB4.GetWindowText(sdata);
	lpModelInfo->m_oddGPIO4Name = sdata;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("GPIO_4_NAME"), lpModelInfo->m_oddGPIO4Name);

	m_edtGpioNameB5.GetWindowText(sdata);
	lpModelInfo->m_oddGPIO5Name = sdata;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("GPIO_5_NAME"), lpModelInfo->m_oddGPIO5Name);

	m_edtPowerOffDelay.GetWindowText(sdata);
	lpModelInfo->m_EvenPwrOffDelay = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("POWER_OFF_DELAY"), lpModelInfo->m_EvenPwrOffDelay);

	lpWorkInfo->m_dummyVccSlv.Format(_T("%.1f"), lpModelInfo->m_fEvenVoltVcc + lpModelInfo->m_fEvenVoltVccOffset);
	lpWorkInfo->m_dummyVddSlv.Format(_T("%.1f"), lpModelInfo->m_fEvenVoltVdd + lpModelInfo->m_fEvenVoltVddOffset);
	lpWorkInfo->m_dummyVblSlv.Format(_T("%.1f"), lpModelInfo->m_fEvenVoltVbl + lpModelInfo->m_fEvenVoltVblOffset);
	lpWorkInfo->m_dummyMClk_Even.Format(_T("%.2f"), lpModelInfo->m_fEvenMainClock);
}

void CModeInfoB::OnEnChangeEdtTimingHorActiveB() {
	Lf_calcHorResolution();
}

void CModeInfoB::OnEnChangeEdtTimingVerActiveB() {
	Lf_calcVerResolution();
}

void CModeInfoB::OnEnChangeEdtTimingHorWidthB() {
	Lf_calcHorResolution();
}

void CModeInfoB::OnEnChangeEdtTimingVerWidthB() {
	Lf_calcVerResolution();
}

void CModeInfoB::OnEnChangeEdtTimingHorBPorchB() {
	Lf_calcHorResolution();
}

void CModeInfoB::OnEnChangeEdtTimingVerBPorchB() {
	Lf_calcVerResolution();
}

void CModeInfoB::OnEnChangeEdtTimingHorFPorchB() {
	Lf_calcHorResolution();
}

void CModeInfoB::OnEnChangeEdtTimingVerFPorchB() {
	Lf_calcVerResolution();
}

void CModeInfoB::Lf_calcHorResolution() {
	CString text;

	GetDlgItem(IDC_EDT_TIMING_HOR_ACTIVE_B)->GetWindowText(text);
	const int active = _ttoi(text);
	GetDlgItem(IDC_EDT_TIMING_HOR_WIDTH_B)->GetWindowText(text);
	const int width = _ttoi(text);
	GetDlgItem(IDC_EDT_TIMING_HOR_B_PORCH_B)->GetWindowText(text);
	const int bp = _ttoi(text);
	GetDlgItem(IDC_EDT_TIMING_HOR_F_PORCH_B)->GetWindowText(text);
	const int fp = _ttoi(text);

	text.Format(_T("%d"), active + width + bp + fp);
	GetDlgItem(IDC_EDT_TIMING_HOR_TOTAL_B)->SetWindowText(text);
}

void CModeInfoB::Lf_calcVerResolution() {
	CString text;

	GetDlgItem(IDC_EDT_TIMING_VER_ACTIVE_B)->GetWindowText(text);
	const int active = _ttoi(text);
	GetDlgItem(IDC_EDT_TIMING_VER_WIDTH_B)->GetWindowText(text);
	const int width = _ttoi(text);
	GetDlgItem(IDC_EDT_TIMING_VER_B_PORCH_B)->GetWindowText(text);
	const int bp = _ttoi(text);
	GetDlgItem(IDC_EDT_TIMING_VER_F_PORCH_B)->GetWindowText(text);
	const int fp = _ttoi(text);

	text.Format(_T("%d"), active + width + bp + fp);
	GetDlgItem(IDC_EDT_TIMING_VER_TOTAL_B)->SetWindowText(text);
}

void CModeInfoB::OnPaint() {
	CPaintDC dc(this); // device context for painting
}

BOOL CModeInfoB::Gf_getModelLimitValue() {
	CString sdata = _T("");
	float fLimit = 0.0, fdata;

	GetDlgItem(IDC_EDT_PWR_LIMIT_VCC_HIGH_B)->GetWindowText(sdata);
	fLimit = (float)_tstof(sdata);

	GetDlgItem(IDC_EDT_PWR_VCC_B)->GetWindowText(sdata);
	fdata = (float)_tstof(sdata);

	GetDlgItem(IDC_EDT_PWR_VCC_OFFSET_B)->GetWindowText(sdata);
	fdata += (float)_tstof(sdata);

	if (fdata > fLimit) {
		AfxMessageBox(_T("채널B. VCC입력값이 Limit값보다 큽니다. 설정을 다시 하세요."), MB_OK | MB_ICONERROR);
		return FALSE;
	}

	GetDlgItem(IDC_EDT_PWR_LIMIT_VDD_HIGH_B)->GetWindowText(sdata);
	fLimit = (float)_tstof(sdata);

	GetDlgItem(IDC_EDT_PWR_VDD_B)->GetWindowText(sdata);
	fdata = (float)_tstof(sdata);

	GetDlgItem(IDC_EDT_PWR_VDD_OFFSET_B)->GetWindowText(sdata);
	fdata += (float)_tstof(sdata);

	if (fdata > fLimit) {
		AfxMessageBox(_T("채널B. VDD입력값이 Limit값보다 큽니다. 설정을 다시 하세요."), MB_OK | MB_ICONERROR);
		return FALSE;
	}

	return TRUE;
}

void CModeInfoB::Lf_itemEnableDisable(BOOL enb) {
	if (enb == TRUE) {
		GetDlgItem(IDC_EDT_TIMING_HOR_TOTAL_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_HOR_ACTIVE_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_HOR_WIDTH_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_HOR_B_PORCH_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_HOR_F_PORCH_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_VER_TOTAL_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_VER_ACTIVE_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_VER_WIDTH_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_VER_B_PORCH_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_VER_F_PORCH_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_MCLK_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_SIGNAL_TYPE_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_SIGNAL_BIT_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_SIGNAL_PIXEL_TYPE_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_SIGNAL_MODE_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_LVDS_RS_SEL_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_ODD_EVEN_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_DP_MODULE_SET_SLV)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_VCC_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_VDD_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_VBL_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_VCC_OFFSET_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_VDD_OFFSET_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_VBL_OFFSET_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VCC_LOW_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VCC_HIGH_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VDD_LOW_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VDD_HIGH_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VBL_LOW_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VBL_HIGH_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_ICC_LOW_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_ICC_HIGH_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_IDD_LOW_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_IDD_HIGH_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_IBL_LOW_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_IBL_HIGH_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ1_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ2_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ3_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ4_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ5_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ6_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ7_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ8_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ9_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ10_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ11_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY1_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY2_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY3_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY4_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY5_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY6_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY7_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY8_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY9_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY10_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ1_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ2_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ3_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ4_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ5_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ6_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ7_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ8_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ9_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ10_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ11_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY1_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY2_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY3_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY4_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY5_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY6_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY7_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY8_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY9_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY10_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_INV_MODE_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_DIM_SELECT_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_LED_STRING_COUNT_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_LED_STRING_CURRENT_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWM_FREQ_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWM_DUTY_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_USER_CABLE_CHECK_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_STT_TIMING_TIT_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_STT_LCM_INFO_SET_TIT_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_STT_POWER_SET_TIT_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_STT_PWR_SEQ_SET_TIT_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_STT_OTER_SET_TIT_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_VBR_B)->EnableWindow(TRUE);
		GetDlgItem(IDC_STT_INVERTER_SET_TIT_B)->EnableWindow(TRUE);

		GetDlgItem(IDC_EDIT_GPIO_NAME_B0)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_B1)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_B2)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_B3)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_B4)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_B5)->EnableWindow(TRUE);
	} else {
		GetDlgItem(IDC_EDT_TIMING_HOR_TOTAL_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_HOR_ACTIVE_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_HOR_WIDTH_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_HOR_B_PORCH_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_HOR_F_PORCH_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_VER_TOTAL_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_VER_ACTIVE_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_VER_WIDTH_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_VER_B_PORCH_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_VER_F_PORCH_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_MCLK_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_SIGNAL_TYPE_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_SIGNAL_BIT_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_SIGNAL_PIXEL_TYPE_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_SIGNAL_MODE_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_LVDS_RS_SEL_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_ODD_EVEN_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_DP_MODULE_SET_SLV)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_VCC_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_VDD_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_VBL_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_VCC_OFFSET_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_VDD_OFFSET_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_VBL_OFFSET_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VCC_LOW_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VCC_HIGH_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VDD_LOW_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VDD_HIGH_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VBL_LOW_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VBL_HIGH_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_ICC_LOW_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_ICC_HIGH_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_IDD_LOW_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_IDD_HIGH_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_IBL_LOW_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_IBL_HIGH_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ1_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ2_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ3_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ4_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ5_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ6_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ7_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ8_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ9_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ10_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ11_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY1_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY2_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY3_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY4_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY5_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY6_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY7_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY8_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY9_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY10_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ1_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ2_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ3_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ4_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ5_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ6_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ7_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ8_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ9_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ10_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ11_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY1_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY2_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY3_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY4_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY5_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY6_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY7_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY8_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY9_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY10_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_INV_MODE_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_DIM_SELECT_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_LED_STRING_COUNT_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_LED_STRING_CURRENT_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWM_FREQ_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWM_DUTY_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_USER_CABLE_CHECK_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_STT_TIMING_TIT_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_STT_LCM_INFO_SET_TIT_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_STT_POWER_SET_TIT_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_STT_PWR_SEQ_SET_TIT_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_STT_OTER_SET_TIT_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_VBR_B)->EnableWindow(FALSE);
		GetDlgItem(IDC_STT_INVERTER_SET_TIT_B)->EnableWindow(FALSE);

		GetDlgItem(IDC_EDIT_GPIO_NAME_B0)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_B1)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_B2)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_B3)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_B4)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_B5)->EnableWindow(FALSE);
	}
}

void CModeInfoB::OnOK() {
	// tab view 사라짐 방지
	//CDialog::OnOK();
}


void CModeInfoB::OnCancel() {
	// tab view 사라짐 방지
	//CDialog::OnCancel();
}
