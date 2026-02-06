// ModeInfoA.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "ModeInfoA.h"


// CModeInfoA 대화 상자입니다.

IMPLEMENT_DYNAMIC(CModeInfoA, CDialog)

CModeInfoA::CModeInfoA(CWnd* pParent /*=NULL*/)
	: CDialog(CModeInfoA::IDD, pParent) {

}

CModeInfoA::~CModeInfoA() {

}

void CModeInfoA::DoDataExchange(CDataExchange* pDX) {
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDT_TIMING_HOR_TOTAL_A, m_edtHorTotalChA);
	DDX_Control(pDX, IDC_EDT_TIMING_HOR_ACTIVE_A, m_edtHorActiveChA);
	DDX_Control(pDX, IDC_EDT_TIMING_HOR_WIDTH_A, m_edtHorWidthChA);
	DDX_Control(pDX, IDC_EDT_TIMING_HOR_B_PORCH_A, m_edtHorBackPorchChA);
	DDX_Control(pDX, IDC_EDT_TIMING_HOR_F_PORCH_A, m_edtHorFrontPorchChA);
	DDX_Control(pDX, IDC_EDT_TIMING_VER_TOTAL_A, m_edtVerTotalChA);
	DDX_Control(pDX, IDC_EDT_TIMING_VER_ACTIVE_A, m_edtVerActiveChA);
	DDX_Control(pDX, IDC_EDT_TIMING_VER_WIDTH_A, m_edtVerWidthChA);
	DDX_Control(pDX, IDC_EDT_TIMING_VER_B_PORCH_A, m_edtVerBackPorchChA);
	DDX_Control(pDX, IDC_EDT_TIMING_VER_F_PORCH_A, m_edtVerFrontPorchChA);
	DDX_Control(pDX, IDC_EDT_TIMING_MCLK_A, m_edtMClkChA);

	DDX_Control(pDX, IDC_CBO_SIGNAL_TYPE_A, m_cboSignalTypeChA);
	DDX_Control(pDX, IDC_CBO_SIGNAL_BIT_A, m_cboSignalBitChA);
	DDX_Control(pDX, IDC_CBO_SIGNAL_PIXEL_TYPE_A, m_cboSignalPixelTypeChA);
	DDX_Control(pDX, IDC_CBO_SIGNAL_MODE_A, m_cboBitSawpChA);
	DDX_Control(pDX, IDC_CBO_LVDS_RS_SEL_A, m_cboLvdsRsSelChA);
	DDX_Control(pDX, IDC_CBO_ODD_EVEN_A, m_cboOddEvenSelChA);
	DDX_Control(pDX, IDC_CBO_DP_MODULE_SET_MST, m_cboDpModuleSetMst);

	DDX_Control(pDX, IDC_EDT_PWR_VCC_A, m_edtPwrVccChA);
	DDX_Control(pDX, IDC_EDT_PWR_VDD_A, m_edtPwrVddChA);
	DDX_Control(pDX, IDC_EDT_PWR_VBL_A, m_edtPwrVblChA);
	DDX_Control(pDX, IDC_EDT_PWR_VCC_OFFSET_A, m_edtPwrVccOffsetChA);
	DDX_Control(pDX, IDC_EDT_PWR_VDD_OFFSET_A, m_edtPwrVddOffsetChA);
	DDX_Control(pDX, IDC_EDT_PWR_VBL_OFFSET_A, m_edtPwrVblOffsetChA);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_VCC_LOW_A, m_edtPwrVccLowChA);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_VCC_HIGH_A, m_edtPwrVccHighChA);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_VDD_LOW_A, m_edtPwrVddLowChA);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_VDD_HIGH_A, m_edtPwrVddHighChA);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_VBL_LOW_A, m_edtPwrVblLowChA);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_VBL_HIGH_A, m_edtPwrVblHighChA);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_ICC_LOW_A, m_edtPwrIccLowChA);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_ICC_HIGH_A, m_edtPwrIccHighChA);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_IDD_LOW_A, m_edtPwrIddLowChA);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_IDD_HIGH_A, m_edtPwrIddHighChA);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_IBL_LOW_A, m_edtPwrIblLowChA);
	DDX_Control(pDX, IDC_EDT_PWR_LIMIT_IBL_HIGH_A, m_edtPwrIblHighChA);

	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ1_A, m_cboPwrOnSeqSel1ChA);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ2_A, m_cboPwrOnSeqSel2ChA);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ3_A, m_cboPwrOnSeqSel3ChA);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ4_A, m_cboPwrOnSeqSel4ChA);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ5_A, m_cboPwrOnSeqSel5ChA);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ6_A, m_cboPwrOnSeqSel6ChA);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ7_A, m_cboPwrOnSeqSel7ChA);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ8_A, m_cboPwrOnSeqSel8ChA);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ9_A, m_cboPwrOnSeqSel9ChA);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ10_A, m_cboPwrOnSeqSel10ChA);
	DDX_Control(pDX, IDC_CBO_PWR_ON_SEQ11_A, m_cboPwrOnSeqSel11ChA);

	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY1_A, m_edtPwrOnSeqDelay1ChA);
	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY2_A, m_edtPwrOnSeqDelay2ChA);
	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY3_A, m_edtPwrOnSeqDelay3ChA);
	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY4_A, m_edtPwrOnSeqDelay4ChA);
	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY5_A, m_edtPwrOnSeqDelay5ChA);
	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY6_A, m_edtPwrOnSeqDelay6ChA);
	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY7_A, m_edtPwrOnSeqDelay7ChA);
	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY8_A, m_edtPwrOnSeqDelay8ChA);
	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY9_A, m_edtPwrOnSeqDelay9ChA);
	DDX_Control(pDX, IDC_EDT_PWR_ON_SEQ_DELAY10_A, m_edtPwrOnSeqDelay10ChA);

	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ1_A, m_cboPwrOffSeqSel1ChA);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ2_A, m_cboPwrOffSeqSel2ChA);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ3_A, m_cboPwrOffSeqSel3ChA);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ4_A, m_cboPwrOffSeqSel4ChA);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ5_A, m_cboPwrOffSeqSel5ChA);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ6_A, m_cboPwrOffSeqSel6ChA);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ7_A, m_cboPwrOffSeqSel7ChA);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ8_A, m_cboPwrOffSeqSel8ChA);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ9_A, m_cboPwrOffSeqSel9ChA);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ10_A, m_cboPwrOffSeqSel10ChA);
	DDX_Control(pDX, IDC_CBO_PWR_OFF_SEQ11_A, m_cboPwrOffSeqSel11ChA);

	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY1_A, m_edtPwrOffSeqDelay1ChA);
	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY2_A, m_edtPwrOffSeqDelay2ChA);
	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY3_A, m_edtPwrOffSeqDelay3ChA);
	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY4_A, m_edtPwrOffSeqDelay4ChA);
	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY5_A, m_edtPwrOffSeqDelay5ChA);
	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY6_A, m_edtPwrOffSeqDelay6ChA);
	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY7_A, m_edtPwrOffSeqDelay7ChA);
	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY8_A, m_edtPwrOffSeqDelay8ChA);
	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY9_A, m_edtPwrOffSeqDelay9ChA);
	DDX_Control(pDX, IDC_EDT_PWR_OFF_SEQ_DELAY10_A, m_edtPwrOffSeqDelay10ChA);

	DDX_Control(pDX, IDC_CBO_INV_MODE, m_cboOddInvMode);
	DDX_Control(pDX, IDC_CBO_DIM_SELECT, m_cboOddDimSelect);
	DDX_Control(pDX, IDC_EDT_LED_STRING_COUNT_A, m_edtOddStringCount);
	DDX_Control(pDX, IDC_EDT_LED_STRING_CURRENT_A, m_edtOddStringCurrent);
	DDX_Control(pDX, IDC_EDT_PWM_FREQ_A, m_edtPwmFreqChA);
	DDX_Control(pDX, IDC_EDT_PWM_DUTY_A, m_edtPwmDutyChA);
	DDX_Control(pDX, IDC_CBO_USER_CABLE_CHECK_A, m_cboUserCableCheckChA);

	DDX_Control(pDX, IDC_EDT_AGING_TOTAL_TIME_A, m_edtAgingTotalTimeChA);
	DDX_Control(pDX, IDC_EDT_AGING_TOTAL_TIME_HOUR_A, m_edtAgingTotalTimeHourChA);
	DDX_Control(pDX, IDC_EDT_AGING_TOTAL_TIME_MIN_A, m_edtAgingTotalTimeMinChA);

	DDX_Control(pDX, IDC_STT_TIMING_TIT, m_sttTimingSetTIt);
	DDX_Control(pDX, IDC_STT_LCM_INFO_SET_TIT, m_sttLcmInfoSetTIt);
	DDX_Control(pDX, IDC_STT_POWER_SET_TIT, m_sttPowerSetTIt);
	DDX_Control(pDX, IDC_STT_PWR_SEQ_SET_TIT, m_sttPowerSeqSetTIt);
	DDX_Control(pDX, IDC_STT_OTER_SET_TIT, m_sttOthersSetTIt);
	DDX_Control(pDX, IDC_STT_AGING_SET_TIT, m_sttAgingSetTIt);
	DDX_Control(pDX, IDC_EDT_PWR_VBR_A, m_edtPwrVbrChA);
	DDX_Control(pDX, IDC_STT_INVERTER_SET_TIT_A, m_sttInvPwmSetTIt);
	DDX_Control(pDX, IDC_STT_GPIO_NAME_SET_TIT, m_sttGpioNameTIt);

	DDX_Control(pDX, IDC_EDIT_GPIO_NAME_A0, m_edtGpioNameA0);
	DDX_Control(pDX, IDC_EDIT_GPIO_NAME_A1, m_edtGpioNameA1);
	DDX_Control(pDX, IDC_EDIT_GPIO_NAME_A2, m_edtGpioNameA2);
	DDX_Control(pDX, IDC_EDIT_GPIO_NAME_A3, m_edtGpioNameA3);
	DDX_Control(pDX, IDC_EDIT_GPIO_NAME_A4, m_edtGpioNameA4);
	DDX_Control(pDX, IDC_EDIT_GPIO_NAME_A5, m_edtGpioNameA5);

	DDX_Control(pDX, IDC_EDT_PWR_OFF_DELAY_M, m_edtPowerOffDelay);

	/* 알람 설정 시간 변수 및 컨트롤 연결 */
	DDX_Control(pDX, IDC_EDT_ALARM_TOTAL_TIME_A, m_edtAlarmTotalTimeChA[0]);
	DDX_Control(pDX, IDC_EDT_ALARM_TOTAL_TIME_HOUR_A, m_edtAlarmTotalTimeHourChA[0]);
	DDX_Control(pDX, IDC_EDT_ALARM_TOTAL_TIME_MIN_A, m_edtAlarmTotalTimeMinChA[0]);

	DDX_Control(pDX, IDC_EDT_ALARM_TOTAL_TIME_A2, m_edtAlarmTotalTimeChA[1]);
	DDX_Control(pDX, IDC_EDT_ALARM_TOTAL_TIME_HOUR_A2, m_edtAlarmTotalTimeHourChA[1]);
	DDX_Control(pDX, IDC_EDT_ALARM_TOTAL_TIME_MIN_A2, m_edtAlarmTotalTimeMinChA[1]);

	DDX_Control(pDX, IDC_EDT_ALARM_TOTAL_TIME_A3, m_edtAlarmTotalTimeChA[2]);
	DDX_Control(pDX, IDC_EDT_ALARM_TOTAL_TIME_HOUR_A3, m_edtAlarmTotalTimeHourChA[2]);
	DDX_Control(pDX, IDC_EDT_ALARM_TOTAL_TIME_MIN_A3, m_edtAlarmTotalTimeMinChA[2]);

	DDX_Control(pDX, IDC_EDT_ALARM_TOTAL_TIME_A4, m_edtAlarmTotalTimeChA[3]);
	DDX_Control(pDX, IDC_EDT_ALARM_TOTAL_TIME_HOUR_A4, m_edtAlarmTotalTimeHourChA[3]);
	DDX_Control(pDX, IDC_EDT_ALARM_TOTAL_TIME_MIN_A4, m_edtAlarmTotalTimeMinChA[3]);

	DDX_Control(pDX, IDC_EDT_ALARM_TOTAL_TIME_A5, m_edtAlarmTotalTimeChA[4]);
	DDX_Control(pDX, IDC_EDT_ALARM_TOTAL_TIME_HOUR_A5, m_edtAlarmTotalTimeHourChA[4]);
	DDX_Control(pDX, IDC_EDT_ALARM_TOTAL_TIME_MIN_A5, m_edtAlarmTotalTimeMinChA[4]);
}


