// ModelScenario.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "ModelScenario.h"


// CModelScenario 대화 상자입니다.

IMPLEMENT_DYNAMIC(CModelScenario, CDialog)

CModelScenario::CModelScenario(CWnd* pParent /*=NULL*/)
	: CDialog(CModelScenario::IDD, pParent) {

}

CModelScenario::~CModelScenario() {}

void CModelScenario::DoDataExchange(CDataExchange* pDX) {
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP1, m_chkSceStep1);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP2, m_chkSceStep2);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP3, m_chkSceStep3);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP4, m_chkSceStep4);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP5, m_chkSceStep5);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP6, m_chkSceStep6);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP7, m_chkSceStep7);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP8, m_chkSceStep8);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP9, m_chkSceStep9);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP10, m_chkSceStep10);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP11, m_chkSceStep11);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP12, m_chkSceStep12);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP13, m_chkSceStep13);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP14, m_chkSceStep14);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP15, m_chkSceStep15);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP16, m_chkSceStep16);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP17, m_chkSceStep17);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP18, m_chkSceStep18);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP19, m_chkSceStep19);
	DDX_Control(pDX, IDC_CHK_SCE_CHECK_STEP20, m_chkSceStep20);
	DDX_Control(pDX, IDC_STT_SCE_TITLE, m_sttScenarioModeSetTit);
	DDX_Control(pDX, IDC_CMB_SELSCE, m_pCmbSelScenario);
}


BEGIN_MESSAGE_MAP(CModelScenario, CDialog)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP1, &CModelScenario::OnBnClickedChkSceCheckStep1)
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP2, &CModelScenario::OnBnClickedChkSceCheckStep2)
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP3, &CModelScenario::OnBnClickedChkSceCheckStep3)
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP4, &CModelScenario::OnBnClickedChkSceCheckStep4)
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP5, &CModelScenario::OnBnClickedChkSceCheckStep5)
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP6, &CModelScenario::OnBnClickedChkSceCheckStep6)
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP7, &CModelScenario::OnBnClickedChkSceCheckStep7)
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP8, &CModelScenario::OnBnClickedChkSceCheckStep8)
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP9, &CModelScenario::OnBnClickedChkSceCheckStep9)
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP10, &CModelScenario::OnBnClickedChkSceCheckStep10)
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP11, &CModelScenario::OnBnClickedChkSceCheckStep11)
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP12, &CModelScenario::OnBnClickedChkSceCheckStep12)
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP13, &CModelScenario::OnBnClickedChkSceCheckStep13)
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP14, &CModelScenario::OnBnClickedChkSceCheckStep14)
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP15, &CModelScenario::OnBnClickedChkSceCheckStep15)
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP16, &CModelScenario::OnBnClickedChkSceCheckStep16)
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP17, &CModelScenario::OnBnClickedChkSceCheckStep17)
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP18, &CModelScenario::OnBnClickedChkSceCheckStep18)
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP19, &CModelScenario::OnBnClickedChkSceCheckStep19)
	ON_BN_CLICKED(IDC_CHK_SCE_CHECK_STEP20, &CModelScenario::OnBnClickedChkSceCheckStep20)
	ON_BN_CLICKED(IDC_BTN_SCE_DEF_VCC_CHA, &CModelScenario::OnBnClickedBtnSceDefVccCha)
	ON_BN_CLICKED(IDC_BTN_SCE_DEF_VCC_CHB, &CModelScenario::OnBnClickedBtnSceDefVccChb)
	ON_BN_CLICKED(IDC_BTN_SCE_DEF_VDD_CHA, &CModelScenario::OnBnClickedBtnSceDefVddCha)
	ON_BN_CLICKED(IDC_BTN_SCE_DEF_VDD_CHB, &CModelScenario::OnBnClickedBtnSceDefVddChb)
	ON_BN_CLICKED(IDC_BTN_SCE_DEF_MCLK_CHA, &CModelScenario::OnBnClickedBtnSceDefMclkCha)
	ON_BN_CLICKED(IDC_BTN_SCE_DEF_MCLK_CHB, &CModelScenario::OnBnClickedBtnSceDefMclkChb)
	ON_BN_CLICKED(IDC_BTN_SCE_DEF_VBL_MST, &CModelScenario::OnBnClickedBtnSceDefVblMst)
	ON_BN_CLICKED(IDC_BTN_SCE_DEF_VBL_SLV, &CModelScenario::OnBnClickedBtnSceDefVblSlv)
	ON_CBN_SELCHANGE(IDC_CMB_SELSCE, &CModelScenario::OnCbnSelchangeCmbSelsce)
	ON_CBN_EDITCHANGE(IDC_CMB_SELSCE, &CModelScenario::OnCbnEditchangeCmbSelsce)
	//	ON_EN_UPDATE(IDC_EDT_SCE_TIME_STEP1, &CModelScenario::OnEnUpdateEdtSceTimeStep1)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP1, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep1)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP2, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep2)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP3, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep3)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP4, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep4)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP5, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep5)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP6, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep6)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP7, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep7)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP8, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep8)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP9, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep9)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP10, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep10)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP11, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep11)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP12, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep12)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP13, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep13)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP14, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep14)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP15, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep15)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP16, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep16)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP17, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep17)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP18, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep18)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP19, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep19)
	ON_CBN_SELCHANGE(IDC_CMB_SCE_ONOFF_STEP20, &CModelScenario::OnCbnSelchangeCmbSceOnoffStep20)
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()


