// System.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "System.h"


// CSystem 대화 상자입니다.

IMPLEMENT_DYNAMIC(CSystem, CDialog)

CSystem::CSystem(CWnd* pParent /*=NULL*/)
	: CDialog(CSystem::IDD, pParent) {

}

CSystem::~CSystem() {}

void CSystem::DoDataExchange(CDataExchange* pDX) {
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CBO_TEMP_COMPORT, m_cboComport);
	DDX_Control(pDX, IDC_CMB_SYS_LOGINTERVAL, m_cmbSysLogInterval);
	DDX_Control(pDX, IDC_EDIT_EQP_NAME, m_edtEqpName);
	DDX_Control(pDX, IDC_BTN_SAVE, m_btnSysSave);
	DDX_Control(pDX, IDCANCEL, m_btnSysCancel);
	DDX_Control(pDX, IDC_EDIT_ETHERNET_INITIAL_TIME, m_edtEthInitTime);

	DDX_Control(pDX, IDC_CBO_TURN_OFF_AFTER_AGING, m_cboTurnoffAfterAging);
	DDX_Control(pDX, IDC_EDIT_TEMP_HIGH_LIMIT, m_edtTempHighLimit);
	DDX_Control(pDX, IDC_EDIT_TEMP_LOW_LIMIT, m_edtTempLowLimit);
}


BEGIN_MESSAGE_MAP(CSystem, CDialog)
	ON_BN_CLICKED(IDC_BTN_SAVE, &CSystem::OnBnClickedBtnSave)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
END_MESSAGE_MAP()


// CSystem 메시지 처리기입니다.