BEGIN_MESSAGE_MAP(CModeInfoA, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_EN_CHANGE(IDC_EDT_TIMING_HOR_ACTIVE_A, &CModeInfoA::OnEnChangeEdtTimingHorActiveA)
	ON_EN_CHANGE(IDC_EDT_TIMING_VER_ACTIVE_A, &CModeInfoA::OnEnChangeEdtTimingVerActiveA)
	ON_EN_CHANGE(IDC_EDT_TIMING_HOR_WIDTH_A, &CModeInfoA::OnEnChangeEdtTimingHorWidthA)
	ON_EN_CHANGE(IDC_EDT_TIMING_VER_WIDTH_A, &CModeInfoA::OnEnChangeEdtTimingVerWidthA)
	ON_EN_CHANGE(IDC_EDT_TIMING_HOR_B_PORCH_A, &CModeInfoA::OnEnChangeEdtTimingHorBPorchA)
	ON_EN_CHANGE(IDC_EDT_TIMING_VER_B_PORCH_A, &CModeInfoA::OnEnChangeEdtTimingVerBPorchA)
	ON_EN_CHANGE(IDC_EDT_TIMING_HOR_F_PORCH_A, &CModeInfoA::OnEnChangeEdtTimingHorFPorchA)
	ON_EN_CHANGE(IDC_EDT_TIMING_VER_F_PORCH_A, &CModeInfoA::OnEnChangeEdtTimingVerFPorchA)
	ON_WM_PAINT()
	ON_EN_CHANGE(IDC_EDT_AGING_TOTAL_TIME_HOUR_A, &CModeInfoA::OnEnChangeEdtAgingTotalTimeHourA)
	ON_EN_CHANGE(IDC_EDT_AGING_TOTAL_TIME_MIN_A, &CModeInfoA::OnEnChangeEdtAgingTotalTimeMinA)
	ON_EN_CHANGE(IDC_EDT_ALARM_TOTAL_TIME_HOUR_A, &CModeInfoA::OnEnChangeEdtAlarmTotalTimeHourA)
	ON_EN_CHANGE(IDC_EDT_ALARM_TOTAL_TIME_MIN_A, &CModeInfoA::OnEnChangeEdtAlarmTotalTimeMinA)
	ON_EN_CHANGE(IDC_EDT_ALARM_TOTAL_TIME_HOUR_A2, &CModeInfoA::OnEnChangeEdtAlarmTotalTimeHourA2)
	ON_EN_CHANGE(IDC_EDT_ALARM_TOTAL_TIME_HOUR_A3, &CModeInfoA::OnEnChangeEdtAlarmTotalTimeHourA3)
	ON_EN_CHANGE(IDC_EDT_ALARM_TOTAL_TIME_HOUR_A4, &CModeInfoA::OnEnChangeEdtAlarmTotalTimeHourA4)
	ON_EN_CHANGE(IDC_EDT_ALARM_TOTAL_TIME_HOUR_A5, &CModeInfoA::OnEnChangeEdtAlarmTotalTimeHourA5)
	ON_EN_CHANGE(IDC_EDT_ALARM_TOTAL_TIME_MIN_A2, &CModeInfoA::OnEnChangeEdtAlarmTotalTimeMinA2)
	ON_EN_CHANGE(IDC_EDT_ALARM_TOTAL_TIME_MIN_A3, &CModeInfoA::OnEnChangeEdtAlarmTotalTimeMinA3)
	ON_EN_CHANGE(IDC_EDT_ALARM_TOTAL_TIME_MIN_A4, &CModeInfoA::OnEnChangeEdtAlarmTotalTimeMinA4)
	ON_EN_CHANGE(IDC_EDT_ALARM_TOTAL_TIME_MIN_A5, &CModeInfoA::OnEnChangeEdtAlarmTotalTimeMinA5)
END_MESSAGE_MAP()


// CModeInfoA 메시지 처리기입니다.

BOOL CModeInfoA::OnInitDialog() {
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

	m_pApp->Gf_setGradientStatic01(&m_sttTimingSetTIt, &mFont[6], TRUE);
	m_pApp->Gf_setGradientStatic01(&m_sttLcmInfoSetTIt, &mFont[6], TRUE);
	m_pApp->Gf_setGradientStatic01(&m_sttPowerSetTIt, &mFont[6], TRUE);
	m_pApp->Gf_setGradientStatic01(&m_sttPowerSeqSetTIt, &mFont[6], TRUE);
	m_pApp->Gf_setGradientStatic01(&m_sttOthersSetTIt, &mFont[6], TRUE);
	m_pApp->Gf_setGradientStatic01(&m_sttAgingSetTIt, &mFont[6], TRUE);
	m_pApp->Gf_setGradientStatic01(&m_sttInvPwmSetTIt, &mFont[6], TRUE);
	m_pApp->Gf_setGradientStatic01(&m_sttGpioNameTIt, &mFont[6], TRUE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CModeInfoA::OnDestroy() {
	CDialog::OnDestroy();


	for (int i = 0; i < COLOR_IDX_MAX; i++)		Brush[i].DeleteObject();
	for (int i = 0; i < FONT_IDX_MAX; i++)		mFont[i].DeleteObject();
}

HBRUSH CModeInfoA::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	return hbr;
}

void CModeInfoA::Lf_initDesign() {
	CRect r;

	m_edtMClkChA.GetRect(r);
	r.left += 0;
	r.right += 0;
	r.top += 14;
	r.bottom += 2;
	m_edtMClkChA.SetRect(r);
}

void CModeInfoA::Lf_initFontset() {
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

void CModeInfoA::Gf_initControlItems() {
	CString sdata = _T("");

	m_edtAgingTotalTimeHourChA.SetLimitText(3);
	m_edtAgingTotalTimeMinChA.SetLimitText(2);

	sdata.Format(_T("%d"), lpModelInfo->m_nOddHorTotal);		m_edtHorTotalChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddHorActive);		m_edtHorActiveChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddHorWidth);		m_edtHorWidthChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddHorBackPorch);	m_edtHorBackPorchChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddHorFrontPorch);	m_edtHorFrontPorchChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddVerTotal);		m_edtVerTotalChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddVerActive);		m_edtVerActiveChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddVerWidth);		m_edtVerWidthChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddVerBackPorch);	m_edtVerBackPorchChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddVerFrontPorch);	m_edtVerFrontPorchChA.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddMainClock);		m_edtMClkChA.SetWindowText(sdata);

	m_cboSignalTypeChA.SetCurSel(lpModelInfo->m_nOddSignalType);
	m_cboSignalBitChA.SetCurSel(lpModelInfo->m_nOddSignalBit);
	m_cboSignalPixelTypeChA.SetCurSel(lpModelInfo->m_nOddSignalPixel);
	m_cboBitSawpChA.SetCurSel(lpModelInfo->m_nOddBitSwap);
	m_cboLvdsRsSelChA.SetCurSel(lpModelInfo->m_nOddLvdsRsSel);
	m_cboOddEvenSelChA.SetCurSel(lpModelInfo->m_nOddOddEvenSel);
	m_cboDpModuleSetMst.SetCurSel(lpModelInfo->m_nMstDpModuleSet);

	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddVoltVcc);		m_edtPwrVccChA.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddVoltVdd);		m_edtPwrVddChA.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddVoltVbl);		m_edtPwrVblChA.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddVoltVbr);		m_edtPwrVbrChA.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddVoltVccOffset);	m_edtPwrVccOffsetChA.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddVoltVddOffset);	m_edtPwrVddOffsetChA.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddVoltVblOffset);	m_edtPwrVblOffsetChA.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddLimitVccLow);	m_edtPwrVccLowChA.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddLimitVccHigh);	m_edtPwrVccHighChA.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddLimitVddLow);	m_edtPwrVddLowChA.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddLimitVddHigh);	m_edtPwrVddHighChA.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddLimitVblLow);	m_edtPwrVblLowChA.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddLimitVblHigh);	m_edtPwrVblHighChA.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddLimitIccLow);	m_edtPwrIccLowChA.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddLimitIccHigh);	m_edtPwrIccHighChA.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddLimitIddLow);	m_edtPwrIddLowChA.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddLimitIddHigh);	m_edtPwrIddHighChA.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddLimitIblLow);	m_edtPwrIblLowChA.SetWindowText(sdata);
	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddLimitIblHigh);	m_edtPwrIblHighChA.SetWindowText(sdata);

	m_cboPwrOnSeqSel1ChA.SetCurSel(lpModelInfo->m_nOddPwrOnSeqSel1);
	m_cboPwrOnSeqSel2ChA.SetCurSel(lpModelInfo->m_nOddPwrOnSeqSel2);
	m_cboPwrOnSeqSel3ChA.SetCurSel(lpModelInfo->m_nOddPwrOnSeqSel3);
	m_cboPwrOnSeqSel4ChA.SetCurSel(lpModelInfo->m_nOddPwrOnSeqSel4);
	m_cboPwrOnSeqSel5ChA.SetCurSel(lpModelInfo->m_nOddPwrOnSeqSel5);
	m_cboPwrOnSeqSel6ChA.SetCurSel(lpModelInfo->m_nOddPwrOnSeqSel6);
	m_cboPwrOnSeqSel7ChA.SetCurSel(lpModelInfo->m_nOddPwrOnSeqSel7);
	m_cboPwrOnSeqSel8ChA.SetCurSel(lpModelInfo->m_nOddPwrOnSeqSel8);
	m_cboPwrOnSeqSel9ChA.SetCurSel(lpModelInfo->m_nOddPwrOnSeqSel9);
	m_cboPwrOnSeqSel10ChA.SetCurSel(lpModelInfo->m_nOddPwrOnSeqSel10);
	m_cboPwrOnSeqSel11ChA.SetCurSel(lpModelInfo->m_nOddPwrOnSeqSel11);

	m_cboPwrOffSeqSel1ChA.SetCurSel(lpModelInfo->m_nOddPwrOffSeqSel1);
	m_cboPwrOffSeqSel2ChA.SetCurSel(lpModelInfo->m_nOddPwrOffSeqSel2);
	m_cboPwrOffSeqSel3ChA.SetCurSel(lpModelInfo->m_nOddPwrOffSeqSel3);
	m_cboPwrOffSeqSel4ChA.SetCurSel(lpModelInfo->m_nOddPwrOffSeqSel4);
	m_cboPwrOffSeqSel5ChA.SetCurSel(lpModelInfo->m_nOddPwrOffSeqSel5);
	m_cboPwrOffSeqSel6ChA.SetCurSel(lpModelInfo->m_nOddPwrOffSeqSel6);
	m_cboPwrOffSeqSel7ChA.SetCurSel(lpModelInfo->m_nOddPwrOffSeqSel7);
	m_cboPwrOffSeqSel8ChA.SetCurSel(lpModelInfo->m_nOddPwrOffSeqSel8);
	m_cboPwrOffSeqSel9ChA.SetCurSel(lpModelInfo->m_nOddPwrOffSeqSel9);
	m_cboPwrOffSeqSel10ChA.SetCurSel(lpModelInfo->m_nOddPwrOffSeqSel10);
	m_cboPwrOffSeqSel11ChA.SetCurSel(lpModelInfo->m_nOddPwrOffSeqSel11);

	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOnSeqDelay1);		m_edtPwrOnSeqDelay1ChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOnSeqDelay2);		m_edtPwrOnSeqDelay2ChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOnSeqDelay3);		m_edtPwrOnSeqDelay3ChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOnSeqDelay4);		m_edtPwrOnSeqDelay4ChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOnSeqDelay5);		m_edtPwrOnSeqDelay5ChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOnSeqDelay6);		m_edtPwrOnSeqDelay6ChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOnSeqDelay7);		m_edtPwrOnSeqDelay7ChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOnSeqDelay8);		m_edtPwrOnSeqDelay8ChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOnSeqDelay9);		m_edtPwrOnSeqDelay9ChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOnSeqDelay10);		m_edtPwrOnSeqDelay10ChA.SetWindowText(sdata);

	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOffSeqDelay1);		m_edtPwrOffSeqDelay1ChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOffSeqDelay2);		m_edtPwrOffSeqDelay2ChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOffSeqDelay3);		m_edtPwrOffSeqDelay3ChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOffSeqDelay4);		m_edtPwrOffSeqDelay4ChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOffSeqDelay5);		m_edtPwrOffSeqDelay5ChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOffSeqDelay6);		m_edtPwrOffSeqDelay6ChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOffSeqDelay7);		m_edtPwrOffSeqDelay7ChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOffSeqDelay8);		m_edtPwrOffSeqDelay8ChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOffSeqDelay9);		m_edtPwrOffSeqDelay9ChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwrOffSeqDelay10);	m_edtPwrOffSeqDelay10ChA.SetWindowText(sdata);

	sdata.Format(_T("%d"), lpModelInfo->m_nOddStringCount);			m_edtOddStringCount.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddStringCurrent);		m_edtOddStringCurrent.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwmDuty);				m_edtPwmDutyChA.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_nOddPwmFreq);				m_edtPwmFreqChA.SetWindowText(sdata);
	m_cboUserCableCheckChA.SetCurSel(lpModelInfo->m_nOddUserCableCheck);
	m_cboOddInvMode.SetCurSel(lpModelInfo->m_nOddInvMode);
	m_cboOddDimSelect.SetCurSel(lpModelInfo->m_nOddDimmingSelect);

	////////////////////////////////////////////////////////////////////////////////////////////////
	// 에이징 토탈 타임은 채널1에만 있다.
	sdata.Format(_T("%d"), lpModelInfo->m_nAgingTotalTime);
	m_edtAgingTotalTimeChA.SetWindowText(sdata);

	sdata.Format(_T("%d"), lpModelInfo->m_nAgingTotalTime / 60);
	m_edtAgingTotalTimeHourChA.SetWindowText(sdata);

	sdata.Format(_T("%d"), lpModelInfo->m_nAgingTotalTime % 60);
	m_edtAgingTotalTimeMinChA.SetWindowText(sdata);

	/* 알람 설정 시간 설정 값 가져오기 */
	for (size_t i = 0; i < MAX_ALARM; i++) {
		sdata.Format(_T("%d"), lpModelInfo->m_nAlarmTotalTime[i]);
		m_edtAlarmTotalTimeChA[i].SetWindowText(sdata);

		sdata.Format(_T("%d"), lpModelInfo->m_nAlarmTotalTime[i] / 60);
		m_edtAlarmTotalTimeHourChA[i].SetWindowText(sdata);

		sdata.Format(_T("%d"), lpModelInfo->m_nAlarmTotalTime[i] % 60);
		m_edtAlarmTotalTimeMinChA[i].SetWindowText(sdata);
	}


	lpWorkInfo->m_dummyVccMst.Format(_T("%.1f"), lpModelInfo->m_fOddVoltVcc + lpModelInfo->m_fOddVoltVccOffset);
	lpWorkInfo->m_dummyVddMst.Format(_T("%.1f"), lpModelInfo->m_fOddVoltVdd + lpModelInfo->m_fOddVoltVddOffset);
	lpWorkInfo->m_dummyVblMst.Format(_T("%.1f"), lpModelInfo->m_fOddVoltVbl + lpModelInfo->m_fOddVoltVblOffset);
	lpWorkInfo->m_dummyMClk_Odd.Format(_T("%.2f"), lpModelInfo->m_fOddMainClock);

	sdata.Format(_T("%s"), lpModelInfo->m_oddGPIO0Name);			m_edtGpioNameA0.SetWindowText(sdata);
	sdata.Format(_T("%s"), lpModelInfo->m_oddGPIO1Name);			m_edtGpioNameA1.SetWindowText(sdata);
	sdata.Format(_T("%s"), lpModelInfo->m_oddGPIO2Name);			m_edtGpioNameA2.SetWindowText(sdata);
	sdata.Format(_T("%s"), lpModelInfo->m_oddGPIO3Name);			m_edtGpioNameA3.SetWindowText(sdata);
	sdata.Format(_T("%s"), lpModelInfo->m_oddGPIO4Name);			m_edtGpioNameA4.SetWindowText(sdata);
	sdata.Format(_T("%s"), lpModelInfo->m_oddGPIO5Name);			m_edtGpioNameA5.SetWindowText(sdata);
	sdata.Format(_T("%d"), lpModelInfo->m_OddPwrOffDelay);			m_edtPowerOffDelay.SetWindowText(sdata);
}