// CModelScenario 메시지 처리기입니다.

BOOL CModelScenario::OnInitDialog() {
	CDialog::OnInitDialog();

	lpModelInfo = m_pApp->GetModelInfo();
	lpSystemInfo = m_pApp->GetSystemInfo();
	lpWorkInfo = m_pApp->GetWorkInfo();

	Lf_initLocalValue();
	Lf_initFontset();
	Lf_initPatternGroup();
	Lf_initScenarioGroup(); //20-12-22 시나리오 추가
	Lf_initScenarioInfo();

	if (m_pApp->m_bUserIdMaster == TRUE)
		Lf_itemEnableDisable(TRUE);
	else
		Lf_itemEnableDisable(FALSE);

	m_pApp->Gf_setGradientStatic01(&m_sttScenarioModeSetTit, &mFont[6], TRUE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CModelScenario::OnDestroy() {
	CDialog::OnDestroy();


}

HBRUSH CModelScenario::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	return hbr;
}

BOOL CModelScenario::PreTranslateMessage(MSG* pMsg) {
	if (pMsg->message == WM_SYSKEYDOWN && pMsg->wParam == VK_F4) {
		if (::GetKeyState(VK_MENU) < 0)	return TRUE;
	}

	// 일반 Key 동작에 대한 Event
	if (pMsg->message == WM_KEYDOWN) {
		switch (pMsg->wParam) {
		case VK_ESCAPE:		return 1;
		case VK_RETURN:		return 1;
			//case VK_SPACE:		return 1;
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CModelScenario::OnBnClickedChkSceCheckStep1() {

	if (m_chkSceStep1.GetCheck() == TRUE)	Lf_enableScenarioStep(0, TRUE);
	else								Lf_enableScenarioStep(0, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP1)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP1)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP1)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP1)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedChkSceCheckStep2() {

	if (m_chkSceStep2.GetCheck() == TRUE)	Lf_enableScenarioStep(1, TRUE);
	else								Lf_enableScenarioStep(1, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP2)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP2)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP2)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP2)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedChkSceCheckStep3() {

	if (m_chkSceStep3.GetCheck() == TRUE)	Lf_enableScenarioStep(2, TRUE);
	else								Lf_enableScenarioStep(2, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP3)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP3)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP3)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP3)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedChkSceCheckStep4() {

	if (m_chkSceStep4.GetCheck() == TRUE)	Lf_enableScenarioStep(3, TRUE);
	else								Lf_enableScenarioStep(3, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP4)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP4)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP4)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP4)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedChkSceCheckStep5() {

	if (m_chkSceStep5.GetCheck() == TRUE)	Lf_enableScenarioStep(4, TRUE);
	else								Lf_enableScenarioStep(4, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP5)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP5)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP5)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP5)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedChkSceCheckStep6() {

	if (m_chkSceStep6.GetCheck() == TRUE)	Lf_enableScenarioStep(5, TRUE);
	else								Lf_enableScenarioStep(5, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP6)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP6)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP6)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP6)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedChkSceCheckStep7() {

	if (m_chkSceStep7.GetCheck() == TRUE)	Lf_enableScenarioStep(6, TRUE);
	else								Lf_enableScenarioStep(6, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP7)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP7)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP7)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP7)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedChkSceCheckStep8() {

	if (m_chkSceStep8.GetCheck() == TRUE)	Lf_enableScenarioStep(7, TRUE);
	else								Lf_enableScenarioStep(7, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP8)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP8)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP8)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP8)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedChkSceCheckStep9() {

	if (m_chkSceStep9.GetCheck() == TRUE)	Lf_enableScenarioStep(8, TRUE);
	else								Lf_enableScenarioStep(8, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP9)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP9)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP9)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP9)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedChkSceCheckStep10() {

	if (m_chkSceStep10.GetCheck() == TRUE)	Lf_enableScenarioStep(9, TRUE);
	else								Lf_enableScenarioStep(9, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP10)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP10)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP10)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP10)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedChkSceCheckStep11() {

	if (m_chkSceStep11.GetCheck() == TRUE)	Lf_enableScenarioStep(10, TRUE);
	else								Lf_enableScenarioStep(10, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP11)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP11)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP11)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP11)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedChkSceCheckStep12() {

	if (m_chkSceStep12.GetCheck() == TRUE)	Lf_enableScenarioStep(11, TRUE);
	else								Lf_enableScenarioStep(11, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP12)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP12)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP12)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP12)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedChkSceCheckStep13() {

	if (m_chkSceStep13.GetCheck() == TRUE)	Lf_enableScenarioStep(12, TRUE);
	else								Lf_enableScenarioStep(12, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP13)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP13)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP13)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP13)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedChkSceCheckStep14() {

	if (m_chkSceStep14.GetCheck() == TRUE)	Lf_enableScenarioStep(13, TRUE);
	else								Lf_enableScenarioStep(13, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP14)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP14)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP14)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP14)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedChkSceCheckStep15() {

	if (m_chkSceStep15.GetCheck() == TRUE)	Lf_enableScenarioStep(14, TRUE);
	else								Lf_enableScenarioStep(14, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP15)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP15)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP15)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP15)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedChkSceCheckStep16() {

	if (m_chkSceStep16.GetCheck() == TRUE)	Lf_enableScenarioStep(15, TRUE);
	else								Lf_enableScenarioStep(15, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP16)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP16)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP16)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP16)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedChkSceCheckStep17() {

	if (m_chkSceStep17.GetCheck() == TRUE)	Lf_enableScenarioStep(16, TRUE);
	else								Lf_enableScenarioStep(16, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP17)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP17)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP17)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP17)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedChkSceCheckStep18() {

	if (m_chkSceStep18.GetCheck() == TRUE)	Lf_enableScenarioStep(17, TRUE);
	else								Lf_enableScenarioStep(17, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP18)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP18)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP18)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP18)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedChkSceCheckStep19() {

	if (m_chkSceStep19.GetCheck() == TRUE)	Lf_enableScenarioStep(18, TRUE);
	else								Lf_enableScenarioStep(18, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP19)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP19)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP19)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP19)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedChkSceCheckStep20() {

	if (m_chkSceStep20.GetCheck() == TRUE)	Lf_enableScenarioStep(19, TRUE);
	else								Lf_enableScenarioStep(19, FALSE);

	CString tmp;
	GetDlgItem(IDC_EDT_SCE_TIME_STEP20)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_TIME_STEP20)->SetWindowText(_T("1"));

	GetDlgItem(IDC_EDT_SCE_DELAY_STEP20)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP20)->SetWindowText(_T("1"));
}

