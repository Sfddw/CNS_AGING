// Password.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "MessageError.h"

#include "Password.h"


// CPassword 대화 상자입니다.

IMPLEMENT_DYNAMIC(CPassword, CDialog)

CPassword::CPassword(CWnd* pParent /*=NULL*/)
	: CDialog(CPassword::IDD, pParent) {
	m_nPwMode = 0;
}

CPassword::~CPassword() {}

void CPassword::DoDataExchange(CDataExchange* pDX) {
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDT_PAS_PASSWORD, m_edtPasPassword);
	DDX_Control(pDX, IDC_BTN_PAS_CONFIRM, m_btnPasConfirm);
	DDX_Control(pDX, IDC_BTN_PAS_CLOSE, m_btnPasClose);
	DDX_Control(pDX, IDC_STT_PAS_TITLE, m_sttPasTitle);
}


BEGIN_MESSAGE_MAP(CPassword, CDialog)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_PAS_CONFIRM, &CPassword::OnBnClickedBtnPasConfirm)
	ON_BN_CLICKED(IDC_BTN_PAS_CLOSE, &CPassword::OnBnClickedBtnPasClose)
END_MESSAGE_MAP()


// CPassword 메시지 처리기입니다.

BOOL CPassword::OnInitDialog() {
	CDialog::OnInitDialog();

	m_pApp->Gf_writeMLog("[Password]", "Dialog Open");

	InitLocalValue();
	InitFontset();
	InitColorBrush();
	InitButtonIcon();
	InitDesignMenu();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CPassword::OnDestroy() {
	CDialog::OnDestroy();


	for (int i = 0; i < COLOR_IDX_MAX; i++)		mBrush[i].DeleteObject();
	for (int i = 0; i < FONT_IDX_MAX; i++)		mFont[i].DeleteObject();
}

HBRUSH CPassword::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	switch (nCtlColor) {
	case CTLCOLOR_MSGBOX:
		break;
	case CTLCOLOR_EDIT:
		if (pWnd->GetDlgCtrlID() == IDC_EDT_PAS_PASSWORD) {
			pDC->SetBkColor(COLOR_JADEGREEN);
			pDC->SetTextColor(COLOR_BLACK);
			return mBrush[COLOR_IDX_JADEGREEN];
		}
		break;
	case CTLCOLOR_LISTBOX:
		break;
	case CTLCOLOR_SCROLLBAR:
		break;
	case CTLCOLOR_BTN:
		break;
	case CTLCOLOR_STATIC:		// Static, CheckBox control
		if (pWnd->GetDlgCtrlID() == IDC_STT_PAS_TITLE) {
			pDC->SetTextColor(COLOR_BLUISH);
		}
		break;
	}
	return hbr;
}

BOOL CPassword::PreTranslateMessage(MSG* pMsg) {
	if (pMsg->message == WM_SYSKEYDOWN && pMsg->wParam == VK_F4) {
		if (::GetKeyState(VK_MENU) < 0)	return TRUE;
	}

	// 일반 Key 동작에 대한 Event
	if (pMsg->message == WM_KEYDOWN) {
		switch (pMsg->wParam) {
		case VK_RETURN:
			Lf_confirmPassword();
			return 1;
		case VK_SPACE:
			return 1;
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CPassword::OnBnClickedBtnPasConfirm() {

	Lf_confirmPassword();
}

void CPassword::OnBnClickedBtnPasClose() {

	CDialog::OnCancel();
}

//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
void CPassword::InitLocalValue() {

}

void CPassword::InitFontset() {
	mFont[0].CreateFont(150, 70, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[1].CreateFont(44, 20, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	m_edtPasPassword.SetFont(&mFont[1]);

	mFont[2].CreateFont(32, 14, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	m_sttPasTitle.SetFont(&mFont[2]);

	mFont[3].CreateFont(26, 12, 0, 0, FW_BOLD, TRUE, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	m_btnPasConfirm.SetFont(&mFont[3]);
	m_btnPasClose.SetFont(&mFont[3]);

	mFont[4].CreateFont(19, 8, 0, 0, FW_BOLD, TRUE, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[5].CreateFont(16, 7, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
}

void CPassword::InitColorBrush() {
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
	mBrush[COLOR_IDX_DARK_RED].CreateSolidBrush(COLOR_DARK_RED);
	mBrush[COLOR_IDX_DARK_ORANGE].CreateSolidBrush(COLOR_DARK_ORANGE);
	mBrush[COLOR_IDX_GRAY128].CreateSolidBrush(COLOR_GRAY128);
	mBrush[COLOR_IDX_GRAY224].CreateSolidBrush(COLOR_GRAY224);
	mBrush[COLOR_IDX_BLUISH].CreateSolidBrush(COLOR_BLUISH);
}


void CPassword::InitButtonIcon() {
	//	m_btnPasConfirm.SetIcon(AfxGetApp()->LoadIcon(IDI_ICON_CONFIRM));
	//	m_btnPasClose.SetIcon(AfxGetApp()->LoadIcon(IDI_ICON_CLOSE));
}

void CPassword::InitDesignMenu() {
	// 다이얼로그의 크기를 가져온다.
	CRect rect, rectCl;
	GetClientRect(rect);
}

void CPassword::Lf_confirmPassword() {
	CString password;
	m_edtPasPassword.GetWindowText(password);

	if (m_nPwMode == 0) {
		if (!password.Compare(_T("T"))) {
			CDialog::OnOK();
		} else {
			CMessageError err_dlg;
			err_dlg.m_strEMessage = _T("Password is wrong. Input again");
			err_dlg.DoModal();

			m_edtPasPassword.SetWindowText(_T(""));
			m_edtPasPassword.SetFocus();
		}
	} else {
		CString sPw = _T("");
		CTime time = CTime::GetCurrentTime();
		sPw.Format(_T("%02d%02d"), time.GetHour(), time.GetMinute());

		if (!password.Compare(sPw)) {
			CDialog::OnOK();
		} else {
			CMessageError err_dlg;
			err_dlg.m_strEMessage = _T("Password is wrong. Input again");
			err_dlg.DoModal();

			m_edtPasPassword.SetWindowText(_T(""));
			m_edtPasPassword.SetFocus();
		}
	}
}