void CModeInfoA::Gf_saveModelData(CString groupName, CString modelName) {
	CString sdata = _T("");
	CString skey = _T("");

	m_edtMClkChA.GetWindowText(sdata);
	lpModelInfo->m_fOddMainClock = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("MAIN_CLOCK"), lpModelInfo->m_fOddMainClock);

	m_edtHorTotalChA.GetWindowText(sdata);
	lpModelInfo->m_nOddHorTotal = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("HOR_TOTAL"), lpModelInfo->m_nOddHorTotal);

	m_edtHorActiveChA.GetWindowText(sdata);
	lpModelInfo->m_nOddHorActive = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("HOR_ACTIVE"), lpModelInfo->m_nOddHorActive);

	m_edtHorWidthChA.GetWindowText(sdata);
	lpModelInfo->m_nOddHorWidth = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("HOR_WIDTH"), lpModelInfo->m_nOddHorWidth);

	m_edtHorBackPorchChA.GetWindowText(sdata);
	lpModelInfo->m_nOddHorBackPorch = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("HOR_BACKPORCH"), lpModelInfo->m_nOddHorBackPorch);

	m_edtHorFrontPorchChA.GetWindowText(sdata);
	lpModelInfo->m_nOddHorFrontPorch = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("HOR_FRONTPORCH"), lpModelInfo->m_nOddHorFrontPorch);

	m_edtVerTotalChA.GetWindowText(sdata);
	lpModelInfo->m_nOddVerTotal = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VER_TOTAL"), lpModelInfo->m_nOddVerTotal);

	m_edtVerActiveChA.GetWindowText(sdata);
	lpModelInfo->m_nOddVerActive = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VER_ACTIVE"), lpModelInfo->m_nOddVerActive);

	m_edtVerWidthChA.GetWindowText(sdata);
	lpModelInfo->m_nOddVerWidth = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VER_WIDTH"), lpModelInfo->m_nOddVerWidth);

	m_edtVerBackPorchChA.GetWindowText(sdata);
	lpModelInfo->m_nOddVerBackPorch = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VER_BACKPORCH"), lpModelInfo->m_nOddVerBackPorch);

	m_edtVerFrontPorchChA.GetWindowText(sdata);
	lpModelInfo->m_nOddVerFrontPorch = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VER_FRONTPORCH"), lpModelInfo->m_nOddVerFrontPorch);

	lpModelInfo->m_nOddSignalType = m_cboSignalTypeChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("SIGNAL_TYPE"), lpModelInfo->m_nOddSignalType);

	lpModelInfo->m_nOddSignalBit = m_cboSignalBitChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("SIGNAL_BIT"), lpModelInfo->m_nOddSignalBit);

	lpModelInfo->m_nOddSignalPixel = m_cboSignalPixelTypeChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("SIGNAL_PIXEL"), lpModelInfo->m_nOddSignalPixel);

	lpModelInfo->m_nOddBitSwap = m_cboBitSawpChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("BIT_SWAP"), lpModelInfo->m_nOddBitSwap);

	lpModelInfo->m_nOddLvdsRsSel = m_cboLvdsRsSelChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LVDS_RS_SEL"), lpModelInfo->m_nOddLvdsRsSel);

	lpModelInfo->m_nOddOddEvenSel = m_cboOddEvenSelChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ODD_EVEN_SEL"), lpModelInfo->m_nOddOddEvenSel);

	lpModelInfo->m_nMstDpModuleSet = m_cboDpModuleSetMst.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("DP_MODULE_SET"), lpModelInfo->m_nMstDpModuleSet);

	m_edtPwrVccChA.GetWindowText(sdata);
	lpModelInfo->m_fOddVoltVcc = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VCC"), lpModelInfo->m_fOddVoltVcc);

	m_edtPwrVddChA.GetWindowText(sdata);
	lpModelInfo->m_fOddVoltVdd = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VDD"), lpModelInfo->m_fOddVoltVdd);

	m_edtPwrVblChA.GetWindowText(sdata);
	lpModelInfo->m_fOddVoltVbl = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VBL"), lpModelInfo->m_fOddVoltVbl);

	m_edtPwrVccOffsetChA.GetWindowText(sdata);
	lpModelInfo->m_fOddVoltVccOffset = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VCC_OFFSET"), lpModelInfo->m_fOddVoltVccOffset);

	m_edtPwrVddOffsetChA.GetWindowText(sdata);
	lpModelInfo->m_fOddVoltVddOffset = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VDD_OFFSET"), lpModelInfo->m_fOddVoltVddOffset);

	m_edtPwrVblOffsetChA.GetWindowText(sdata);
	lpModelInfo->m_fOddVoltVblOffset = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VBL_OFFSET"), lpModelInfo->m_fOddVoltVblOffset);

	m_edtPwrVccLowChA.GetWindowText(sdata);
	lpModelInfo->m_fOddLimitVccLow = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_VCC_LOW"), lpModelInfo->m_fOddLimitVccLow);

	m_edtPwrVccHighChA.GetWindowText(sdata);
	lpModelInfo->m_fOddLimitVccHigh = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_VCC_HIGH"), lpModelInfo->m_fOddLimitVccHigh);

	m_edtPwrVddLowChA.GetWindowText(sdata);
	lpModelInfo->m_fOddLimitVddLow = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_VDD_LOW"), lpModelInfo->m_fOddLimitVddLow);

	m_edtPwrVddHighChA.GetWindowText(sdata);
	lpModelInfo->m_fOddLimitVddHigh = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_VDD_HIGH"), lpModelInfo->m_fOddLimitVddHigh);

	m_edtPwrVblLowChA.GetWindowText(sdata);
	lpModelInfo->m_fOddLimitVblLow = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_VBL_LOW"), lpModelInfo->m_fOddLimitVblLow);

	m_edtPwrVblHighChA.GetWindowText(sdata);
	lpModelInfo->m_fOddLimitVblHigh = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_VBL_HIGH"), lpModelInfo->m_fOddLimitVblHigh);

	m_edtPwrIccLowChA.GetWindowText(sdata);
	lpModelInfo->m_fOddLimitIccLow = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_ICC_LOW"), lpModelInfo->m_fOddLimitIccLow);

	m_edtPwrIccHighChA.GetWindowText(sdata);
	lpModelInfo->m_fOddLimitIccHigh = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_ICC_HIGH"), lpModelInfo->m_fOddLimitIccHigh);

	m_edtPwrIddLowChA.GetWindowText(sdata);
	lpModelInfo->m_fOddLimitIddLow = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_IDD_LOW"), lpModelInfo->m_fOddLimitIddLow);

	m_edtPwrIddHighChA.GetWindowText(sdata);
	lpModelInfo->m_fOddLimitIddHigh = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_IDD_HIGH"), lpModelInfo->m_fOddLimitIddHigh);

	m_edtPwrIblLowChA.GetWindowText(sdata);
	lpModelInfo->m_fOddLimitIblLow = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_IBL_LOW"), lpModelInfo->m_fOddLimitIblLow);

	m_edtPwrIblHighChA.GetWindowText(sdata);
	lpModelInfo->m_fOddLimitIblHigh = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_IBL_HIGH"), lpModelInfo->m_fOddLimitIblHigh);

	lpModelInfo->m_nOddPwrOnSeqSel1 = m_cboPwrOnSeqSel1ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL1"), lpModelInfo->m_nOddPwrOnSeqSel1);

	lpModelInfo->m_nOddPwrOnSeqSel2 = m_cboPwrOnSeqSel2ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL2"), lpModelInfo->m_nOddPwrOnSeqSel2);

	lpModelInfo->m_nOddPwrOnSeqSel3 = m_cboPwrOnSeqSel3ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL3"), lpModelInfo->m_nOddPwrOnSeqSel3);

	lpModelInfo->m_nOddPwrOnSeqSel4 = m_cboPwrOnSeqSel4ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL4"), lpModelInfo->m_nOddPwrOnSeqSel4);

	lpModelInfo->m_nOddPwrOnSeqSel5 = m_cboPwrOnSeqSel5ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL5"), lpModelInfo->m_nOddPwrOnSeqSel5);

	lpModelInfo->m_nOddPwrOnSeqSel6 = m_cboPwrOnSeqSel6ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL6"), lpModelInfo->m_nOddPwrOnSeqSel6);

	lpModelInfo->m_nOddPwrOnSeqSel7 = m_cboPwrOnSeqSel7ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL7"), lpModelInfo->m_nOddPwrOnSeqSel7);

	lpModelInfo->m_nOddPwrOnSeqSel8 = m_cboPwrOnSeqSel8ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL8"), lpModelInfo->m_nOddPwrOnSeqSel8);

	lpModelInfo->m_nOddPwrOnSeqSel9 = m_cboPwrOnSeqSel9ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL9"), lpModelInfo->m_nOddPwrOnSeqSel9);

	lpModelInfo->m_nOddPwrOnSeqSel10 = m_cboPwrOnSeqSel10ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL10"), lpModelInfo->m_nOddPwrOnSeqSel10);

	lpModelInfo->m_nOddPwrOnSeqSel11 = m_cboPwrOnSeqSel11ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL11"), lpModelInfo->m_nOddPwrOnSeqSel11);

	m_edtPwrOnSeqDelay1ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOnSeqDelay1 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY1"), lpModelInfo->m_nOddPwrOnSeqDelay1);

	m_edtPwrOnSeqDelay2ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOnSeqDelay2 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY2"), lpModelInfo->m_nOddPwrOnSeqDelay2);

	m_edtPwrOnSeqDelay3ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOnSeqDelay3 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY3"), lpModelInfo->m_nOddPwrOnSeqDelay3);

	m_edtPwrOnSeqDelay4ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOnSeqDelay4 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY4"), lpModelInfo->m_nOddPwrOnSeqDelay4);

	m_edtPwrOnSeqDelay5ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOnSeqDelay5 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY5"), lpModelInfo->m_nOddPwrOnSeqDelay5);

	m_edtPwrOnSeqDelay6ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOnSeqDelay6 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY6"), lpModelInfo->m_nOddPwrOnSeqDelay6);

	m_edtPwrOnSeqDelay7ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOnSeqDelay7 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY7"), lpModelInfo->m_nOddPwrOnSeqDelay7);

	m_edtPwrOnSeqDelay8ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOnSeqDelay8 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY8"), lpModelInfo->m_nOddPwrOnSeqDelay8);

	m_edtPwrOnSeqDelay9ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOnSeqDelay9 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY9"), lpModelInfo->m_nOddPwrOnSeqDelay9);

	m_edtPwrOnSeqDelay10ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOnSeqDelay10 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY10"), lpModelInfo->m_nOddPwrOnSeqDelay10);

	lpModelInfo->m_nOddPwrOffSeqSel1 = m_cboPwrOffSeqSel1ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL1"), lpModelInfo->m_nOddPwrOffSeqSel1);

	lpModelInfo->m_nOddPwrOffSeqSel2 = m_cboPwrOffSeqSel2ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL2"), lpModelInfo->m_nOddPwrOffSeqSel2);

	lpModelInfo->m_nOddPwrOffSeqSel3 = m_cboPwrOffSeqSel3ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL3"), lpModelInfo->m_nOddPwrOffSeqSel3);

	lpModelInfo->m_nOddPwrOffSeqSel4 = m_cboPwrOffSeqSel4ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL4"), lpModelInfo->m_nOddPwrOffSeqSel4);

	lpModelInfo->m_nOddPwrOffSeqSel5 = m_cboPwrOffSeqSel5ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL5"), lpModelInfo->m_nOddPwrOffSeqSel5);

	lpModelInfo->m_nOddPwrOffSeqSel6 = m_cboPwrOffSeqSel6ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL6"), lpModelInfo->m_nOddPwrOffSeqSel6);

	lpModelInfo->m_nOddPwrOffSeqSel7 = m_cboPwrOffSeqSel7ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL7"), lpModelInfo->m_nOddPwrOffSeqSel7);

	lpModelInfo->m_nOddPwrOffSeqSel8 = m_cboPwrOffSeqSel8ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL8"), lpModelInfo->m_nOddPwrOffSeqSel8);

	lpModelInfo->m_nOddPwrOffSeqSel9 = m_cboPwrOffSeqSel9ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL9"), lpModelInfo->m_nOddPwrOffSeqSel9);

	lpModelInfo->m_nOddPwrOffSeqSel10 = m_cboPwrOffSeqSel10ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL10"), lpModelInfo->m_nOddPwrOffSeqSel10);

	lpModelInfo->m_nOddPwrOffSeqSel11 = m_cboPwrOffSeqSel11ChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL11"), lpModelInfo->m_nOddPwrOffSeqSel11);

	m_edtPwrOffSeqDelay1ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOffSeqDelay1 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY1"), lpModelInfo->m_nOddPwrOffSeqDelay1);

	m_edtPwrOffSeqDelay2ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOffSeqDelay2 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY2"), lpModelInfo->m_nOddPwrOffSeqDelay2);

	m_edtPwrOffSeqDelay3ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOffSeqDelay3 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY3"), lpModelInfo->m_nOddPwrOffSeqDelay3);

	m_edtPwrOffSeqDelay4ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOffSeqDelay4 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY4"), lpModelInfo->m_nOddPwrOffSeqDelay4);

	m_edtPwrOffSeqDelay5ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOffSeqDelay5 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY5"), lpModelInfo->m_nOddPwrOffSeqDelay5);

	m_edtPwrOffSeqDelay6ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOffSeqDelay6 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY6"), lpModelInfo->m_nOddPwrOffSeqDelay6);

	m_edtPwrOffSeqDelay7ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOffSeqDelay7 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY7"), lpModelInfo->m_nOddPwrOffSeqDelay7);

	m_edtPwrOffSeqDelay8ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOffSeqDelay8 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY8"), lpModelInfo->m_nOddPwrOffSeqDelay8);

	m_edtPwrOffSeqDelay9ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOffSeqDelay9 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY9"), lpModelInfo->m_nOddPwrOffSeqDelay9);

	m_edtPwrOffSeqDelay10ChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwrOffSeqDelay10 = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY10"), lpModelInfo->m_nOddPwrOffSeqDelay10);

	lpModelInfo->m_nOddInvMode = m_cboOddInvMode.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("INV_MODE"), lpModelInfo->m_nOddInvMode);

	lpModelInfo->m_nOddDimmingSelect = m_cboOddDimSelect.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("DIMMING_SELECT"), lpModelInfo->m_nOddDimmingSelect);

	m_edtOddStringCount.GetWindowText(sdata);
	lpModelInfo->m_nOddStringCount = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("STRING_COUNT"), lpModelInfo->m_nOddStringCount);

	m_edtOddStringCurrent.GetWindowText(sdata);
	lpModelInfo->m_nOddStringCurrent = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("STRING_CURRENT"), lpModelInfo->m_nOddStringCurrent);

	m_edtPwmFreqChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwmFreq = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("PWM_FREQ"), lpModelInfo->m_nOddPwmFreq);

	m_edtPwmDutyChA.GetWindowText(sdata);
	lpModelInfo->m_nOddPwmDuty = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("PWM_DUTY"), lpModelInfo->m_nOddPwmDuty);

	m_edtPwrVbrChA.GetWindowText(sdata);
	lpModelInfo->m_fOddVoltVbr = (float)_tstof(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VBR"), lpModelInfo->m_fOddVoltVbr);

	lpModelInfo->m_nOddUserCableCheck = m_cboUserCableCheckChA.GetCurSel();
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("USER_CABLE_CHECK"), lpModelInfo->m_nOddUserCableCheck);

	m_edtAgingTotalTimeChA.GetWindowText(sdata);
	lpModelInfo->m_nAgingTotalTime = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("AGING_TOTAL_TIME"), lpModelInfo->m_nAgingTotalTime);

	/* 알람 설정 시간 INI 저장 */
	for (size_t i = 0; i < MAX_ALARM; i++) {
		m_edtAlarmTotalTimeChA[i].GetWindowText(sdata);
		lpModelInfo->m_nAlarmTotalTime[i] = _ttoi(sdata);
		skey.Format(_T("ALARM_TOTAL_TIME_%d"), i);
		Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), skey, lpModelInfo->m_nAlarmTotalTime[i]);
	}

	m_edtGpioNameA0.GetWindowText(sdata);
	lpModelInfo->m_oddGPIO0Name = sdata;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("GPIO_0_NAME"), lpModelInfo->m_oddGPIO0Name);

	m_edtGpioNameA1.GetWindowText(sdata);
	lpModelInfo->m_oddGPIO1Name = sdata;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("GPIO_1_NAME"), lpModelInfo->m_oddGPIO1Name);

	m_edtGpioNameA2.GetWindowText(sdata);
	lpModelInfo->m_oddGPIO2Name = sdata;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("GPIO_2_NAME"), lpModelInfo->m_oddGPIO2Name);

	m_edtGpioNameA3.GetWindowText(sdata);
	lpModelInfo->m_oddGPIO3Name = sdata;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("GPIO_3_NAME"), lpModelInfo->m_oddGPIO3Name);

	m_edtGpioNameA4.GetWindowText(sdata);
	lpModelInfo->m_oddGPIO4Name = sdata;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("GPIO_4_NAME"), lpModelInfo->m_oddGPIO4Name);

	m_edtGpioNameA5.GetWindowText(sdata);
	lpModelInfo->m_oddGPIO5Name = sdata;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("GPIO_5_NAME"), lpModelInfo->m_oddGPIO5Name);

	m_edtPowerOffDelay.GetWindowText(sdata);
	lpModelInfo->m_OddPwrOffDelay = _ttoi(sdata);
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("POWER_OFF_DELAY"), lpModelInfo->m_OddPwrOffDelay);

	lpWorkInfo->m_dummyVccMst.Format(_T("%.1f"), lpModelInfo->m_fOddVoltVcc + lpModelInfo->m_fOddVoltVccOffset);
	lpWorkInfo->m_dummyVddMst.Format(_T("%.1f"), lpModelInfo->m_fOddVoltVdd + lpModelInfo->m_fOddVoltVddOffset);
	lpWorkInfo->m_dummyVblMst.Format(_T("%.1f"), lpModelInfo->m_fOddVoltVbl + lpModelInfo->m_fOddVoltVblOffset);
	lpWorkInfo->m_dummyMClk_Odd.Format(_T("%.2f"), lpModelInfo->m_fOddMainClock);
}