void CModelScenario::OnBnClickedBtnSceDefVccCha() {

	for (int step = 0; step < SCE_MAX_STEP; step++) {
		if (m_pChkStepCheck[step]->GetCheck() == TRUE) {
			m_pEdtStepVccChA[step]->SetWindowText(lpWorkInfo->m_dummyVccMst);
		}
	}
}

void CModelScenario::OnBnClickedBtnSceDefVccChb() {

	for (int step = 0; step < SCE_MAX_STEP; step++) {
		if (m_pChkStepCheck[step]->GetCheck() == TRUE) {
			m_pEdtStepVccChB[step]->SetWindowText(lpWorkInfo->m_dummyVccSlv);
		}
	}
}

void CModelScenario::OnBnClickedBtnSceDefVddCha() {

	for (int step = 0; step < SCE_MAX_STEP; step++) {
		if (m_pChkStepCheck[step]->GetCheck() == TRUE) {
			m_pEdtStepVddChA[step]->SetWindowText(lpWorkInfo->m_dummyVddMst);
		}
	}
}

void CModelScenario::OnBnClickedBtnSceDefVddChb() {

	for (int step = 0; step < SCE_MAX_STEP; step++) {
		if (m_pChkStepCheck[step]->GetCheck() == TRUE) {
			m_pEdtStepVddChB[step]->SetWindowText(lpWorkInfo->m_dummyVddSlv);
		}
	}
}

void CModelScenario::OnBnClickedBtnSceDefVblMst() {

	for (int step = 0; step < SCE_MAX_STEP; step++) {
		if (m_pChkStepCheck[step]->GetCheck() == TRUE) {
			m_pEdtStepVblMst[step]->SetWindowText(lpWorkInfo->m_dummyVblMst);
		}
	}
}

void CModelScenario::OnBnClickedBtnSceDefVblSlv() {

	for (int step = 0; step < SCE_MAX_STEP; step++) {
		if (m_pChkStepCheck[step]->GetCheck() == TRUE) {
			m_pEdtStepVblSlv[step]->SetWindowText(lpWorkInfo->m_dummyVblSlv);
		}
	}
}

void CModelScenario::OnBnClickedBtnSceDefMclkCha() {

	for (int step = 0; step < SCE_MAX_STEP; step++) {
		if (m_pChkStepCheck[step]->GetCheck() == TRUE) {
			m_pEdtStepDotClkChA[step]->SetWindowText(lpWorkInfo->m_dummyMClk_Odd);
		}
	}
}

void CModelScenario::OnBnClickedBtnSceDefMclkChb() {

	for (int step = 0; step < SCE_MAX_STEP; step++) {
		if (m_pChkStepCheck[step]->GetCheck() == TRUE) {
			m_pEdtStepDotClkChB[step]->SetWindowText(lpWorkInfo->m_dummyMClk_Even);
		}
	}
}

void CModelScenario::Lf_initPatternGroup() {
	CString compStr;
	CString strfilename;
	CString strfilepath;
	WIN32_FIND_DATA wfd;
	HANDLE hSearch;
	int step;

	strfilepath.Format(_T("%s\\*.ptg"), PATH_PATTERN_GROUP);
	hSearch = FindFirstFile(strfilepath, &wfd);

	for (step = 0; step < SCE_MAX_STEP; step++) {
		m_pCmbStepPattern[step]->AddString(_T("SSA(10MS)"));
		m_pCmbStepPattern[step]->AddString(_T("SSA(30MS)"));
	}

	if (hSearch != INVALID_HANDLE_VALUE) {
		if (wfd.dwFileAttributes != FILE_ATTRIBUTE_DIRECTORY) {
			strfilename.Format(_T("%s"), wfd.cFileName);
			strfilename = strfilename.Mid(0, strfilename.GetLength() - 4);
			compStr = strfilename;
			compStr.MakeUpper();
			if (compStr != _T("SSA")) {
				for (step = 0; step < SCE_MAX_STEP; step++) {
					m_pCmbStepPattern[step]->AddString(strfilename);
				}
			}
		}
		while (FindNextFile(hSearch, &wfd)) {
			if (wfd.dwFileAttributes != FILE_ATTRIBUTE_DIRECTORY) {
				strfilename.Format(_T("%s"), wfd.cFileName);
				strfilename = strfilename.Mid(0, strfilename.GetLength() - 4);
				compStr = strfilename;
				compStr.MakeUpper();
				if (compStr != _T("SSA")) {
					for (step = 0; step < SCE_MAX_STEP; step++) {
						m_pCmbStepPattern[step]->AddString(strfilename);
					}
				}
			}
		}
		FindClose(hSearch);
	}
}

