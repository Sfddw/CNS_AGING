// AutoFirmware.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "AutoFirmware.h"
#include "MessageError.h"
#include "MessageQuestion.h"

// CAutoFirmware 대화 상자입니다.
#pragma comment(lib, "UxTheme.lib")

IMPLEMENT_DYNAMIC(CAutoFirmware, CDialog)

CAutoFirmware::CAutoFirmware(CWnd* pParent /*=NULL*/) : CDialog(CAutoFirmware::IDD, pParent) {

}

CAutoFirmware::~CAutoFirmware() {
	delete m_pFirmwareData;
}

void CAutoFirmware::DoDataExchange(CDataExchange* pDX) {
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STT_FW_TITLE, m_sttFwTitle);
	DDX_Control(pDX, IDC_BTN_FW_MAIN, m_btnFwMain);
	DDX_Control(pDX, IDC_STT_FW_FWOPERATION, m_sttFwFWOperation);
	DDX_Control(pDX, IDC_BTN_FW_FILELOAD, m_btnFwFileLoad);
	DDX_Control(pDX, IDC_STT_FW_FILEPATH, m_sttFwFileName);
	DDX_Control(pDX, IDC_BTN_FW_START, m_btnFwStart);
	DDX_Control(pDX, IDC_PROG_FW_PROGRESS, m_progFwProgress);
	DDX_Control(pDX, IDC_STT_FW_VERSION_INFO, m_sttFwVersionInfo);
	DDX_Control(pDX, IDC_STT_FW_PERCENT, m_sttFwPercent);
	DDX_Control(pDX, IDC_BTN_FW_READVERSION, m_btnFwReadVersion);
	DDX_Control(pDX, IDC_CHK_FW_GROUPALL, m_chkFwGroupALL);
	DDX_Control(pDX, IDC_CHK_FW_GROUPA, m_chkFwGroupA);
	DDX_Control(pDX, IDC_CHK_FW_GROUPB, m_chkFwGroupB);
	DDX_Control(pDX, IDC_CHK_FW_GROUPC, m_chkFwGroupC);
	DDX_Control(pDX, IDC_CHK_FW_GROUPD, m_chkFwGroupD);
	DDX_Control(pDX, IDC_CHK_FW_GROUPE, m_chkFwGroupE);
	DDX_Control(pDX, IDC_CHK_FW_GROUPF, m_chkFwGroupF);
	DDX_Control(pDX, IDC_STT_FW_GROUPOPERATION, m_sttFwGROperation);
	DDX_Control(pDX, IDC_STT_FW_STATUS, m_sttFwStatus);
	DDX_Control(pDX, IDC_CBO_TARGET_SELECT, m_cboTargetSel);
}


BEGIN_MESSAGE_MAP(CAutoFirmware, CDialog)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_FW_MAIN, &CAutoFirmware::OnBnClickedBtnFwMain)
	ON_BN_CLICKED(IDC_BTN_FW_FILELOAD, &CAutoFirmware::OnBnClickedBtnFwFileload)
	ON_BN_CLICKED(IDC_BTN_FW_START, &CAutoFirmware::OnBnClickedBtnFwStart)
	ON_BN_CLICKED(IDC_BTN_FW_READVERSION, &CAutoFirmware::OnBnClickedBtnFwReadversion)
	ON_BN_CLICKED(IDC_CHK_FW_GROUPALL, &CAutoFirmware::OnBnClickedChkFwGroupall)
	ON_BN_CLICKED(IDC_CHK_FW_GROUPA, &CAutoFirmware::OnBnClickedChkFwGroupa)
	ON_BN_CLICKED(IDC_CHK_FW_GROUPB, &CAutoFirmware::OnBnClickedChkFwGroupb)
	ON_BN_CLICKED(IDC_CHK_FW_GROUPC, &CAutoFirmware::OnBnClickedChkFwGroupc)
	ON_BN_CLICKED(IDC_CHK_FW_GROUPD, &CAutoFirmware::OnBnClickedChkFwGroupd)
	ON_BN_CLICKED(IDC_CHK_FW_GROUPE, &CAutoFirmware::OnBnClickedChkFwGroupe)
	ON_BN_CLICKED(IDC_CHK_FW_GROUPF, &CAutoFirmware::OnBnClickedChkFwGroupf)
	ON_WM_PAINT()
END_MESSAGE_MAP()


// CAutoFirmware 메시지 처리기입니다.