void CModeInfoA::Gf_copyMstToSlv(CString groupName, CString modelName) {
	CString sdata = _T("");

	lpModelInfo->m_fEvenMainClock = lpModelInfo->m_fOddMainClock;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("MAIN_CLOCK"), lpModelInfo->m_fEvenMainClock);

	lpModelInfo->m_nEvenHorTotal = lpModelInfo->m_nOddHorTotal;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("HOR_TOTAL"), lpModelInfo->m_nEvenHorTotal);

	lpModelInfo->m_nEvenHorActive = lpModelInfo->m_nOddHorActive;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("HOR_ACTIVE"), lpModelInfo->m_nEvenHorActive);

	lpModelInfo->m_nEvenHorWidth = lpModelInfo->m_nOddHorWidth;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("HOR_WIDTH"), lpModelInfo->m_nEvenHorWidth);

	lpModelInfo->m_nEvenHorBackPorch = lpModelInfo->m_nOddHorBackPorch;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("HOR_BACKPORCH"), lpModelInfo->m_nEvenHorBackPorch);

	lpModelInfo->m_nEvenHorFrontPorch = lpModelInfo->m_nOddHorFrontPorch;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("HOR_FRONTPORCH"), lpModelInfo->m_nEvenHorFrontPorch);

	lpModelInfo->m_nEvenVerTotal = lpModelInfo->m_nOddVerTotal;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VER_TOTAL"), lpModelInfo->m_nEvenVerTotal);

	lpModelInfo->m_nEvenVerActive = lpModelInfo->m_nOddVerActive;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VER_ACTIVE"), lpModelInfo->m_nEvenVerActive);

	lpModelInfo->m_nEvenVerWidth = lpModelInfo->m_nOddVerWidth;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VER_WIDTH"), lpModelInfo->m_nEvenVerWidth);

	lpModelInfo->m_nEvenVerBackPorch = lpModelInfo->m_nOddVerBackPorch;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VER_BACKPORCH"), lpModelInfo->m_nEvenVerBackPorch);

	lpModelInfo->m_nEvenVerFrontPorch = lpModelInfo->m_nOddVerFrontPorch;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VER_FRONTPORCH"), lpModelInfo->m_nEvenVerFrontPorch);

	lpModelInfo->m_nEvenSignalType = lpModelInfo->m_nEvenSignalType;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("SIGNAL_TYPE"), lpModelInfo->m_nEvenSignalType);

	lpModelInfo->m_nEvenSignalBit = lpModelInfo->m_nOddSignalBit;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("SIGNAL_BIT"), lpModelInfo->m_nEvenSignalBit);

	lpModelInfo->m_nEvenSignalPixel = lpModelInfo->m_nOddSignalPixel;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("SIGNAL_PIXEL"), lpModelInfo->m_nEvenSignalPixel);

	lpModelInfo->m_nEvenBitSwap = lpModelInfo->m_nOddBitSwap;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("BIT_SWAP"), lpModelInfo->m_nEvenBitSwap);

	lpModelInfo->m_nEvenLvdsRsSel = lpModelInfo->m_nOddLvdsRsSel;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LVDS_RS_SEL"), lpModelInfo->m_nEvenLvdsRsSel);

	lpModelInfo->m_nEvenOddEvenSel = lpModelInfo->m_nOddOddEvenSel;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ODD_EVEN_SEL"), lpModelInfo->m_nEvenOddEvenSel);

	lpModelInfo->m_nSlvDpModuleSet = lpModelInfo->m_nMstDpModuleSet;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("DP_MODULE_SET"), lpModelInfo->m_nSlvDpModuleSet);

	lpModelInfo->m_fEvenVoltVcc = lpModelInfo->m_fOddVoltVcc;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VCC"), lpModelInfo->m_fEvenVoltVcc);

	lpModelInfo->m_fEvenVoltVdd = lpModelInfo->m_fOddVoltVdd;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VDD"), lpModelInfo->m_fEvenVoltVdd);

	lpModelInfo->m_fEvenVoltVbl = lpModelInfo->m_fOddVoltVbl;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VBL"), lpModelInfo->m_fEvenVoltVbl);

	lpModelInfo->m_fEvenVoltVccOffset = lpModelInfo->m_fOddVoltVccOffset;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VCC_OFFSET"), lpModelInfo->m_fEvenVoltVccOffset);

	lpModelInfo->m_fEvenVoltVddOffset = lpModelInfo->m_fOddVoltVddOffset;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VDD_OFFSET"), lpModelInfo->m_fEvenVoltVddOffset);

	lpModelInfo->m_fEvenVoltVblOffset = lpModelInfo->m_fOddVoltVblOffset;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VBL_OFFSET"), lpModelInfo->m_fEvenVoltVblOffset);

	lpModelInfo->m_fEvenLimitVccLow = lpModelInfo->m_fOddLimitVccLow;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_VCC_LOW"), lpModelInfo->m_fEvenLimitVccLow);

	lpModelInfo->m_fEvenLimitVccHigh = lpModelInfo->m_fOddLimitVccHigh;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_VCC_HIGH"), lpModelInfo->m_fEvenLimitVccHigh);

	lpModelInfo->m_fEvenLimitVddLow = lpModelInfo->m_fOddLimitVddLow;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_VDD_LOW"), lpModelInfo->m_fEvenLimitVddLow);

	lpModelInfo->m_fEvenLimitVddHigh = lpModelInfo->m_fOddLimitVddHigh;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_VDD_HIGH"), lpModelInfo->m_fEvenLimitVddHigh);

	lpModelInfo->m_fEvenLimitVblLow = lpModelInfo->m_fOddLimitVblLow;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_VBL_LOW"), lpModelInfo->m_fEvenLimitVblLow);

	lpModelInfo->m_fEvenLimitVblHigh = lpModelInfo->m_fOddLimitVblHigh;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_VBL_HIGH"), lpModelInfo->m_fEvenLimitVblHigh);

	lpModelInfo->m_fEvenLimitIccLow = lpModelInfo->m_fOddLimitIccLow;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_ICC_LOW"), lpModelInfo->m_fEvenLimitIccLow);

	lpModelInfo->m_fEvenLimitIccHigh = lpModelInfo->m_fOddLimitIccHigh;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_ICC_HIGH"), lpModelInfo->m_fEvenLimitIccHigh);

	lpModelInfo->m_fEvenLimitIddLow = lpModelInfo->m_fOddLimitIddLow;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_IDD_LOW"), lpModelInfo->m_fEvenLimitIddLow);

	lpModelInfo->m_fEvenLimitIddHigh = lpModelInfo->m_fOddLimitIddHigh;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_IDD_HIGH"), lpModelInfo->m_fEvenLimitIddHigh);

	lpModelInfo->m_fEvenLimitIblLow = lpModelInfo->m_fOddLimitIblLow;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_IBL_LOW"), lpModelInfo->m_fEvenLimitIblLow);

	lpModelInfo->m_fEvenLimitIblHigh = lpModelInfo->m_fOddLimitIblHigh;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_IBL_HIGH"), lpModelInfo->m_fEvenLimitIblHigh);

	lpModelInfo->m_nEvenPwrOnSeqSel1 = lpModelInfo->m_nOddPwrOnSeqSel1;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL1"), lpModelInfo->m_nEvenPwrOnSeqSel1);

	lpModelInfo->m_nEvenPwrOnSeqSel2 = lpModelInfo->m_nOddPwrOnSeqSel2;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL2"), lpModelInfo->m_nEvenPwrOnSeqSel2);

	lpModelInfo->m_nEvenPwrOnSeqSel3 = lpModelInfo->m_nOddPwrOnSeqSel3;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL3"), lpModelInfo->m_nEvenPwrOnSeqSel3);

	lpModelInfo->m_nEvenPwrOnSeqSel4 = lpModelInfo->m_nOddPwrOnSeqSel4;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL4"), lpModelInfo->m_nEvenPwrOnSeqSel4);

	lpModelInfo->m_nEvenPwrOnSeqSel5 = lpModelInfo->m_nOddPwrOnSeqSel5;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL5"), lpModelInfo->m_nEvenPwrOnSeqSel5);

	lpModelInfo->m_nEvenPwrOnSeqSel6 = lpModelInfo->m_nOddPwrOnSeqSel6;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL6"), lpModelInfo->m_nEvenPwrOnSeqSel6);

	lpModelInfo->m_nEvenPwrOnSeqSel7 = lpModelInfo->m_nOddPwrOnSeqSel7;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL7"), lpModelInfo->m_nEvenPwrOnSeqSel7);

	lpModelInfo->m_nEvenPwrOnSeqSel8 = lpModelInfo->m_nOddPwrOnSeqSel8;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL8"), lpModelInfo->m_nEvenPwrOnSeqSel8);

	lpModelInfo->m_nEvenPwrOnSeqSel9 = lpModelInfo->m_nOddPwrOnSeqSel9;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL9"), lpModelInfo->m_nEvenPwrOnSeqSel9);

	lpModelInfo->m_nEvenPwrOnSeqSel10 = lpModelInfo->m_nOddPwrOnSeqSel10;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL10"), lpModelInfo->m_nEvenPwrOnSeqSel10);

	lpModelInfo->m_nEvenPwrOnSeqSel11 = lpModelInfo->m_nOddPwrOnSeqSel11;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL11"), lpModelInfo->m_nEvenPwrOnSeqSel11);

	lpModelInfo->m_nEvenPwrOnSeqDelay1 = lpModelInfo->m_nOddPwrOnSeqDelay1;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY1"), lpModelInfo->m_nEvenPwrOnSeqDelay1);

	lpModelInfo->m_nEvenPwrOnSeqDelay2 = lpModelInfo->m_nOddPwrOnSeqDelay2;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY2"), lpModelInfo->m_nEvenPwrOnSeqDelay2);

	lpModelInfo->m_nEvenPwrOnSeqDelay3 = lpModelInfo->m_nOddPwrOnSeqDelay3;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY3"), lpModelInfo->m_nEvenPwrOnSeqDelay3);

	lpModelInfo->m_nEvenPwrOnSeqDelay4 = lpModelInfo->m_nOddPwrOnSeqDelay4;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY4"), lpModelInfo->m_nEvenPwrOnSeqDelay4);

	lpModelInfo->m_nEvenPwrOnSeqDelay5 = lpModelInfo->m_nOddPwrOnSeqDelay5;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY5"), lpModelInfo->m_nEvenPwrOnSeqDelay5);

	lpModelInfo->m_nEvenPwrOnSeqDelay6 = lpModelInfo->m_nOddPwrOnSeqDelay6;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY6"), lpModelInfo->m_nEvenPwrOnSeqDelay6);

	lpModelInfo->m_nEvenPwrOnSeqDelay7 = lpModelInfo->m_nOddPwrOnSeqDelay7;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY7"), lpModelInfo->m_nEvenPwrOnSeqDelay7);

	lpModelInfo->m_nEvenPwrOnSeqDelay8 = lpModelInfo->m_nOddPwrOnSeqDelay8;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY8"), lpModelInfo->m_nEvenPwrOnSeqDelay8);

	lpModelInfo->m_nEvenPwrOnSeqDelay9 = lpModelInfo->m_nOddPwrOnSeqDelay9;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY9"), lpModelInfo->m_nEvenPwrOnSeqDelay9);

	lpModelInfo->m_nEvenPwrOnSeqDelay10 = lpModelInfo->m_nOddPwrOnSeqDelay10;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY10"), lpModelInfo->m_nEvenPwrOnSeqDelay10);

	lpModelInfo->m_nEvenPwrOffSeqSel1 = lpModelInfo->m_nOddPwrOffSeqSel1;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL1"), lpModelInfo->m_nEvenPwrOffSeqSel1);

	lpModelInfo->m_nEvenPwrOffSeqSel2 = lpModelInfo->m_nOddPwrOffSeqSel2;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL2"), lpModelInfo->m_nEvenPwrOffSeqSel2);

	lpModelInfo->m_nEvenPwrOffSeqSel3 = lpModelInfo->m_nOddPwrOffSeqSel3;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL3"), lpModelInfo->m_nEvenPwrOffSeqSel3);

	lpModelInfo->m_nEvenPwrOffSeqSel4 = lpModelInfo->m_nOddPwrOffSeqSel4;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL4"), lpModelInfo->m_nEvenPwrOffSeqSel4);

	lpModelInfo->m_nEvenPwrOffSeqSel5 = lpModelInfo->m_nOddPwrOffSeqSel5;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL5"), lpModelInfo->m_nEvenPwrOffSeqSel5);

	lpModelInfo->m_nEvenPwrOffSeqSel6 = lpModelInfo->m_nOddPwrOffSeqSel6;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL6"), lpModelInfo->m_nEvenPwrOffSeqSel6);

	lpModelInfo->m_nEvenPwrOffSeqSel7 = lpModelInfo->m_nOddPwrOffSeqSel7;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL7"), lpModelInfo->m_nEvenPwrOffSeqSel7);

	lpModelInfo->m_nEvenPwrOffSeqSel8 = lpModelInfo->m_nOddPwrOffSeqSel8;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL8"), lpModelInfo->m_nEvenPwrOffSeqSel8);

	lpModelInfo->m_nEvenPwrOffSeqSel9 = lpModelInfo->m_nOddPwrOffSeqSel9;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL9"), lpModelInfo->m_nEvenPwrOffSeqSel9);

	lpModelInfo->m_nEvenPwrOffSeqSel10 = lpModelInfo->m_nOddPwrOffSeqSel10;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL10"), lpModelInfo->m_nEvenPwrOffSeqSel10);

	lpModelInfo->m_nEvenPwrOffSeqSel11 = lpModelInfo->m_nOddPwrOffSeqSel11;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL11"), lpModelInfo->m_nEvenPwrOffSeqSel11);

	lpModelInfo->m_nEvenPwrOffSeqDelay1 = lpModelInfo->m_nOddPwrOffSeqDelay1;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY1"), lpModelInfo->m_nEvenPwrOffSeqDelay1);

	lpModelInfo->m_nEvenPwrOffSeqDelay2 = lpModelInfo->m_nOddPwrOffSeqDelay2;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY2"), lpModelInfo->m_nEvenPwrOffSeqDelay2);

	lpModelInfo->m_nEvenPwrOffSeqDelay3 = lpModelInfo->m_nOddPwrOffSeqDelay3;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY3"), lpModelInfo->m_nEvenPwrOffSeqDelay3);

	lpModelInfo->m_nEvenPwrOffSeqDelay4 = lpModelInfo->m_nOddPwrOffSeqDelay4;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY4"), lpModelInfo->m_nEvenPwrOffSeqDelay4);

	lpModelInfo->m_nEvenPwrOffSeqDelay5 = lpModelInfo->m_nOddPwrOffSeqDelay5;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY5"), lpModelInfo->m_nEvenPwrOffSeqDelay5);

	lpModelInfo->m_nEvenPwrOffSeqDelay6 = lpModelInfo->m_nOddPwrOffSeqDelay6;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY6"), lpModelInfo->m_nEvenPwrOffSeqDelay6);

	lpModelInfo->m_nEvenPwrOffSeqDelay7 = lpModelInfo->m_nOddPwrOffSeqDelay7;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY7"), lpModelInfo->m_nEvenPwrOffSeqDelay7);

	lpModelInfo->m_nEvenPwrOffSeqDelay8 = lpModelInfo->m_nOddPwrOffSeqDelay8;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY8"), lpModelInfo->m_nEvenPwrOffSeqDelay8);

	lpModelInfo->m_nEvenPwrOffSeqDelay9 = lpModelInfo->m_nOddPwrOffSeqDelay9;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY9"), lpModelInfo->m_nEvenPwrOffSeqDelay9);

	lpModelInfo->m_nEvenPwrOffSeqDelay10 = lpModelInfo->m_nOddPwrOffSeqDelay10;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY10"), lpModelInfo->m_nEvenPwrOffSeqDelay10);

	lpModelInfo->m_nEvenInvMode = lpModelInfo->m_nOddInvMode;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("INV_MODE"), lpModelInfo->m_nEvenInvMode);

	lpModelInfo->m_nEvenDimmingSelect = lpModelInfo->m_nOddDimmingSelect;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("DIMMING_SELECT"), lpModelInfo->m_nEvenDimmingSelect);

	lpModelInfo->m_nEvenStringCount = lpModelInfo->m_nOddStringCount;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("STRING_COUNT"), lpModelInfo->m_nEvenStringCount);

	lpModelInfo->m_nEvenStringCurrent = lpModelInfo->m_nOddStringCurrent;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("STRING_CURRENT"), lpModelInfo->m_nEvenStringCurrent);

	lpModelInfo->m_nEvenPwmFreq = lpModelInfo->m_nOddPwmFreq;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("PWM_FREQ"), lpModelInfo->m_nEvenPwmFreq);

	lpModelInfo->m_nEvenPwmDuty = lpModelInfo->m_nOddPwmDuty;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("PWM_DUTY"), lpModelInfo->m_nEvenPwmDuty);

	lpModelInfo->m_fEvenVoltVbr = lpModelInfo->m_fOddVoltVbr;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VBR"), lpModelInfo->m_fEvenVoltVbr);

	lpModelInfo->m_nEvenUserCableCheck = lpModelInfo->m_nOddUserCableCheck;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("USER_CABLE_CHECK"), lpModelInfo->m_nEvenUserCableCheck);

	lpModelInfo->m_evenGPIO0Name = lpModelInfo->m_oddGPIO0Name;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("GPIO_0_NAME"), lpModelInfo->m_evenGPIO0Name);

	lpModelInfo->m_evenGPIO1Name = lpModelInfo->m_oddGPIO1Name;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("GPIO_1_NAME"), lpModelInfo->m_evenGPIO1Name);

	lpModelInfo->m_evenGPIO2Name = lpModelInfo->m_oddGPIO2Name;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("GPIO_2_NAME"), lpModelInfo->m_evenGPIO2Name);

	lpModelInfo->m_evenGPIO3Name = lpModelInfo->m_oddGPIO3Name;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("GPIO_3_NAME"), lpModelInfo->m_evenGPIO3Name);

	lpModelInfo->m_evenGPIO4Name = lpModelInfo->m_oddGPIO4Name;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("GPIO_4_NAME"), lpModelInfo->m_evenGPIO4Name);

	lpModelInfo->m_evenGPIO5Name = lpModelInfo->m_oddGPIO5Name;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("GPIO_5_NAME"), lpModelInfo->m_evenGPIO5Name);

	lpModelInfo->m_EvenPwrOffDelay = lpModelInfo->m_OddPwrOffDelay;
	Write_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("POWER_OFF_DELAY"), lpModelInfo->m_EvenPwrOffDelay);

	lpWorkInfo->m_dummyVccSlv.Format(_T("%.1f"), lpModelInfo->m_fEvenVoltVcc + lpModelInfo->m_fEvenVoltVccOffset);
	lpWorkInfo->m_dummyVddSlv.Format(_T("%.1f"), lpModelInfo->m_fEvenVoltVdd + lpModelInfo->m_fEvenVoltVddOffset);
	lpWorkInfo->m_dummyVblSlv.Format(_T("%.1f"), lpModelInfo->m_fEvenVoltVbl + lpModelInfo->m_fEvenVoltVblOffset);
	lpWorkInfo->m_dummyMClk_Odd.Format(_T("%.2f"), lpModelInfo->m_fEvenMainClock);
}