void CModelScenario::Lf_initScenarioInfo() {
	for (int step = 0; step < SCE_MAX_STEP; step++) {
		Lf_setDataScenarioInfo(step);
		Lf_enableScenarioStep(step, lpModelInfo->m_nSceStepEnable[m_pCmbSelScenario.GetCurSel()][step]);
	}
}

void CModelScenario::Lf_setDataScenarioInfo(int step) {
	CString sdata;
	int cmbIdx;

	m_pChkStepCheck[step]->SetCheck(lpModelInfo->m_nSceStepEnable[m_pCmbSelScenario.GetCurSel()][step]);

	sdata.Format(_T("%d"), lpModelInfo->m_nSceAgingTime[m_pCmbSelScenario.GetCurSel()][step]);
	m_pEdtStepTime[step]->SetWindowText(sdata);

	sdata.Format(_T("%s"), lpModelInfo->m_sScePatternGroup[m_pCmbSelScenario.GetCurSel()][step]);
	cmbIdx = m_pCmbStepPattern[step]->FindStringExact(0, sdata);
	m_pCmbStepPattern[step]->SetCurSel(cmbIdx);

	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddSceSetVcc[m_pCmbSelScenario.GetCurSel()][step]);
	m_pEdtStepVccChA[step]->SetWindowText(sdata);

	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenSceSetVcc[m_pCmbSelScenario.GetCurSel()][step]);
	m_pEdtStepVccChB[step]->SetWindowText(sdata);

	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddSceSetVdd[m_pCmbSelScenario.GetCurSel()][step]);
	m_pEdtStepVddChA[step]->SetWindowText(sdata);

	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenSceSetVdd[m_pCmbSelScenario.GetCurSel()][step]);
	m_pEdtStepVddChB[step]->SetWindowText(sdata);

	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddSceSetVbl[m_pCmbSelScenario.GetCurSel()][step]);
	m_pEdtStepVblMst[step]->SetWindowText(sdata);

	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenSceSetVbl[m_pCmbSelScenario.GetCurSel()][step]);
	m_pEdtStepVblSlv[step]->SetWindowText(sdata);

	sdata.Format(_T("%.2f"), lpModelInfo->m_fOddSceSetDotClk[m_pCmbSelScenario.GetCurSel()][step]);
	m_pEdtStepDotClkChA[step]->SetWindowText(sdata);

	sdata.Format(_T("%.2f"), lpModelInfo->m_fEvenSceSetDotClk[m_pCmbSelScenario.GetCurSel()][step]);
	m_pEdtStepDotClkChB[step]->SetWindowText(sdata);

	m_pCmbStepOnOff[step]->SetCurSel(lpModelInfo->m_nSceSetOnOff[m_pCmbSelScenario.GetCurSel()][step]);

	sdata.Format(_T("%d"), lpModelInfo->m_nSceSetDelay[m_pCmbSelScenario.GetCurSel()][step]);
	m_pEdtStepDelay[step]->SetWindowText(sdata);
}

void CModelScenario::Lf_enableScenarioStep(int step, BOOL enable) {
	if (enable == TRUE) {
		m_pEdtStepTime[step]->EnableWindow(TRUE);
		m_pCmbStepPattern[step]->EnableWindow(TRUE);
		m_pEdtStepVccChA[step]->EnableWindow(TRUE);
		m_pEdtStepVccChB[step]->EnableWindow(TRUE);
		m_pEdtStepVddChA[step]->EnableWindow(TRUE);
		m_pEdtStepVddChB[step]->EnableWindow(TRUE);
		m_pEdtStepVblMst[step]->EnableWindow(TRUE);
		m_pEdtStepVblSlv[step]->EnableWindow(TRUE);
		m_pEdtStepDotClkChA[step]->EnableWindow(TRUE);
		m_pEdtStepDotClkChB[step]->EnableWindow(TRUE);
		m_pCmbStepOnOff[step]->EnableWindow(TRUE);
		m_pEdtStepDelay[step]->EnableWindow(TRUE);
	} else {
		m_pEdtStepTime[step]->EnableWindow(FALSE);
		m_pCmbStepPattern[step]->EnableWindow(FALSE);
		m_pEdtStepVccChA[step]->EnableWindow(FALSE);
		m_pEdtStepVccChB[step]->EnableWindow(FALSE);
		m_pEdtStepVddChA[step]->EnableWindow(FALSE);
		m_pEdtStepVddChB[step]->EnableWindow(FALSE);
		m_pEdtStepVblMst[step]->EnableWindow(FALSE);
		m_pEdtStepVblSlv[step]->EnableWindow(FALSE);
		m_pEdtStepDotClkChA[step]->EnableWindow(FALSE);
		m_pEdtStepDotClkChB[step]->EnableWindow(FALSE);
		m_pCmbStepOnOff[step]->EnableWindow(FALSE);
		m_pEdtStepDelay[step]->EnableWindow(FALSE);
	}
}

void CModelScenario::Gf_updateModelInfoScenario() {
	Lf_initScenarioGroup();
	Lf_initScenarioInfo();
}