BOOL CAutoFirmware::OnInitDialog() {
	CDialog::OnInitDialog();

	lpSystemInfo = m_pApp->GetSystemInfo();
	lpModelInfo = m_pApp->GetModelInfo();
	lpWorkInfo = m_pApp->GetWorkInfo();

	m_pApp->Gf_writeMLog("[Firmware]", "Dialog Open");

	Lf_initLocalValue();
	Lf_initFontset();
	Lf_initColorBrush();
	Lf_initBtnIcon();

	m_pApp->Gf_setGradientStatic01(&m_sttFwFWOperation, &mFont[4], TRUE);
	m_pApp->Gf_setGradientStatic01(&m_sttFwGROperation, &mFont[4], TRUE);
	m_pApp->Gf_setGradientStatic01(&m_sttFwVersionInfo, &mFont[4], TRUE);

	if (m_pApp->m_bUserIdMaster == TRUE)
		GetDlgItem(IDC_CBO_TARGET_SELECT)->ShowWindow(TRUE);
	else
		GetDlgItem(IDC_CBO_TARGET_SELECT)->ShowWindow(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CAutoFirmware::OnDestroy() {
	CDialog::OnDestroy();

	for (int i = 0; i < COLOR_IDX_MAX; i++)		mBrush[i].DeleteObject();
	for (int i = 0; i < FONT_IDX_MAX; i++)		mFont[i].DeleteObject();
}

HBRUSH CAutoFirmware::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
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
		if (pWnd->GetDlgCtrlID() == IDC_CHK_FW_GROUPALL) {
			if (m_chkFwGroupALL.GetCheck() == TRUE)	pDC->SetTextColor(COLOR_BLUE);
		}
		if (pWnd->GetDlgCtrlID() == IDC_CHK_FW_GROUPA) {
			if (m_chkFwGroupA.GetCheck() == TRUE)	pDC->SetTextColor(COLOR_BLUE);
		}
		if (pWnd->GetDlgCtrlID() == IDC_CHK_FW_GROUPB) {
			if (m_chkFwGroupB.GetCheck() == TRUE)	pDC->SetTextColor(COLOR_BLUE);
		}
		if (pWnd->GetDlgCtrlID() == IDC_CHK_FW_GROUPC) {
			if (m_chkFwGroupC.GetCheck() == TRUE)	pDC->SetTextColor(COLOR_BLUE);
		}
		if (pWnd->GetDlgCtrlID() == IDC_CHK_FW_GROUPD) {
			if (m_chkFwGroupD.GetCheck() == TRUE)	pDC->SetTextColor(COLOR_BLUE);
		}
		if (pWnd->GetDlgCtrlID() == IDC_CHK_FW_GROUPE) {
			if (m_chkFwGroupE.GetCheck() == TRUE)	pDC->SetTextColor(COLOR_BLUE);
		}
		if (pWnd->GetDlgCtrlID() == IDC_CHK_FW_GROUPF) {
			if (m_chkFwGroupF.GetCheck() == TRUE)	pDC->SetTextColor(COLOR_BLUE);
		}

		if (pWnd->GetDlgCtrlID() == IDC_STT_FW_TITLE) {
			pDC->SetBkColor(COLOR_PRIMARY_DARK);
			pDC->SetTextColor(COLOR_WHITE);
			return mBrush[COLOR_IDX_PRIMARY_DARK];
		}
		if (pWnd->GetDlgCtrlID() == IDC_STT_FW_GROUPOPERATION) {
			pDC->SetBkColor(COLOR_GRAY128);
			pDC->SetTextColor(COLOR_WHITE);
			return mBrush[COLOR_IDX_GRAY128];
		}
		if (pWnd->GetDlgCtrlID() == IDC_STT_FW_FWOPERATION) {
			pDC->SetBkColor(COLOR_GRAY128);
			pDC->SetTextColor(COLOR_WHITE);
			return mBrush[COLOR_IDX_GRAY128];
		}
		if (pWnd->GetDlgCtrlID() == IDC_STT_FW_CHOPERATION) {
			pDC->SetBkColor(COLOR_GRAY128);
			pDC->SetTextColor(COLOR_WHITE);
			return mBrush[COLOR_IDX_GRAY128];
		}
		if (pWnd->GetDlgCtrlID() == IDC_STT_FW_STATUS) {
			pDC->SetBkColor(COLOR_GRAY128);
			pDC->SetTextColor(COLOR_BLACK);
			return mBrush[COLOR_IDX_GRAY128];
		}
		if ((pWnd->GetDlgCtrlID() == IDC_STT_FW_CH01)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_CH02)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_CH03)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_CH04)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_CH05)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_CH06)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_CH07)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_CH08)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_CH09)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_CH10)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_GROUP_CTRL_BOARD)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_TOWERLAMP)) {
			pDC->SetBkColor(COLOR_PRIMARY_LIGHT);
			pDC->SetTextColor(COLOR_WHITE);
			return mBrush[COLOR_IDX_PRIMARY_LIGHT];
		}

		if ((pWnd->GetDlgCtrlID() == IDC_STT_FW_MCU_M1_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_MCU_M2_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_MCU_M3_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_MCU_M4_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_MCU_M5_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_MCU_M6_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_MCU_M7_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_MCU_M8_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_MCU_M9_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_MCU_M10_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_MCU_GRPCTRK_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_FPGA_M_M1_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_FPGA_M_M2_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_FPGA_M_M3_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_FPGA_M_M4_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_FPGA_M_M5_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_FPGA_M_M6_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_FPGA_M_M7_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_FPGA_M_M8_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_FPGA_M_M9_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_FPGA_M_M10_TIT)) {
			pDC->SetBkColor(COLOR_GRAY224);
			pDC->SetTextColor(COLOR_BLACK);
			return mBrush[COLOR_IDX_GRAY224];
		}

		if ((pWnd->GetDlgCtrlID() == IDC_STT_FW_VER_CH01)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_VER_CH02)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_VER_CH03)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_VER_CH04)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_VER_CH05)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_VER_CH06)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_VER_CH07)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_VER_CH08)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_VER_CH09)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_VER_CH10)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_VER_GRP_BOARD)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FPGA_MST_M1)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FPGA_MST_M2)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FPGA_MST_M3)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FPGA_MST_M4)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FPGA_MST_M5)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FPGA_MST_M6)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FPGA_MST_M7)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FPGA_MST_M8)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FPGA_MST_M9)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FPGA_MST_M10)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_FW_VER_TOWERLAMP_BOARD)) {
			pDC->SetBkColor(COLOR_WHITE);
			pDC->SetTextColor(COLOR_BLACK);
			return mBrush[COLOR_IDX_WHITE];
		}

		break;
	}
	return hbr;
}