void CModeInfoA::OnEnChangeEdtTimingHorActiveA() {
	Lf_calcHorResolution();
}

void CModeInfoA::OnEnChangeEdtTimingVerActiveA() {
	Lf_calcVerResolution();
}

void CModeInfoA::OnEnChangeEdtTimingHorWidthA() {
	Lf_calcHorResolution();
}

void CModeInfoA::OnEnChangeEdtTimingVerWidthA() {
	Lf_calcVerResolution();
}

void CModeInfoA::OnEnChangeEdtTimingHorBPorchA() {
	Lf_calcHorResolution();
}

void CModeInfoA::OnEnChangeEdtTimingVerBPorchA() {
	Lf_calcVerResolution();
}

void CModeInfoA::OnEnChangeEdtTimingHorFPorchA() {
	Lf_calcHorResolution();
}

void CModeInfoA::OnEnChangeEdtTimingVerFPorchA() {
	Lf_calcVerResolution();
}

void CModeInfoA::Lf_calcHorResolution() {
	CString sdata;
	int fp, active, bp, width;

	GetDlgItem(IDC_EDT_TIMING_HOR_ACTIVE_A)->GetWindowText(sdata);
	active = _ttoi(sdata);
	GetDlgItem(IDC_EDT_TIMING_HOR_WIDTH_A)->GetWindowText(sdata);
	width = _ttoi(sdata);
	GetDlgItem(IDC_EDT_TIMING_HOR_B_PORCH_A)->GetWindowText(sdata);
	bp = _ttoi(sdata);
	GetDlgItem(IDC_EDT_TIMING_HOR_F_PORCH_A)->GetWindowText(sdata);
	fp = _ttoi(sdata);

	sdata.Format(_T("%d"), active + width + bp + fp);
	GetDlgItem(IDC_EDT_TIMING_HOR_TOTAL_A)->SetWindowText(sdata);
}