//20-12-22 시나리오 추가
// TODO: 모델 정보 수정시 시나리오 VCC, VDD, VBL, Clk 반영??
// 값 비교 후 이전 값과 일치하면 교체? 
// 1~10번 시나리오 같이 저장 하도록 수정
void CModelScenario::Gf_saveModelInfoScenario(CString groupName, CString modelName) {
	CString skey;
	CString sdata;

	int idx = lastSceIdx;

	CString lpTitle;
	// 저장용 시나리오 이름 설정
	if (idx == 0) {
		lpTitle.Format(_T("SCENARIO_MODE"));
	} else {
		lpTitle.Format(_T("SCENARIO_MODE_%d"), idx + 1);
	}

	// 이름 변경 반영
	skey.Format(_T("NAME"));
	m_pCmbSelScenario.GetWindowText(sdata);
	m_pCmbSelScenario.DeleteString(idx);
	m_pCmbSelScenario.InsertString(idx, sdata);
	lpModelInfo->m_sSceName[idx] = sdata;
	Write_ModelFile(groupName, modelName, lpTitle, skey, sdata);

	for (int step = 0; step < SCE_MAX_STEP; step++) {
		skey.Format(_T("STEP%d_ENABLE"), step + 1);
		lpModelInfo->m_nSceStepEnable[idx][step] = m_pChkStepCheck[step]->GetCheck();
		sdata.Format(_T("%d"), lpModelInfo->m_nSceStepEnable[idx][step]);
		Write_ModelFile(groupName, modelName, lpTitle, skey, sdata);

		skey.Format(_T("STEP%d_TIME"), step + 1);
		m_pEdtStepTime[step]->GetWindowText(sdata);
		lpModelInfo->m_nSceAgingTime[idx][step] = _ttoi(sdata);
		Write_ModelFile(groupName, modelName, lpTitle, skey, sdata);

		skey.Format(_T("STEP%d_PATTERN_GROUP"), step + 1);
		m_pCmbStepPattern[step]->GetWindowText(sdata);
		lpModelInfo->m_sScePatternGroup[idx][step].Format(_T("%s"), sdata);
		Write_ModelFile(groupName, modelName, lpTitle, skey, sdata);

		skey.Format(_T("STEP%d_VCC_CH1"), step + 1);
		m_pEdtStepVccChA[step]->GetWindowText(sdata);
		lpModelInfo->m_fOddSceSetVcc[idx][step] = (float)_tstof(sdata);
		Write_ModelFile(groupName, modelName, lpTitle, skey, sdata);

		skey.Format(_T("STEP%d_VCC_CH2"), step + 1);
		m_pEdtStepVccChB[step]->GetWindowText(sdata);
		lpModelInfo->m_fEvenSceSetVcc[idx][step] = (float)_tstof(sdata);
		Write_ModelFile(groupName, modelName, lpTitle, skey, sdata);

		skey.Format(_T("STEP%d_VDD_CH1"), step + 1);
		m_pEdtStepVddChA[step]->GetWindowText(sdata);
		lpModelInfo->m_fOddSceSetVdd[idx][step] = (float)_tstof(sdata);
		Write_ModelFile(groupName, modelName, lpTitle, skey, sdata);

		skey.Format(_T("STEP%d_VDD_CH2"), step + 1);
		m_pEdtStepVddChB[step]->GetWindowText(sdata);
		lpModelInfo->m_fEvenSceSetVdd[idx][step] = (float)_tstof(sdata);
		Write_ModelFile(groupName, modelName, lpTitle, skey, sdata);

		skey.Format(_T("STEP%d_VBL_MST"), step + 1);
		m_pEdtStepVblMst[step]->GetWindowText(sdata);
		lpModelInfo->m_fOddSceSetVbl[idx][step] = (float)_tstof(sdata);
		Write_ModelFile(groupName, modelName, lpTitle, skey, sdata);

		skey.Format(_T("STEP%d_VBL_SLV"), step + 1);
		m_pEdtStepVblSlv[step]->GetWindowText(sdata);
		lpModelInfo->m_fEvenSceSetVbl[idx][step] = (float)_tstof(sdata);
		Write_ModelFile(groupName, modelName, lpTitle, skey, sdata);

		skey.Format(_T("STEP%d_DOTCLK_CH1"), step + 1);
		m_pEdtStepDotClkChA[step]->GetWindowText(sdata);
		lpModelInfo->m_fOddSceSetDotClk[idx][step] = (float)_tstof(sdata);
		Write_ModelFile(groupName, modelName, lpTitle, skey, sdata);

		skey.Format(_T("STEP%d_DOTCLK_CH2"), step + 1);
		m_pEdtStepDotClkChB[step]->GetWindowText(sdata);
		lpModelInfo->m_fEvenSceSetDotClk[idx][step] = (float)_tstof(sdata);
		Write_ModelFile(groupName, modelName, lpTitle, skey, sdata);

		skey.Format(_T("STEP%d_ONOFF"), step + 1);
		lpModelInfo->m_nSceSetOnOff[idx][step] = m_pCmbStepOnOff[step]->GetCurSel();
		sdata.Format(_T("%d"), lpModelInfo->m_nSceSetOnOff[idx][step]);
		Write_ModelFile(groupName, modelName, lpTitle, skey, sdata);

		skey.Format(_T("STEP%d_DELAY"), step + 1);
		m_pEdtStepDelay[step]->GetWindowText(sdata);
		lpModelInfo->m_nSceSetDelay[idx][step] = _ttoi(sdata);

		// OnOff 설정이 'On'이고 Delay가 '0'이하일 경우 딜레이 1초로 세팅
		if (lpModelInfo->m_nSceSetOnOff[idx][step] == 1 && lpModelInfo->m_nSceSetDelay[idx][step] < 1) {
			lpModelInfo->m_nSceSetDelay[idx][step] = 1;
			sdata = _T("1");
			m_pEdtStepDelay[step]->SetWindowText(_T("1"));
		}
		Write_ModelFile(groupName, modelName, lpTitle, skey, sdata);
	}

	// ComboBox 원래 항목 선택
	m_pCmbSelScenario.SetCurSel(idx);
}