BOOL CAutoFirmware::PreTranslateMessage(MSG* pMsg) {
	// Alt+F4 동작하지 않도록 한다.
	if (pMsg->message == WM_SYSKEYDOWN && pMsg->wParam == VK_F4) {
		if (::GetKeyState(VK_MENU) < 0)	return TRUE;
	}

	// 일반 Key 동작에 대한 Event
	if (pMsg->message == WM_KEYDOWN) {
		switch (pMsg->wParam) {
			//			case VK_ESCAPE:		return 1;
		case VK_RETURN:		return 1;
		case VK_SPACE:		return 1;
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CAutoFirmware::Lf_initBtnIcon() {
	m_btnFwMain.LoadBitmaps(IDB_BIT_CANCEL, IDB_BIT_CANCEL_F, IDB_BIT_CANCEL, IDB_BIT_CANCEL);
	m_btnFwMain.SizeToContent();
}

void CAutoFirmware::OnBnClickedBtnFwMain() {
	CDialog::OnOK();
}

void CAutoFirmware::OnBnClickedBtnFwFileload() {
	Lf_loadFirmwareFile();
}

void CAutoFirmware::OnBnClickedBtnFwStart() {
	if (Lf_checkGroupSelect() == FALSE)
		return;

	if (m_sttFwFileName.GetWindowTextLength() == 0) {
		AfxMessageBox(_T("Firmware file not found."), MB_ICONERROR);
		return;
	}

	// Disable Button
	Lf_disableButton();

	// Firmware Download START
	if (m_nSelGroup == GROUP_ALL) {
		for (int grp = GROUP_A; grp < MAX_GROUP; grp++) {
			CString sdata;
			sdata.Format(_T("'GROUP-%c' Firmware Download Start"), (grp + 'A'));
			m_pApp->Gf_writeMLog(_T("[Firmware]"), sdata);

			if (Lf_firmwareDownloadStart(grp) == FALSE) {
				CMessageQuestion msg_dlg;
				msg_dlg.m_strQMessage = _T("Next Group Firmware Download Continue ?");
				msg_dlg.m_strLButton = _T("Continue");
				msg_dlg.m_strRButton = _T("Stop");
				if (msg_dlg.DoModal() == IDCANCEL) {
					break;
				}
			}
		}
	} else {
		CString sdata;
		sdata.Format(_T("'GROUP-%c' Firmware Download Start"), (m_nSelGroup + 'A'));
		m_pApp->Gf_writeMLog(_T("[Firmware]"), sdata);

		Lf_firmwareDownloadStart(m_nSelGroup);
	}

	// Firmware Download 완료 후 Board 안정화시간 1Sec Delay.
	delayMs(1000);

	// Enable Button
	Lf_enableButton();

	CString sdata;
	sdata.Format(_T("Firmware Download Complete"));
	GetDlgItem(IDC_STT_FW_STATUS)->SetWindowText(sdata);
}

void CAutoFirmware::OnBnClickedBtnFwReadversion() {
	if (Lf_checkGroupSelect() == FALSE)
		return;

	Lf_readFirmwareVersion();
}

void CAutoFirmware::OnBnClickedChkFwGroupall() {
	m_nSelGroup = GROUP_ALL;
	Lf_setCheckFwGroup(m_nSelGroup);
}

void CAutoFirmware::OnBnClickedChkFwGroupa() {
	m_nSelGroup = GROUP_A;
	Lf_setCheckFwGroup(m_nSelGroup);
}

void CAutoFirmware::OnBnClickedChkFwGroupb() {
	m_nSelGroup = GROUP_B;
	Lf_setCheckFwGroup(m_nSelGroup);
}

void CAutoFirmware::OnBnClickedChkFwGroupc() {
	m_nSelGroup = GROUP_C;
	Lf_setCheckFwGroup(m_nSelGroup);
}

void CAutoFirmware::OnBnClickedChkFwGroupd() {
	m_nSelGroup = GROUP_D;
	Lf_setCheckFwGroup(m_nSelGroup);
}

void CAutoFirmware::OnBnClickedChkFwGroupe() {
	m_nSelGroup = GROUP_E;
	Lf_setCheckFwGroup(m_nSelGroup);
}

void CAutoFirmware::OnBnClickedChkFwGroupf() {
	m_nSelGroup = GROUP_F;
	Lf_setCheckFwGroup(m_nSelGroup);
}


//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
void CAutoFirmware::Lf_initLocalValue() {
	SetWindowTheme(GetDlgItem(IDC_CHK_FW_GROUPALL)->GetSafeHwnd(), L"", L"");
	SetWindowTheme(GetDlgItem(IDC_CHK_FW_GROUPA)->GetSafeHwnd(), L"", L"");
	SetWindowTheme(GetDlgItem(IDC_CHK_FW_GROUPB)->GetSafeHwnd(), L"", L"");
	SetWindowTheme(GetDlgItem(IDC_CHK_FW_GROUPC)->GetSafeHwnd(), L"", L"");
	SetWindowTheme(GetDlgItem(IDC_CHK_FW_GROUPD)->GetSafeHwnd(), L"", L"");
	SetWindowTheme(GetDlgItem(IDC_CHK_FW_GROUPE)->GetSafeHwnd(), L"", L"");
	SetWindowTheme(GetDlgItem(IDC_CHK_FW_GROUPF)->GetSafeHwnd(), L"", L"");

	m_pApp->m_nDownloadReadyAckCount = 0;							//Firmware Download ACK Receive Count 초기화.	

	m_nFirmwareDataLen = 0;							//Firmware File Length 초기화
	m_pFirmwareData = new BYTE[MAX_FILE_SIZE];		//Firmware File Buff Memory 1M 할당.
	memset(m_pFirmwareData, NULL, MAX_FILE_SIZE);					//Buff Memory 초기화

	for (int maCh = 0; maCh < MAX_MAIN; maCh++) {	// memory 충돌을 피하기 위하여 memset()대신 for문으로 초기화 한다.
		m_pStaticVer[maCh] = NULL;
		m_psttFpgaMst[maCh] = NULL;
	}

	int i = 0;
	m_pStaticVer[i++] = (CStatic*)GetDlgItem(IDC_STT_FW_VER_CH01);
	m_pStaticVer[i++] = (CStatic*)GetDlgItem(IDC_STT_FW_VER_CH02);
	m_pStaticVer[i++] = (CStatic*)GetDlgItem(IDC_STT_FW_VER_CH03);
	m_pStaticVer[i++] = (CStatic*)GetDlgItem(IDC_STT_FW_VER_CH04);
	m_pStaticVer[i++] = (CStatic*)GetDlgItem(IDC_STT_FW_VER_CH05);
	m_pStaticVer[i++] = (CStatic*)GetDlgItem(IDC_STT_FW_VER_CH06);
	m_pStaticVer[i++] = (CStatic*)GetDlgItem(IDC_STT_FW_VER_CH07);
	m_pStaticVer[i++] = (CStatic*)GetDlgItem(IDC_STT_FW_VER_CH08);
	m_pStaticVer[i++] = (CStatic*)GetDlgItem(IDC_STT_FW_VER_CH09);
	m_pStaticVer[i++] = (CStatic*)GetDlgItem(IDC_STT_FW_VER_CH10);

	i = 0;
	m_psttFpgaMst[i++] = (CStatic*)GetDlgItem(IDC_STT_FPGA_MST_M1);
	m_psttFpgaMst[i++] = (CStatic*)GetDlgItem(IDC_STT_FPGA_MST_M2);
	m_psttFpgaMst[i++] = (CStatic*)GetDlgItem(IDC_STT_FPGA_MST_M3);
	m_psttFpgaMst[i++] = (CStatic*)GetDlgItem(IDC_STT_FPGA_MST_M4);
	m_psttFpgaMst[i++] = (CStatic*)GetDlgItem(IDC_STT_FPGA_MST_M5);
	m_psttFpgaMst[i++] = (CStatic*)GetDlgItem(IDC_STT_FPGA_MST_M6);
	m_psttFpgaMst[i++] = (CStatic*)GetDlgItem(IDC_STT_FPGA_MST_M7);
	m_psttFpgaMst[i++] = (CStatic*)GetDlgItem(IDC_STT_FPGA_MST_M8);
	m_psttFpgaMst[i++] = (CStatic*)GetDlgItem(IDC_STT_FPGA_MST_M9);
	m_psttFpgaMst[i++] = (CStatic*)GetDlgItem(IDC_STT_FPGA_MST_M10);

	m_cboTargetSel.SetCurSel(0);
}

void CAutoFirmware::Lf_initFontset() {
	mFont[0].CreateFont(150, 70, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[1].CreateFont(44, 20, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	m_sttFwTitle.SetFont(&mFont[1]);

	mFont[2].CreateFont(24, 10, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	m_sttFwPercent.SetFont(&mFont[2]);
	m_chkFwGroupALL.SetFont(&mFont[2]);
	m_chkFwGroupA.SetFont(&mFont[2]);
	m_chkFwGroupB.SetFont(&mFont[2]);
	m_chkFwGroupC.SetFont(&mFont[2]);
	m_chkFwGroupD.SetFont(&mFont[2]);
	m_chkFwGroupE.SetFont(&mFont[2]);
	m_chkFwGroupF.SetFont(&mFont[2]);
	GetDlgItem(IDC_CBO_TARGET_SELECT)->SetFont(&mFont[2]);

	mFont[3].CreateFont(24, 10, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	m_btnFwFileLoad.SetFont(&mFont[3]);
	m_sttFwFileName.SetFont(&mFont[3]);
	m_btnFwStart.SetFont(&mFont[3]);
	m_btnFwReadVersion.SetFont(&mFont[3]);
	m_sttFwStatus.SetFont(&mFont[3]);

	mFont[4].CreateFont(19, 8, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	m_sttFwGROperation.SetFont(&mFont[4]);
	m_sttFwFWOperation.SetFont(&mFont[4]);
	m_sttFwVersionInfo.SetFont(&mFont[4]);

	mFont[5].CreateFont(15, 6, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	for (int maCh = 0; maCh < MAX_MAIN; maCh++) {
		m_pStaticVer[maCh]->SetFont(&mFont[5]);
		m_psttFpgaMst[maCh]->SetFont(&mFont[5]);
	}
	GetDlgItem(IDC_STT_FW_CH01)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_CH02)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_CH03)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_CH04)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_CH05)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_CH06)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_CH07)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_CH08)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_CH09)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_CH10)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_FPGA_M_M1_TIT)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_FPGA_M_M2_TIT)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_FPGA_M_M3_TIT)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_FPGA_M_M4_TIT)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_FPGA_M_M5_TIT)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_FPGA_M_M6_TIT)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_FPGA_M_M7_TIT)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_FPGA_M_M8_TIT)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_FPGA_M_M9_TIT)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_FPGA_M_M10_TIT)->SetFont(&mFont[5]);

	GetDlgItem(IDC_STT_GROUP_CTRL_BOARD)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_TOWERLAMP)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_VER_GRP_BOARD)->SetFont(&mFont[5]);
	GetDlgItem(IDC_STT_FW_VER_TOWERLAMP_BOARD)->SetFont(&mFont[5]);
}