void CModeInfoA::Lf_calcVerResolution() {
	CString sdata;
	int fp, active, bp, width;

	GetDlgItem(IDC_EDT_TIMING_VER_ACTIVE_A)->GetWindowText(sdata);
	active = _ttoi(sdata);
	GetDlgItem(IDC_EDT_TIMING_VER_WIDTH_A)->GetWindowText(sdata);
	width = _ttoi(sdata);
	GetDlgItem(IDC_EDT_TIMING_VER_B_PORCH_A)->GetWindowText(sdata);
	bp = _ttoi(sdata);
	GetDlgItem(IDC_EDT_TIMING_VER_F_PORCH_A)->GetWindowText(sdata);
	fp = _ttoi(sdata);

	sdata.Format(_T("%d"), active + width + bp + fp);
	GetDlgItem(IDC_EDT_TIMING_VER_TOTAL_A)->SetWindowText(sdata);
}

void CModeInfoA::OnPaint() {
	CPaintDC dc(this); // device context for painting

//	CRect rect;
//	GetClientRect(&rect);

//	dc.FillSolidRect(rect, RGB(192,192,192));
}

BOOL CModeInfoA::Gf_getModelLimitValue() {
	CString sdata = _T("");
	float fLimit = 0.0, fdata;

	GetDlgItem(IDC_EDT_PWR_LIMIT_VCC_HIGH_A)->GetWindowText(sdata);
	fLimit = (float)_tstof(sdata);

	GetDlgItem(IDC_EDT_PWR_VCC_A)->GetWindowText(sdata);
	fdata = (float)_tstof(sdata);

	GetDlgItem(IDC_EDT_PWR_VCC_OFFSET_A)->GetWindowText(sdata);
	fdata += (float)_tstof(sdata);

	if (fdata > fLimit) {
		AfxMessageBox(_T("채널A. VCC입력값이 Limit값보다 큽니다. 설정을 다시 하세요."), MB_OK | MB_ICONERROR);
		return FALSE;
	}

	GetDlgItem(IDC_EDT_PWR_LIMIT_VDD_HIGH_A)->GetWindowText(sdata);
	fLimit = (float)_tstof(sdata);

	GetDlgItem(IDC_EDT_PWR_VDD_A)->GetWindowText(sdata);
	fdata = (float)_tstof(sdata);

	GetDlgItem(IDC_EDT_PWR_VDD_OFFSET_A)->GetWindowText(sdata);
	fdata += (float)_tstof(sdata);

	if (fdata > fLimit) {
		AfxMessageBox(_T("채널A. VDD입력값이 Limit값보다 큽니다. 설정을 다시 하세요."), MB_OK | MB_ICONERROR);
		return FALSE;
	}

	return TRUE;
}