void CModelScenario::Lf_initLocalValue() {
	int step = 0;

	for (step = 0; step < SCE_MAX_STEP; step++) {	// memory 충돌을 피하기 위하여 memset()대신 for문으로 초기화 한다.
		m_pChkStepCheck[step] = NULL;
		m_pEdtStepTime[step] = NULL;
		m_pCmbStepPattern[step] = NULL;
		m_pEdtStepVccChA[step] = NULL;
		m_pEdtStepVccChB[step] = NULL;
		m_pEdtStepVddChA[step] = NULL;
		m_pEdtStepVddChB[step] = NULL;
		m_pEdtStepVblMst[step] = NULL;
		m_pEdtStepVblSlv[step] = NULL;
		m_pEdtStepDotClkChA[step] = NULL;
		m_pEdtStepDotClkChB[step] = NULL;
		m_pCmbStepOnOff[step] = NULL;
		m_pEdtStepDelay[step] = NULL;
	}

	step = 0;
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP1);
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP2);
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP3);
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP4);
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP5);
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP6);
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP7);
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP8);
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP9);
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP10);
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP11);
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP12);
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP13);
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP14);
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP15);
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP16);
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP17);
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP18);
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP19);
	m_pChkStepCheck[step++] = (CButton*)GetDlgItem(IDC_CHK_SCE_CHECK_STEP20);

	step = 0;
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP1);
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP2);
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP3);
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP4);
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP5);
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP6);
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP7);
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP8);
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP9);
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP10);
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP11);
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP12);
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP13);
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP14);
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP15);
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP16);
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP17);
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP18);
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP19);
	m_pEdtStepTime[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_TIME_STEP20);

	step = 0;
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP1);
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP2);
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP3);
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP4);
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP5);
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP6);
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP7);
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP8);
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP9);
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP10);
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP11);
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP12);
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP13);
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP14);
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP15);
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP16);
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP17);
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP18);
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP19);
	m_pCmbStepPattern[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_PATTERN_STEP20);

	step = 0;
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP1);
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP2);
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP3);
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP4);
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP5);
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP6);
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP7);
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP8);
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP9);
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP10);
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP11);
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP12);
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP13);
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP14);
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP15);
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP16);
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP17);
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP18);
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP19);
	m_pEdtStepVccChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP20);

	step = 0;
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP1);
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP2);
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP3);
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP4);
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP5);
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP6);
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP7);
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP8);
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP9);
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP10);
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP11);
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP12);
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP13);
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP14);
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP15);
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP16);
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP17);
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP18);
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP19);
	m_pEdtStepVccChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP20);

	step = 0;
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP1);
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP2);
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP3);
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP4);
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP5);
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP6);
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP7);
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP8);
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP9);
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP10);
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP11);
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP12);
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP13);
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP14);
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP15);
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP16);
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP17);
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP18);
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP19);
	m_pEdtStepVddChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP20);

	step = 0;
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP1);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP2);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP3);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP4);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP5);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP6);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP7);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP8);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP9);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP10);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP11);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP12);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP13);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP14);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP15);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP16);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP17);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP18);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP19);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP20);

	step = 0;
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP1);
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP2);
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP3);
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP4);
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP5);
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP6);
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP7);
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP8);
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP9);
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP10);
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP11);
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP12);
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP13);
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP14);
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP15);
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP16);
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP17);
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP18);
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP19);
	m_pEdtStepVblMst[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP20);

	step = 0;
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP1);
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP2);
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP3);
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP4);
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP5);
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP6);
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP7);
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP8);
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP9);
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP10);
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP11);
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP12);
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP13);
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP14);
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP15);
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP16);
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP17);
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP18);
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP19);
	m_pEdtStepVblSlv[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP20);

	step = 0;
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP1);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP2);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP3);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP4);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP5);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP6);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP7);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP8);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP9);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP10);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP11);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP12);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP13);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP14);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP15);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP16);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP17);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP18);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP19);
	m_pEdtStepVddChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP20);













	step = 0;
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP1);
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP2);
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP3);
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP4);
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP5);
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP6);
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP7);
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP8);
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP9);
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP10);
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP11);
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP12);
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP13);
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP14);
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP15);
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP16);
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP17);
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP18);
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP19);
	m_pEdtStepDotClkChA[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP20);

	step = 0;
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP1);
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP2);
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP3);
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP4);
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP5);
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP6);
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP7);
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP8);
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP9);
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP10);
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP11);
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP12);
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP13);
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP14);
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP15);
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP16);
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP17);
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP18);
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP19);
	m_pEdtStepDotClkChB[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP20);

	step = 0;
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP1);
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP2);
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP3);
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP4);
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP5);
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP6);
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP7);
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP8);
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP9);
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP10);
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP11);
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP12);
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP13);
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP14);
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP15);
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP16);
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP17);
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP18);
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP19);
	m_pCmbStepOnOff[step++] = (CComboBox*)GetDlgItem(IDC_CMB_SCE_ONOFF_STEP20);

	step = 0;
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP1);
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP2);
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP3);
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP4);
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP5);
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP6);
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP7);
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP8);
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP9);
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP10);
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP11);
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP12);
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP13);
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP14);
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP15);
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP16);
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP17);
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP18);
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP19);
	m_pEdtStepDelay[step++] = (CEdit*)GetDlgItem(IDC_EDT_SCE_DELAY_STEP20);
}