void CAutoFirmware::Lf_initColorBrush() {
	// 각 Control의 COLOR 설정을 위한 Brush를 Setting 한다.
	mBrush[COLOR_IDX_BLACK].CreateSolidBrush(COLOR_BLACK);
	mBrush[COLOR_IDX_WHITE].CreateSolidBrush(COLOR_WHITE);
	mBrush[COLOR_IDX_RED].CreateSolidBrush(COLOR_RED);
	mBrush[COLOR_IDX_GREEN].CreateSolidBrush(COLOR_GREEN);
	mBrush[COLOR_IDX_BLUE].CreateSolidBrush(COLOR_BLUE);
	mBrush[COLOR_IDX_SEABLUE].CreateSolidBrush(COLOR_SEABLUE);
	mBrush[COLOR_IDX_ORANGE].CreateSolidBrush(COLOR_ORANGE);
	mBrush[COLOR_IDX_VERDANT].CreateSolidBrush(COLOR_VERDANT);
	mBrush[COLOR_IDX_JADEGREEN].CreateSolidBrush(COLOR_JADEGREEN);
	mBrush[COLOR_IDX_JADEBLUE].CreateSolidBrush(COLOR_JADEBLUE);
	mBrush[COLOR_IDX_JADERED].CreateSolidBrush(COLOR_JADERED);
	mBrush[COLOR_IDX_LIGHT_RED].CreateSolidBrush(COLOR_LIGHT_RED);
	mBrush[COLOR_IDX_LIGHT_GREEN].CreateSolidBrush(COLOR_LIGHT_GREEN);
	mBrush[COLOR_IDX_LIGHT_BLUE].CreateSolidBrush(COLOR_LIGHT_BLUE);
	mBrush[COLOR_IDX_LIGHT_ORANGE].CreateSolidBrush(COLOR_LIGHT_ORANGE);
	mBrush[COLOR_IDX_LIGHT_YELLOW].CreateSolidBrush(COLOR_LIGHT_YELLOW);
	mBrush[COLOR_IDX_DARK_RED].CreateSolidBrush(COLOR_DARK_RED);
	mBrush[COLOR_IDX_DARK_ORANGE].CreateSolidBrush(COLOR_DARK_ORANGE);
	mBrush[COLOR_IDX_GRAY128].CreateSolidBrush(COLOR_GRAY128);
	mBrush[COLOR_IDX_GRAY224].CreateSolidBrush(COLOR_GRAY224);
	mBrush[COLOR_IDX_BLUISH].CreateSolidBrush(COLOR_BLUISH);
	mBrush[COLOR_IDX_N_BLUE].CreateSolidBrush(COLOR_N_BLUE);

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

void CAutoFirmware::Lf_disableButton() {
	GetDlgItem(IDC_BTN_FW_MAIN)->EnableWindow(FALSE);
	GetDlgItem(IDC_BTN_FW_FILELOAD)->EnableWindow(FALSE);
	GetDlgItem(IDC_BTN_FW_START)->EnableWindow(FALSE);
	GetDlgItem(IDC_BTN_FW_READVERSION)->EnableWindow(FALSE);

	GetDlgItem(IDC_CHK_FW_GROUPALL)->EnableWindow(FALSE);
	GetDlgItem(IDC_CHK_FW_GROUPA)->EnableWindow(FALSE);
	GetDlgItem(IDC_CHK_FW_GROUPB)->EnableWindow(FALSE);
	GetDlgItem(IDC_CHK_FW_GROUPC)->EnableWindow(FALSE);
	GetDlgItem(IDC_CHK_FW_GROUPD)->EnableWindow(FALSE);
	GetDlgItem(IDC_CHK_FW_GROUPE)->EnableWindow(FALSE);
	GetDlgItem(IDC_CHK_FW_GROUPF)->EnableWindow(FALSE);
}

void CAutoFirmware::Lf_enableButton() {
	GetDlgItem(IDC_BTN_FW_MAIN)->EnableWindow(TRUE);
	GetDlgItem(IDC_BTN_FW_FILELOAD)->EnableWindow(TRUE);
	GetDlgItem(IDC_BTN_FW_START)->EnableWindow(TRUE);
	if (m_chkFwGroupALL.GetCheck() == FALSE) {
		GetDlgItem(IDC_BTN_FW_READVERSION)->EnableWindow(TRUE);
	}

	GetDlgItem(IDC_CHK_FW_GROUPALL)->EnableWindow(TRUE);
	GetDlgItem(IDC_CHK_FW_GROUPA)->EnableWindow(TRUE);
	GetDlgItem(IDC_CHK_FW_GROUPB)->EnableWindow(TRUE);
	GetDlgItem(IDC_CHK_FW_GROUPC)->EnableWindow(TRUE);
	GetDlgItem(IDC_CHK_FW_GROUPD)->EnableWindow(TRUE);
	GetDlgItem(IDC_CHK_FW_GROUPE)->EnableWindow(TRUE);
	GetDlgItem(IDC_CHK_FW_GROUPF)->EnableWindow(TRUE);
}


void CAutoFirmware::Lf_clearVersionStatus() {
	for (int ch = 0; ch < MAX_MAIN; ch++) {
		if (m_pStaticVer[ch] != NULL)	m_pStaticVer[ch]->SetWindowText(_T(""));
		if (m_psttFpgaMst[ch] != NULL)	m_psttFpgaMst[ch]->SetWindowText(_T(""));
	}

	GetDlgItem(IDC_STT_FW_VER_GRP_BOARD)->SetWindowText(_T(""));
}

BOOL CAutoFirmware::Lf_checkGroupSelect() {
	if ((m_chkFwGroupALL.GetCheck() == 0) && (m_chkFwGroupA.GetCheck() == 0) && (m_chkFwGroupB.GetCheck() == 0)
		&& (m_chkFwGroupC.GetCheck() == 0) && (m_chkFwGroupD.GetCheck() == 0) && (m_chkFwGroupE.GetCheck() == 0) && (m_chkFwGroupF.GetCheck() == 0)
		) {
		CMessageError err_dlg;
		err_dlg.m_strEMessage = _T("Have not selected group. Select a group.");
		err_dlg.DoModal();
		return FALSE;
	}

	return TRUE;
}

void CAutoFirmware::Lf_setCheckFwGroup(int group) {
	m_chkFwGroupALL.SetCheck(FALSE);
	m_chkFwGroupA.SetCheck(FALSE);
	m_chkFwGroupB.SetCheck(FALSE);
	m_chkFwGroupC.SetCheck(FALSE);
	m_chkFwGroupD.SetCheck(FALSE);
	m_chkFwGroupE.SetCheck(FALSE);
	m_chkFwGroupF.SetCheck(FALSE);

	if (group == GROUP_ALL)		m_chkFwGroupALL.SetCheck(TRUE);
	if (group == GROUP_A)		m_chkFwGroupA.SetCheck(TRUE);
	if (group == GROUP_B)		m_chkFwGroupB.SetCheck(TRUE);
	if (group == GROUP_C)		m_chkFwGroupC.SetCheck(TRUE);
	if (group == GROUP_D)		m_chkFwGroupD.SetCheck(TRUE);
	if (group == GROUP_E)		m_chkFwGroupE.SetCheck(TRUE);
	if (group == GROUP_F)		m_chkFwGroupF.SetCheck(TRUE);

	if (group == GROUP_ALL)		m_btnFwReadVersion.EnableWindow(FALSE);
	else						m_btnFwReadVersion.EnableWindow(TRUE);


	Lf_clearVersionStatus();
}

void CAutoFirmware::Lf_loadFirmwareFile() {
	CString m_sFirmwarePath;
	CString sfilename = _T("");
	TCHAR szFilePath[1024] = { 0, };

	GetCurrentDirectory(sizeof(szFilePath), szFilePath);
	if (m_cboTargetSel.GetCurSel() == 0)	sfilename.Format(_T("Intel Hex File(App_DRAutoAgingMain*.Hex;*.a90)|App_DRAutoAgingMain*.HEX;*.a9|All File(*.*)|*.*|"));
	else								sfilename.Format(_T("Intel Hex File(App_DRAutoAgingMultiAdaptor*.Hex;*.a90)|App_DRAutoAgingMultiAdaptor*.HEX;*.a9|All File(*.*)|*.*|"));

	CFileDialog m_ldFile(TRUE, _T("hex|*"), NULL, OFN_READONLY, sfilename);


	if (m_ldFile.DoModal() == IDOK) {
		SetCurrentDirectory(szFilePath);

		m_sFirmwarePath = m_ldFile.GetPathName();

		m_sttFwFileName.SetWindowText(m_sFirmwarePath);
		Lf_readFirmwareFile(m_sFirmwarePath);

		UpdateData(FALSE);

		CString sdata;
		sdata.Format(_T("Load File - %s"), m_sFirmwarePath);
		m_pApp->Gf_writeMLog(_T("[Firmware File]"), sdata);
	}
}

void CAutoFirmware::Lf_readFirmwareFile(CString strFilePath) {
	CStdioFile* pFile;
	pFile = new CStdioFile();

	// File을 Open한다.
	if (pFile->Open(strFilePath, CStdioFile::modeRead | CStdioFile::typeText) == NULL) {
		AfxMessageBox(_T("File Open Fail !!!"), MB_OK | MB_ICONERROR);
		delete pFile;
		return;
	}

	// Firmware Data를 저장할 Buff를 초기화 한다.
	m_nFirmwareDataLen = 0;								//Firmware File Length 초기화
	ZeroMemory(m_pFirmwareData, MAX_FILE_SIZE);				//Firmware Buff Memory 초기화

	// Line이 Null일때까지 읽는다.
	CString lineString;
	CString recStart, recData;
	int recLength, recOffset, recType, recChksum;
	while (pFile->ReadString(lineString) == TRUE) {
		recStart = lineString.Left(1);
		recChksum = _tcstol(lineString.Right(2), NULL, 16);

		// 레코드의 시작문자(:)를 확인한다.
		if (recStart == ":") {
			recLength = _tcstol(lineString.Mid(1, 2), NULL, 16);
			recOffset = _tcstol(lineString.Mid(3, 4), NULL, 16);
			recType = _tcstol(lineString.Mid(7, 2), NULL, 16);
			recData = lineString.Mid(9, (recLength * 2));

			//00 - Data record 
			//01 - End of file record 
			//02 - Extended segment address record 
			//03 - Start segment address record 
			//04 - Extended linear address record 
			//05 - Start linear address record 
			if (recType == 0x01) {	// 파일의 끝이므로 종료.
				break;
			} else if ((recType == 0x02) || (recType == 0x04)) {	// Address Record는 Data에 포함하지 않는다.
			} else {	// Data Record를 Parsing한다.
				Lf_parseDataRecord(recData, &m_pFirmwareData[m_nFirmwareDataLen]);
				m_nFirmwareDataLen += recLength;
			}
		} else {
			AfxMessageBox(_T("Not the Intel hex file type."), MB_OK | MB_ICONERROR);
			// Data Buff Memory를 초기화 한다.
			ZeroMemory(m_pFirmwareData, MAX_FILE_SIZE);
			// Data Length를 초기화 한다.
			m_nFirmwareDataLen = 0;
		}
	}

	/*BYTE* pBytes = m_pFirmwareData;
	CString byteString;
	CString resultString;

	for (int i = 0; i < m_nFirmwareDataLen; i++) {
		byteString.Format(L"%02x", *(pBytes + i));
		byteString += "\r\n";
		resultString += byteString;
	}

	OutputDebugString(resultString);*/

	// File을 닫는다.
	pFile->Close();
	delete pFile;
}

void CAutoFirmware::Lf_parseDataRecord(CString strRecord, BYTE* pData) {
	int nLen = 0;
	int point = 0;

	nLen = strRecord.GetLength() / 2;
	for (int i = 0; i < nLen; i++) {
		*pData = (BYTE)_tcstol(strRecord.Mid(point, 2), NULL, 16);

		point += 2;
		pData++;
	}
}

void CAutoFirmware::Lf_readyInitialize() {
	m_pApp->m_nDownloadReadyAckCount = 0;				//Firmware Download ACK Receive Count 초기화.
	m_bAckReceived = FALSE;
	m_nAckCommand = 0x00;
}

BOOL CAutoFirmware::Lf_firmwareDownloadStart(int group) {
	CMessageError err_dlg;
	CString sdata;

	sdata.Format(_T("GROUP-%c  Firmware Downloading ..."), group + 'A');
	GetDlgItem(IDC_STT_FW_STATUS)->SetWindowText(sdata);

	// Progress 초기화
	m_progFwProgress.SetPos(0);
	m_sttFwPercent.SetWindowText(_T("(0%)"));

	// Channel Version Display 초기화
	Lf_clearVersionStatus();

	// Step1. Download Ready Check
	if (Lf_checkDownloadReady1(group) == FALSE) {
		err_dlg.m_strEMessage.Format(_T("xxx  [GROUP-%c] Firmware Download Fail - Ready Check  xxx"), (group + 'A'));
		err_dlg.DoModal();
		goto ERR_EXCEPT;
	}

	// Step2. Download Ready Delay
	delayMs(2000);

	// Step3. Download Sequence Set
	m_pApp->m_nDownloadReadyAckCount = 0;
	Lf_checkDownloadReady2(group);

	// Step4. Download Start - Send Raw Data
	delayMs(300);
	if (Lf_sendFirmwareFile(group) == FALSE) {
		err_dlg.m_strEMessage.Format(_T("xxx  [GROUP-%c] Firmware Download Fail - Data Download  xxx"), (group + 'A'));
		err_dlg.DoModal();
		goto ERR_EXCEPT;
	}

	// Step5. Download Complete Check
	delayMs(100);
	if (Lf_sendDownloadComplete(group) == FALSE) {
		err_dlg.m_strEMessage.Format(_T("xxx  [GROUP-%c] Firmware Download Fail - Complete Check  xxx"), (group + 'A'));
		err_dlg.DoModal();
		goto ERR_EXCEPT;
	}

	// Step6. Download Initialize & Ready
	Lf_readyInitialize();

	m_sttFwPercent.SetWindowText(_T("(100%)"));
	m_progFwProgress.SetPos(100);
	return TRUE;

ERR_EXCEPT:
	// Error Exception. Initialize.
	Lf_readyInitialize();
	return FALSE;
}

BOOL CAutoFirmware::Lf_checkDownloadReady1(int group) {
	CString ipaddr = _T("");

	ipaddr.Format(_T("192.168.10.%d"), (GRP_BOARD_IP + group));

	ULONGLONG sTick = ::GetTickCount64();
	while (true) {
		m_pApp->m_nDownloadCountUp = TRUE;

		if (m_cboTargetSel.GetCurSel() == 0) {
			m_pApp->udp_sendPacketUDPGroup(group, TARGET_CTRL, 0, CMD_GOTOBOOT_DSECTION, 0, NULL, NACK);
			delayMs(100);
		} else if (m_cboTargetSel.GetCurSel() == 2) {
			//Tower Lamp
			m_pApp->udp_sendPacketUDP(TOWER_LAMP_IP, TARGET_GRP_CTRL, 0, CMD_GOTOBOOT_DSECTION, 0, NULL, NACK);
			delayMs(100);
		} else {
			m_pApp->udp_sendPacketUDP(ipaddr, TARGET_GRP_CTRL, 0, CMD_GOTOBOOT_DSECTION, 0, NULL, NACK);
			delayMs(100);
		}

		if (m_pApp->m_nDownloadReadyAckCount > 10) {
			return TRUE;
		}

		ULONGLONG eTick = ::GetTickCount64();
		if ((eTick - sTick) > 10000)
			break;

		ProcessMessage();
	}

	return FALSE;
	//return TRUE;
}

BOOL CAutoFirmware::Lf_checkDownloadReady2(int group) {
	// Boot 영역에서 Download Sequence로 진입하기 위한 Ready Command이다.
	ULONGLONG sTick, eTick;
	CString ipaddr = _T("");

	ipaddr.Format(_T("192.168.10.%d"), (GRP_BOARD_IP + group));

	sTick = ::GetTickCount64();
	while (true) {
		m_pApp->m_nDownloadCountUp = TRUE;
		if (m_cboTargetSel.GetCurSel() == 0) {
			m_pApp->udp_sendPacketUDPGroup(group, TARGET_CTRL, 0, CMD_GOTOBOOT_DSECTION, 0, NULL, NACK);
			delayMs(100);
		} else if (m_cboTargetSel.GetCurSel() == 2)//Tower Lamp
		{
			m_pApp->udp_sendPacketUDP(TOWER_LAMP_IP, TARGET_GRP_CTRL, 0, CMD_GOTOBOOT_DSECTION, 0, NULL, NACK);
			delayMs(100);
		} else {
			m_pApp->udp_sendPacketUDP(ipaddr, TARGET_GRP_CTRL, 0, CMD_GOTOBOOT_DSECTION, 0, NULL, NACK);
			delayMs(100);
		}

		if (m_pApp->m_nDownloadReadyAckCount > 5) {
			return TRUE;
		}

		eTick = ::GetTickCount64();
		if ((eTick - sTick) > 3000)
			break;

		ProcessMessage();
	}

	return FALSE;
	//return TRUE;
}

BOOL CAutoFirmware::Lf_sendFirmwareFile(int group) {
	BOOL bRet = FALSE;
	int startAddr = 0;
	int packetLen = 0;
	char szpacket[4096] = { 0, };
	int sendlen = 2048;
	CString ipaddr = _T("");
	BOOL bFirstTime = TRUE;

	ipaddr.Format(_T("192.168.10.%d"), (GRP_BOARD_IP + group));

	while (true) {
		sprintf_s(szpacket, "%05X", startAddr);

		// 2048 Byte 단위로 끊어서 Packet을 전송한다.
		// 남은 Data가 2048보다 작을 경우 남은 갯수 만큼만 전송한다.
		if ((startAddr + sendlen) <= m_nFirmwareDataLen) {
			packetLen = 5 + sendlen;
			memcpy(&szpacket[5], (char*)&m_pFirmwareData[startAddr], sendlen);

			if (m_cboTargetSel.GetCurSel() == 0) {
				bRet = m_pApp->udp_sendPacketUDPGroup(group, TARGET_CTRL, 0, CMD_BOOTCODE_DOWNLOAD, packetLen, szpacket);
			} else if (m_cboTargetSel.GetCurSel() == 2) {
				bRet = m_pApp->udp_sendPacketUDP(TOWER_LAMP_IP, TARGET_GRP_CTRL, 0, CMD_BOOTCODE_DOWNLOAD, packetLen, szpacket);
			} else {
				bRet = m_pApp->udp_sendPacketUDP(ipaddr, TARGET_GRP_CTRL, 0, CMD_BOOTCODE_DOWNLOAD, packetLen, szpacket);
			}

			if (bRet == FALSE)
				return FALSE;
		} else {
			packetLen = 5 + (m_nFirmwareDataLen - startAddr);
			memcpy(&szpacket[5], (char*)&m_pFirmwareData[startAddr], (m_nFirmwareDataLen - startAddr));

			if (m_cboTargetSel.GetCurSel() == 0) {
				m_pApp->udp_sendPacketUDPGroup(group, TARGET_CTRL, 0, CMD_BOOTCODE_DOWNLOAD, packetLen, szpacket);
			} else if (m_cboTargetSel.GetCurSel() == 2) {
				m_pApp->udp_sendPacketUDP(TOWER_LAMP_IP, TARGET_GRP_CTRL, 0, CMD_BOOTCODE_DOWNLOAD, packetLen, szpacket);
			} else {
				m_pApp->udp_sendPacketUDP(ipaddr, TARGET_GRP_CTRL, 0, CMD_BOOTCODE_DOWNLOAD, packetLen, szpacket);
			}

			break;
		}

		ZeroMemory(szpacket, sizeof(szpacket));
		startAddr += sendlen;

		int nPos;
		nPos = (startAddr * 100) / m_nFirmwareDataLen;
		m_progFwProgress.SetPos(nPos);

		CString sPer;
		sPer.Format(_T("(%d%%)"), nPos);
		m_sttFwPercent.SetWindowText(sPer);

		ProcessMessage();

		if (bFirstTime == TRUE) {
			bFirstTime = FALSE;
			delayMs(1000);
		} else {
			delayMs(100);
		}
	}

	return TRUE;
}

BOOL CAutoFirmware::Lf_sendDownloadComplete(int group) {
	CString ipaddr = _T("");

	ipaddr.Format(_T("192.168.10.%d"), (GRP_BOARD_IP + group));

	if (m_cboTargetSel.GetCurSel() == 0)		return m_pApp->udp_sendPacketUDPGroup(group, TARGET_CTRL, 0, CMD_BOOTCODE_COMPLETE, 0, NULL);
	else if (m_cboTargetSel.GetCurSel() == 2)	return m_pApp->udp_sendPacketUDP(TOWER_LAMP_IP, TARGET_GRP_CTRL, 0, CMD_BOOTCODE_COMPLETE, 0, NULL);
	else									return m_pApp->udp_sendPacketUDP(ipaddr, TARGET_GRP_CTRL, 0, CMD_BOOTCODE_COMPLETE, 0, NULL);
}

void CAutoFirmware::Lf_readFirmwareVersion() {
	CString ipaddr = _T("");
	CString sdata;

	ipaddr.Format(_T("192.168.10.%d"), (GRP_BOARD_IP + m_nSelGroup));

	Lf_clearVersionStatus();

	// Firmware Version을 초기화 시킨다.
	for (int i = 0; i < MAX_MAIN; i++) {
		lpWorkInfo->m_sMainFWVersion[i].Empty();
		lpWorkInfo->m_sFpgaMstVersion[i].Empty();
	}

	GetDlgItem(IDC_STT_FW_VER_TOWERLAMP_BOARD)->SetWindowText(_T(""));
	GetDlgItem(IDC_STT_FW_VER_GRP_BOARD)->SetWindowText(_T(""));

	// Firmware Version을 Read한다.
	if (m_cboTargetSel.GetCurSel() == 0)
		m_pApp->udp_sendPacketUDPGroup(m_nSelGroup, TARGET_CTRL, 0, CMD_GET_FW_VERSION, 0, NULL);
	else if (m_cboTargetSel.GetCurSel() == 2)
		m_pApp->udp_sendPacketUDP(TOWER_LAMP_IP, TARGET_GRP_CTRL, 0, CMD_GET_FW_VERSION, 0, NULL);
	else
		m_pApp->udp_sendPacketUDP(ipaddr, TARGET_GRP_CTRL, 0, CMD_GET_FW_VERSION, 0, NULL);

	delayMs(100);

	// Firmware Version을 UI에 Update한다.
	if (m_cboTargetSel.GetCurSel() == 0) {
		for (int ma = 0; ma < MAX_MAIN; ma++) {
			if (m_pStaticVer[ma] != NULL)		m_pStaticVer[ma]->SetWindowText(lpWorkInfo->m_sMainFWVersion[ma]);
			if (m_psttFpgaMst[ma] != NULL)		m_psttFpgaMst[ma]->SetWindowText(lpWorkInfo->m_sFpgaMstVersion[ma]);

			sdata.Format(_T("MCU Ver,  CH%d - %s / FPGA - %s "), (ma + 1), lpWorkInfo->m_sMainFWVersion[ma], lpWorkInfo->m_sFpgaMstVersion[ma]);
			m_pApp->Gf_writeMLog(_T("[Firmware]"), sdata);
		}
	} else if (m_cboTargetSel.GetCurSel() == 2) {
		GetDlgItem(IDC_STT_FW_VER_TOWERLAMP_BOARD)->SetWindowText(lpWorkInfo->m_sMainFWVersion[m_nSelGroup]);

		sdata.Format(_T("Group-%c Tower Lamp  MCU Ver - %s "), (m_nSelGroup + 'A'), lpWorkInfo->m_sMainFWVersion[m_nSelGroup]);
		m_pApp->Gf_writeMLog(_T("[Firmware]"), sdata);
	} else {
		GetDlgItem(IDC_STT_FW_VER_GRP_BOARD)->SetWindowText(lpWorkInfo->m_sMainFWVersion[m_nSelGroup]);

		sdata.Format(_T("Group-%c Control  MCU Ver - %s "), (m_nSelGroup + 'A'), lpWorkInfo->m_sMainFWVersion[m_nSelGroup]);
		m_pApp->Gf_writeMLog(_T("[Firmware]"), sdata);
	}

}

void CAutoFirmware::OnPaint() {
	CPaintDC dc(this); // device context for painting
	CRect rect, rect_ori;
	GetClientRect(&rect);
	rect_ori = rect;
	rect.bottom = 100;
	dc.FillSolidRect(rect, COLOR_PRIMARY_DARK);

	rect.top = rect.bottom;
	rect.bottom += 5;
	dc.FillSolidRect(rect, COLOR_WHITE);
}