void CModeInfoA::OnEnChangeEdtAgingTotalTimeHourA() {
	CString sdata = _T("");
	int tHour = 0, tMin = 0;

	m_edtAgingTotalTimeHourChA.GetWindowText(sdata);
	tHour = _ttoi(sdata);

	m_edtAgingTotalTimeMinChA.GetWindowText(sdata);
	tMin = _ttoi(sdata);

	if (tMin > 60) {
		AfxMessageBox(_T("최대 60분까지 입력하세요."));
		return;
	}

	sdata.Format(_T("%d"), (tHour * 60) + tMin);
	m_edtAgingTotalTimeChA.SetWindowText(sdata);
}

void CModeInfoA::OnEnChangeEdtAgingTotalTimeMinA() {
	CString sdata = _T("");
	int tHour = 0, tMin = 0;

	m_edtAgingTotalTimeHourChA.GetWindowText(sdata);
	tHour = _ttoi(sdata);

	m_edtAgingTotalTimeMinChA.GetWindowText(sdata);
	tMin = _ttoi(sdata);

	if (tMin > 60) {
		AfxMessageBox(_T("최대 60분까지 입력하세요."));
		return;
	}

	sdata.Format(_T("%d"), (tHour * 60) + tMin);
	m_edtAgingTotalTimeChA.SetWindowText(sdata);
}