void CModelScenario::Lf_initFontset() {
	mFont[0].CreateFont(150, 70, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[1].CreateFont(44, 20, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[2].CreateFont(32, 13, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[3].CreateFont(24, 11, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[4].CreateFont(19, 8, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ProtoType"));

	mFont[5].CreateFont(17, 7, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[6].CreateFont(24, 9, 0, 0, FW_NORMAL, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
}

void CModelScenario::Lf_itemEnableDisable(BOOL enb) {
	if (enb == TRUE) {
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP1)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP2)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP3)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP4)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP5)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP6)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP7)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP8)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP9)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP10)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP11)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP12)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP13)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP14)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP15)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP16)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP17)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP18)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP19)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP20)->EnableWindow(TRUE);

		GetDlgItem(IDC_EDT_SCE_TIME_STEP1)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP2)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP3)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP4)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP5)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP6)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP7)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP8)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP9)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP10)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP11)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP12)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP13)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP14)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP15)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP16)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP17)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP18)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP19)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP20)->EnableWindow(TRUE);

		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP1)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP2)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP3)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP4)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP5)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP6)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP7)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP8)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP9)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP10)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP11)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP12)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP13)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP14)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP15)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP16)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP17)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP18)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP19)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP20)->EnableWindow(TRUE);

		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP1)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP2)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP3)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP4)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP5)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP6)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP7)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP8)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP9)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP10)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP11)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP12)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP13)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP14)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP15)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP16)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP17)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP18)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP19)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP20)->EnableWindow(TRUE);

		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP1)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP2)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP3)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP4)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP5)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP6)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP7)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP8)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP9)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP10)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP11)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP12)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP13)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP14)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP15)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP16)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP17)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP18)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP19)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP20)->EnableWindow(TRUE);

		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP1)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP2)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP3)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP4)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP5)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP6)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP7)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP8)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP9)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP10)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP11)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP12)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP13)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP14)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP15)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP16)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP17)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP18)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP19)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP20)->EnableWindow(TRUE);

		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP1)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP2)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP3)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP4)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP5)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP6)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP7)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP8)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP9)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP10)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP11)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP12)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP13)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP14)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP15)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP16)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP17)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP18)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP19)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP20)->EnableWindow(TRUE);

		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP1)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP2)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP3)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP4)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP5)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP6)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP7)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP8)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP9)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP10)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP11)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP12)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP13)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP14)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP15)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP16)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP17)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP18)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP19)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP20)->EnableWindow(TRUE);

		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP1)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP2)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP3)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP4)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP5)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP6)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP7)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP8)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP9)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP10)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP11)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP12)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP13)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP14)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP15)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP16)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP17)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP18)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP19)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP20)->EnableWindow(TRUE);

		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP1)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP2)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP3)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP4)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP5)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP6)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP7)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP8)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP9)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP10)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP11)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP12)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP13)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP14)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP15)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP16)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP17)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP18)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP19)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP20)->EnableWindow(TRUE);

		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP1)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP2)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP3)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP4)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP5)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP6)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP7)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP8)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP9)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP10)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP11)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP12)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP13)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP14)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP15)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP16)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP17)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP18)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP19)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP20)->EnableWindow(TRUE);

		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP1)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP2)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP3)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP4)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP5)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP6)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP7)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP8)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP9)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP10)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP11)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP12)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP13)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP14)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP15)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP16)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP17)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP18)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP19)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP20)->EnableWindow(TRUE);

		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP1)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP2)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP3)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP4)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP5)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP6)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP7)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP8)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP9)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP10)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP11)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP12)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP13)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP14)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP15)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP16)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP17)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP18)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP19)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP20)->EnableWindow(TRUE);

		GetDlgItem(IDC_EDT_SCE_DELAY_STEP1)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP2)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP3)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP4)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP5)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP6)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP7)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP8)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP9)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP10)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP11)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP12)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP13)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP14)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP15)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP16)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP17)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP18)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP19)->EnableWindow(TRUE);
	} else {
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP1)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP2)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP3)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP4)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP5)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP6)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP7)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP8)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP9)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP10)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP11)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP12)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP13)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP14)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP15)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP16)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP17)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP18)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP19)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHK_SCE_CHECK_STEP20)->EnableWindow(FALSE);


		GetDlgItem(IDC_EDT_SCE_TIME_STEP1)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP2)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP3)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP4)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP5)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP6)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP7)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP8)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP9)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP10)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP11)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP12)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP13)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP14)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP15)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP16)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP17)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP18)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP19)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_TIME_STEP20)->EnableWindow(FALSE);


		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP1)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP2)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP3)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP4)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP5)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP6)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP7)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP8)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP9)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP10)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP11)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP12)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP13)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP14)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP15)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP16)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP17)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP18)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP19)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_PATTERN_STEP20)->EnableWindow(FALSE);

		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP1)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP2)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP3)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP4)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP5)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP6)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP7)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP8)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP9)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP10)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP11)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP12)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP13)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP14)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP15)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP16)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP17)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP18)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP19)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHA_STEP20)->EnableWindow(FALSE);

		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP1)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP2)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP3)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP4)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP5)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP6)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP7)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP8)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP9)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP10)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP11)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP12)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP13)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP14)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP15)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP16)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP17)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP18)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP19)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VCC_CHB_STEP20)->EnableWindow(FALSE);

		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP1)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP2)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP3)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP4)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP5)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP6)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP7)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP8)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP9)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP10)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP11)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP12)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP13)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP14)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP15)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP16)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP17)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP18)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP19)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHA_STEP20)->EnableWindow(FALSE);

		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP1)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP2)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP3)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP4)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP5)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP6)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP7)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP8)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP9)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP10)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP11)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP12)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP13)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP14)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP15)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP16)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP17)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP18)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP19)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP20)->EnableWindow(FALSE);

		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP1)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP2)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP3)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP4)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP5)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP6)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP7)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP8)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP9)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP10)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP11)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP12)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP13)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP14)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP15)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP16)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP17)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP18)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP19)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_MST_STEP20)->EnableWindow(FALSE);

		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP1)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP2)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP3)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP4)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP5)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP6)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP7)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP8)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP9)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP10)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP11)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP12)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP13)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP14)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP15)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP16)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP17)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP18)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP19)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VBL_SLV_STEP20)->EnableWindow(FALSE);

		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP1)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP2)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP3)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP4)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP5)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP6)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP7)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP8)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP9)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP10)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP11)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP12)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP13)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP14)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP15)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP16)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP17)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP18)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP19)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_VDD_CHB_STEP20)->EnableWindow(FALSE);

		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP1)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP2)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP3)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP4)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP5)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP6)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP7)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP8)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP9)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP10)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP11)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP12)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP13)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP14)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP15)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP16)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP17)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP18)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP19)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHA_STEP20)->EnableWindow(FALSE);

		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP1)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP2)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP3)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP4)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP5)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP6)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP7)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP8)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP9)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP10)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP11)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP12)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP13)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP14)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP15)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP16)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP17)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP18)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP19)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DOTCLK_CHB_STEP20)->EnableWindow(FALSE);

		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP1)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP2)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP3)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP4)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP5)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP6)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP7)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP8)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP9)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP10)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP11)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP12)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP13)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP14)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP15)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP16)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP17)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP18)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP19)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SCE_ONOFF_STEP20)->EnableWindow(FALSE);

		GetDlgItem(IDC_EDT_SCE_DELAY_STEP1)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP2)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP3)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP4)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP5)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP6)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP7)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP8)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP9)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP10)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP11)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP12)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP13)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP14)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP15)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP16)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP17)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP18)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP19)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP20)->EnableWindow(FALSE);
	}
}