BOOL CSystem::OnInitDialog() {
	CDialog::OnInitDialog();

	m_pApp->Gf_writeMLog("[System Menu]", "Dialog Open");

	lpSystemInfo = m_pApp->GetSystemInfo();
	lpModelInfo = m_pApp->GetModelInfo();
	lpWorkInfo = m_pApp->GetWorkInfo();

	Lf_initFontset();
	Lf_initColorBrush();
	Lf_initControlItems();
	Lf_initBtnIcon();

	if (m_pApp->m_bUserIdMaster == TRUE)		Lf_itemEnableDisable(TRUE);
	else									Lf_itemEnableDisable(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSystem::OnDestroy() {
	CDialog::OnDestroy();


	for (int i = 0; i < COLOR_IDX_MAX; i++)		mBrush[i].DeleteObject();
	for (int i = 0; i < FONT_IDX_MAX; i++)		mFont[i].DeleteObject();
}

void CSystem::Lf_initBtnIcon() {
	m_btnSysSave.LoadBitmaps(IDB_BIT_SAVE, IDC_BTN_SAVE_F, IDB_BIT_SAVE, IDB_BIT_SAVE);
	m_btnSysSave.SizeToContent();

	m_btnSysCancel.LoadBitmaps(IDB_BIT_CANCEL, IDB_BIT_CANCEL_F, IDB_BIT_CANCEL, IDB_BIT_CANCEL);
	m_btnSysCancel.SizeToContent();
}

void CSystem::Lf_initFontset() {
	mFont[0].CreateFont(150, 70, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[1].CreateFont(44, 20, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_STT_SYSTEM_TIT)->SetFont(&mFont[1]);

	mFont[2].CreateFont(26, 12, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[3].CreateFont(24, 10, 0, 0, FW_MEDIUM, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[4].CreateFont(19, 8, 0, 0, FW_MEDIUM, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[5].CreateFont(16, 7, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
}

void CSystem::Lf_initColorBrush() {
	// 각 Control의 COLOR 설정을 위한 Brush를 Setting 한다.
	mBrush[COLOR_IDX_BLACK].CreateSolidBrush(COLOR_BLACK);
	mBrush[COLOR_IDX_WHITE].CreateSolidBrush(COLOR_WHITE);
	mBrush[COLOR_IDX_RED].CreateSolidBrush(COLOR_RED);
	mBrush[COLOR_IDX_GREEN].CreateSolidBrush(COLOR_GREEN);
	mBrush[COLOR_IDX_BLUE].CreateSolidBrush(COLOR_BLUE);
	mBrush[COLOR_IDX_SEABLUE].CreateSolidBrush(COLOR_SEABLUE);
	mBrush[COLOR_IDX_SKYBLUE].CreateSolidBrush(COLOR_SKYBLUE);
	mBrush[COLOR_IDX_ORANGE].CreateSolidBrush(COLOR_ORANGE);
	mBrush[COLOR_IDX_VERDANT].CreateSolidBrush(COLOR_VERDANT);
	mBrush[COLOR_IDX_INDIGO].CreateSolidBrush(COLOR_INDIGO);
	mBrush[COLOR_IDX_LIGHT_RED].CreateSolidBrush(COLOR_LIGHT_RED);
	mBrush[COLOR_IDX_LIGHT_GREEN].CreateSolidBrush(COLOR_LIGHT_GREEN);
	mBrush[COLOR_IDX_LIGHT_BLUE].CreateSolidBrush(COLOR_LIGHT_BLUE);
	mBrush[COLOR_IDX_LIGHT_ORANGE].CreateSolidBrush(COLOR_LIGHT_ORANGE);
	mBrush[COLOR_IDX_DARK_RED].CreateSolidBrush(COLOR_DARK_RED);
	mBrush[COLOR_IDX_DARK_ORANGE].CreateSolidBrush(COLOR_DARK_ORANGE);
	mBrush[COLOR_IDX_GRAY64].CreateSolidBrush(COLOR_GRAY64);
	mBrush[COLOR_IDX_GRAY128].CreateSolidBrush(COLOR_GRAY128);
	mBrush[COLOR_IDX_GRAY159].CreateSolidBrush(COLOR_GRAY159);
	mBrush[COLOR_IDX_GRAY192].CreateSolidBrush(COLOR_GRAY192);
	mBrush[COLOR_IDX_GRAY224].CreateSolidBrush(COLOR_GRAY224);
	mBrush[COLOR_IDX_GRAY240].CreateSolidBrush(COLOR_GRAY240);
	mBrush[COLOR_IDX_BLUISH].CreateSolidBrush(COLOR_BLUISH);
	mBrush[COLOR_IDX_JADERED].CreateSolidBrush(COLOR_JADERED);
	mBrush[COLOR_IDX_N_BLUE].CreateSolidBrush(COLOR_N_BLUE);
	mBrush[COLOR_IDX_LIGHT_CYAN].CreateSolidBrush(COLOR_LIGHT_CYAN);
	mBrush[COLOR_IDX_RED_DEP1].CreateSolidBrush(COLOR_RED_DEP1);

	mBrush[COLOR_IDX_PRIMARY].CreateSolidBrush(COLOR_PRIMARY);
	mBrush[COLOR_IDX_PRIMARY_LIGHT].CreateSolidBrush(COLOR_PRIMARY_LIGHT);
	mBrush[COLOR_IDX_PRIMARY_DARK].CreateSolidBrush(COLOR_PRIMARY_DARK);
	mBrush[COLOR_IDX_SECONDARY].CreateSolidBrush(COLOR_SECONDARY);
	mBrush[COLOR_IDX_INFO].CreateSolidBrush(COLOR_INFO);
	mBrush[COLOR_IDX_WARNING].CreateSolidBrush(COLOR_WARNING);
	mBrush[COLOR_IDX_SUCCESS].CreateSolidBrush(COLOR_SUCCESS);
	mBrush[COLOR_IDX_DANGER].CreateSolidBrush(COLOR_DANGER);
	mBrush[COLOR_IDX_BG].CreateSolidBrush(COLOR_BG);
}

void CSystem::OnBnClickedBtnSave() {

	CString sdata = _T("");

	lpSystemInfo->m_nTempComtPort = m_cboComport.GetCurSel();
	Write_SysIniFile(_T("SYSTEM"), _T("TEMP_CONTROLLER_PORT"), lpSystemInfo->m_nTempComtPort);

	GetDlgItem(IDC_EDIT_EQP_NAME)->GetWindowText(lpSystemInfo->m_sEqpName);
	Write_SysIniFile(_T("SYSTEM"), _T("EQP_NAME"), lpSystemInfo->m_sEqpName);

	lpSystemInfo->m_nLogInterval = m_cmbSysLogInterval.GetCurSel();
	Write_SysIniFile(_T("SYSTEM"), _T("LOG_WRITE_INTERVAL"), lpSystemInfo->m_nLogInterval);

	m_edtEthInitTime.GetWindowText(sdata);
	lpSystemInfo->m_nEthInitTime = _ttoi(sdata);
	Write_SysIniFile(_T("SYSTEM"), _T("ETH_INIT_TIME"), lpSystemInfo->m_nEthInitTime);

	lpSystemInfo->m_nTurnOffAfterAging = m_cboTurnoffAfterAging.GetCurSel();
	Write_SysIniFile(_T("SYSTEM"), _T("TURN_OFF_AFT_AGING"), lpSystemInfo->m_nTurnOffAfterAging);

	m_edtTempHighLimit.GetWindowText(sdata);
	lpSystemInfo->m_fTempHighLimit = (float)_tstof(sdata);
	Write_SysIniFile(_T("SYSTEM"), _T("TEMP_HIGH_LIMIT"), lpSystemInfo->m_fTempHighLimit);

	m_edtTempLowLimit.GetWindowText(sdata);
	lpSystemInfo->m_fTempLowLimit = (float)_tstof(sdata);
	Write_SysIniFile(_T("SYSTEM"), _T("TEMP_LOW_LIMIT"), lpSystemInfo->m_fTempLowLimit);

	m_pApp->Gf_initComPortOpen();
}

HBRUSH CSystem::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	switch (nCtlColor) {
	case CTLCOLOR_MSGBOX:
		break;
	case CTLCOLOR_EDIT:
		break;
	case CTLCOLOR_LISTBOX:
		break;
	case CTLCOLOR_SCROLLBAR:
		break;
	case CTLCOLOR_BTN:
		break;
	case CTLCOLOR_STATIC:		// Static, CheckBox control
		if (pWnd->GetDlgCtrlID() == IDC_STT_SYSTEM_TIT) {
			pDC->SetBkColor(COLOR_PRIMARY_DARK);
			pDC->SetTextColor(COLOR_WHITE);
			return mBrush[COLOR_IDX_PRIMARY_DARK];
		}

		break;
	}
	return hbr;
}

void CSystem::OnPaint() {
	CPaintDC dc(this); // device context for painting

	// 그리기 메시지에 대해서는 CDialog::OnPaint()을(를) 호출하지 마십시오.
	CRect rect, rect_ori;
	GetClientRect(&rect);
	rect_ori = rect;
	rect.bottom = 100;
	dc.FillSolidRect(rect, COLOR_PRIMARY_DARK);

	rect.top = rect.bottom;
	rect.bottom += 5;
	dc.FillSolidRect(rect, COLOR_WHITE);

	CDialog::OnPaint();
}

void CSystem::Lf_initControlItems() {
	CString sdata = _T("");

	m_edtEqpName.SetWindowText(lpSystemInfo->m_sEqpName);

	m_cboComport.SetCurSel(lpSystemInfo->m_nTempComtPort);

	m_cmbSysLogInterval.SetCurSel(lpSystemInfo->m_nLogInterval);

	sdata.Format(_T("%d"), lpSystemInfo->m_nEthInitTime);
	m_edtEthInitTime.SetWindowText(sdata);

	m_cboTurnoffAfterAging.SetCurSel(lpSystemInfo->m_nTurnOffAfterAging);

	sdata.Format(_T("%.1f"), lpSystemInfo->m_fTempHighLimit);
	m_edtTempHighLimit.SetWindowText(sdata);

	sdata.Format(_T("%.1f"), lpSystemInfo->m_fTempLowLimit);
	m_edtTempLowLimit.SetWindowText(sdata);
}

void CSystem::Lf_itemEnableDisable(BOOL enb) {
	if (enb == TRUE) {
		GetDlgItem(IDC_EDIT_EQP_NAME)->EnableWindow(TRUE);
		GetDlgItem(IDC_CMB_SYS_LOGINTERVAL)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_TEMP_COMPORT)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_ETHERNET_INITIAL_TIME)->EnableWindow(TRUE);
		GetDlgItem(IDC_CBO_TURN_OFF_AFTER_AGING)->EnableWindow(TRUE);
	} else {
		GetDlgItem(IDC_EDIT_EQP_NAME)->EnableWindow(FALSE);
		GetDlgItem(IDC_CMB_SYS_LOGINTERVAL)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_TEMP_COMPORT)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_ETHERNET_INITIAL_TIME)->EnableWindow(FALSE);
		GetDlgItem(IDC_CBO_TURN_OFF_AFTER_AGING)->EnableWindow(FALSE);
	}
}