void CModeInfoA::Lf_itemEnableDisable(BOOL enb) {
	if (enb == TRUE) {
		GetDlgItem(IDC_EDT_TIMING_HOR_TOTAL_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_HOR_ACTIVE_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_HOR_WIDTH_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_HOR_B_PORCH_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_HOR_F_PORCH_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_VER_TOTAL_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_VER_ACTIVE_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_VER_WIDTH_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_VER_B_PORCH_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_VER_F_PORCH_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_TIMING_MCLK_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_SIGNAL_TYPE_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_SIGNAL_BIT_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_SIGNAL_PIXEL_TYPE_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_SIGNAL_MODE_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_LVDS_RS_SEL_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_ODD_EVEN_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_DP_MODULE_SET_MST)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_VCC_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_VDD_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_VBL_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_VCC_OFFSET_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_VDD_OFFSET_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_VBL_OFFSET_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VCC_LOW_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VCC_HIGH_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VDD_LOW_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VDD_HIGH_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VBL_LOW_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VBL_HIGH_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_ICC_LOW_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_ICC_HIGH_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_IDD_LOW_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_IDD_HIGH_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_IBL_LOW_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_IBL_HIGH_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ1_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ2_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ3_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ4_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ5_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ6_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ7_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ8_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ9_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ10_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ11_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY1_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY2_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY3_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY4_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY5_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY6_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY7_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY8_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY9_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY10_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ1_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ2_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ3_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ4_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ5_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ6_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ7_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ8_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ9_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ10_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ11_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY1_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY2_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY3_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY4_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY5_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY6_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY7_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY8_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY9_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY10_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_INV_MODE)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_DIM_SELECT)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_LED_STRING_COUNT_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_LED_STRING_CURRENT_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWM_FREQ_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWM_DUTY_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_USER_CABLE_CHECK_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_STT_TIMING_TIT)->EnableWindow(TRUE);
		GetDlgItem(IDC_STT_LCM_INFO_SET_TIT)->EnableWindow(TRUE);
		GetDlgItem(IDC_STT_POWER_SET_TIT)->EnableWindow(TRUE);
		GetDlgItem(IDC_STT_PWR_SEQ_SET_TIT)->EnableWindow(TRUE);
		GetDlgItem(IDC_STT_OTER_SET_TIT)->EnableWindow(TRUE);
		GetDlgItem(IDC_STT_AGING_SET_TIT)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_PWR_VBR_A)->EnableWindow(TRUE);
		GetDlgItem(IDC_STT_INVERTER_SET_TIT_A)->EnableWindow(TRUE);

		GetDlgItem(IDC_EDIT_GPIO_NAME_A0)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_A1)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_A2)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_A3)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_A4)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_A5)->EnableWindow(TRUE);
	} else {
		GetDlgItem(IDC_EDT_TIMING_HOR_TOTAL_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_HOR_ACTIVE_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_HOR_WIDTH_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_HOR_B_PORCH_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_HOR_F_PORCH_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_VER_TOTAL_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_VER_ACTIVE_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_VER_WIDTH_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_VER_B_PORCH_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_VER_F_PORCH_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_TIMING_MCLK_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_SIGNAL_TYPE_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_SIGNAL_BIT_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_SIGNAL_PIXEL_TYPE_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_SIGNAL_MODE_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_LVDS_RS_SEL_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_ODD_EVEN_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_DP_MODULE_SET_MST)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_VCC_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_VDD_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_VBL_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_VCC_OFFSET_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_VDD_OFFSET_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_VBL_OFFSET_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VCC_LOW_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VCC_HIGH_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VDD_LOW_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VDD_HIGH_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VBL_LOW_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_VBL_HIGH_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_ICC_LOW_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_ICC_HIGH_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_IDD_LOW_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_IDD_HIGH_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_IBL_LOW_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_LIMIT_IBL_HIGH_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ1_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ2_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ3_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ4_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ5_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ6_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ7_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ8_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ9_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ10_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_ON_SEQ11_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY1_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY2_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY3_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY4_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY5_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY6_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY7_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY8_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY9_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_ON_SEQ_DELAY10_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ1_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ2_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ3_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ4_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ5_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ6_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ7_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ8_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ9_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ10_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_PWR_OFF_SEQ11_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY1_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY2_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY3_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY4_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY5_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY6_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY7_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY8_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY9_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_OFF_SEQ_DELAY10_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_INV_MODE)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_DIM_SELECT)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_LED_STRING_COUNT_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_LED_STRING_CURRENT_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWM_FREQ_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWM_DUTY_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_USER_CABLE_CHECK_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_STT_TIMING_TIT)->EnableWindow(FALSE);
		GetDlgItem(IDC_STT_LCM_INFO_SET_TIT)->EnableWindow(FALSE);
		GetDlgItem(IDC_STT_POWER_SET_TIT)->EnableWindow(FALSE);
		GetDlgItem(IDC_STT_PWR_SEQ_SET_TIT)->EnableWindow(FALSE);
		GetDlgItem(IDC_STT_OTER_SET_TIT)->EnableWindow(FALSE);
		GetDlgItem(IDC_STT_AGING_SET_TIT)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_PWR_VBR_A)->EnableWindow(FALSE);
		GetDlgItem(IDC_STT_INVERTER_SET_TIT_A)->EnableWindow(FALSE);

		GetDlgItem(IDC_EDIT_GPIO_NAME_A0)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_A1)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_A2)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_A3)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_A4)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_GPIO_NAME_A5)->EnableWindow(FALSE);
	}
}


void CModeInfoA::OnOK() {
	// tab view 사라짐 방지
	//CDialog::OnOK();
}


void CModeInfoA::OnCancel() {
	// tab view 사라짐 방지
	//CDialog::OnCancel();
}


void CModeInfoA::OnEnChangeEdtAlarmTotalTime(int idx) {
	CString sdata = _T("");
	int tHour = 0, tMin = 0;

	m_edtAlarmTotalTimeHourChA[idx].GetWindowText(sdata);
	tHour = _ttoi(sdata);

	m_edtAlarmTotalTimeMinChA[idx].GetWindowText(sdata);
	tMin = _ttoi(sdata);

	if (tMin > 60) {
		AfxMessageBox(_T("최대 60분까지 입력하세요."));
		return;
	}

	sdata.Format(_T("%d"), (tHour * 60) + tMin);
	m_edtAlarmTotalTimeChA[idx].SetWindowText(sdata);
}


void CModeInfoA::OnEnChangeEdtAlarmTotalTimeHourA() {
	OnEnChangeEdtAlarmTotalTime(0);
}


void CModeInfoA::OnEnChangeEdtAlarmTotalTimeMinA() {
	OnEnChangeEdtAlarmTotalTime(0);
}


void CModeInfoA::OnEnChangeEdtAlarmTotalTimeHourA2() {
	OnEnChangeEdtAlarmTotalTime(1);
}


void CModeInfoA::OnEnChangeEdtAlarmTotalTimeMinA2() {
	OnEnChangeEdtAlarmTotalTime(1);
}


void CModeInfoA::OnEnChangeEdtAlarmTotalTimeHourA3() {
	OnEnChangeEdtAlarmTotalTime(2);
}


void CModeInfoA::OnEnChangeEdtAlarmTotalTimeMinA3() {
	OnEnChangeEdtAlarmTotalTime(2);
}


void CModeInfoA::OnEnChangeEdtAlarmTotalTimeHourA4() {
	OnEnChangeEdtAlarmTotalTime(3);
}


void CModeInfoA::OnEnChangeEdtAlarmTotalTimeMinA4() {
	OnEnChangeEdtAlarmTotalTime(3);
}


void CModeInfoA::OnEnChangeEdtAlarmTotalTimeHourA5() {
	OnEnChangeEdtAlarmTotalTime(4);
}


void CModeInfoA::OnEnChangeEdtAlarmTotalTimeMinA5() {
	OnEnChangeEdtAlarmTotalTime(4);
}