//20-12-22 시나리오 추가 이름 추가
void CModelScenario::Lf_initScenarioGroup() {
	// 리스트 초기화
	m_pCmbSelScenario.ResetContent();
	// 리스트 추가
	for (int i = 0; i < MAX_SCENARIO; i++) {
		m_pCmbSelScenario.AddString(lpModelInfo->m_sSceName[i]);
	}
	//첫번째 리스트 선택
	m_pCmbSelScenario.SetCurSel(0);
	lastSceIdx = 0;
}

void CModelScenario::OnCbnSelchangeCmbSelsce() {
	Lf_initScenarioInfo();

	lastSceIdx = m_pCmbSelScenario.GetCurSel();
}

// 시나리오 선택 콤보박스 아이템 이름 변경
void CModelScenario::OnCbnEditchangeCmbSelsce() {

}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep1() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP1)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP1)->SetWindowText(_T("1"));
}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep2() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP2)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP2)->SetWindowText(_T("1"));
}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep3() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP3)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP3)->SetWindowText(_T("1"));
}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep4() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP4)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP4)->SetWindowText(_T("1"));
}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep5() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP5)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP5)->SetWindowText(_T("1"));
}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep6() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP6)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP6)->SetWindowText(_T("1"));
}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep7() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP7)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP7)->SetWindowText(_T("1"));
}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep8() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP8)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP8)->SetWindowText(_T("1"));
}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep9() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP9)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP9)->SetWindowText(_T("1"));
}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep10() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP10)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP10)->SetWindowText(_T("1"));
}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep11() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP11)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP11)->SetWindowText(_T("1"));
}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep12() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP12)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP12)->SetWindowText(_T("1"));
}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep13() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP13)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP13)->SetWindowText(_T("1"));
}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep14() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP14)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP14)->SetWindowText(_T("1"));
}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep15() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP15)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP15)->SetWindowText(_T("1"));
}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep16() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP16)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP16)->SetWindowText(_T("1"));
}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep17() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP17)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP17)->SetWindowText(_T("1"));
}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep18() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP18)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP18)->SetWindowText(_T("1"));
}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep19() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP19)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP19)->SetWindowText(_T("1"));
}


void CModelScenario::OnCbnSelchangeCmbSceOnoffStep20() {
	CString tmp;
	GetDlgItem(IDC_EDT_SCE_DELAY_STEP20)->GetWindowText(tmp);
	if (tmp == "0")
		GetDlgItem(IDC_EDT_SCE_DELAY_STEP20)->SetWindowText(_T("1"));
}


void CModelScenario::OnOK() {
	// tab view 사라짐 방지
	//CDialog::OnOK();
}


void CModelScenario::OnCancel() {
	/// tab view 사라짐 방지
	//CDialog::OnCancel();
}


void CModelScenario::OnShowWindow(BOOL bShow, UINT nStatus) {
	CDialog::OnShowWindow(bShow, nStatus);

	// Dialog Open 시 Scenario Data Load
	if(bShow && _is_loaded) {
		Lf_initScenarioInfo();
		_is_loaded = false;
	}
}
