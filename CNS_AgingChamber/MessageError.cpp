// MessageError.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "MessageError.h"


// CMessageError 대화 상자입니다.

IMPLEMENT_DYNAMIC(CMessageError, CDialog)

CMessageError::CMessageError(CWnd* pParent /*=NULL*/)
	: CDialog(CMessageError::IDD, pParent) {

}

CMessageError::~CMessageError() {}

void CMessageError::DoDataExchange(CDataExchange* pDX) {
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STT_ERR_MESSAGE, m_sttErrMessage);
	DDX_Control(pDX, IDC_BTN_ERR_CLOSE, m_btnErrClose);
}


BEGIN_MESSAGE_MAP(CMessageError, CDialog)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_ERR_CLOSE, &CMessageError::OnBnClickedBtnErrClose)
END_MESSAGE_MAP()


// CMessageError 메시지 처리기입니다.

BOOL CMessageError::OnInitDialog() {
	CDialog::OnInitDialog();

	m_pApp->Gf_writeMLog("[Error Message Event]", "Dialog Open");

	Lf_initLocalValue();
	Lf_initFontset();
	Lf_initColorBrush();
	Lf_initButtonIcon();

	SetTimer(1, 800, NULL);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CMessageError::OnDestroy() {
	CDialog::OnDestroy();


	for (int i = 0; i < COLOR_IDX_MAX; i++)		Brush[i].DeleteObject();
	for (int i = 0; i < FONT_IDX_MAX; i++)		mFont[i].DeleteObject();
}

HBRUSH CMessageError::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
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
		if (pWnd->GetDlgCtrlID() == IDC_STT_ERR_MESSAGE) {
			if (bToggle == TRUE) {
				pDC->SetBkColor(COLOR_RED);
				pDC->SetTextColor(COLOR_WHITE);
				return Brush[COLOR_IDX_RED];
			} else {
				pDC->SetBkColor(COLOR_BLACK);
				pDC->SetTextColor(COLOR_WHITE);
				return Brush[COLOR_IDX_BLACK];
			}
		}
		break;
	}
	return hbr;
}

void CMessageError::OnTimer(UINT_PTR nIDEvent) {
	if (nIDEvent == 1) {
		if (bToggle == TRUE)	bToggle = FALSE;
		else				bToggle = TRUE;

		m_sttErrMessage.Invalidate(FALSE);
	}
	CDialog::OnTimer(nIDEvent);
}

BOOL CMessageError::PreTranslateMessage(MSG* pMsg) {
	if (pMsg->message == WM_SYSKEYDOWN && pMsg->wParam == VK_F4) {
		if (::GetKeyState(VK_MENU) < 0)	return TRUE;
	}

	// 일반 Key 동작에 대한 Event
	if (pMsg->message == WM_KEYDOWN) {
		switch (pMsg->wParam) {
		case VK_ESCAPE:		return 1;
		case VK_RETURN:		return 1;
		case VK_SPACE:		return 1;
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CMessageError::OnBnClickedBtnErrClose() {

	m_pApp->Gf_writeMLog(_T("[Error Message Event]"), _T("Btn Close"));
	CDialog::OnCancel();
}

//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
void CMessageError::Lf_initLocalValue() {
	m_sttErrMessage.SetWindowText(m_strEMessage);

	m_pApp->Gf_writeMLog(_T("[Error Message Even]"), m_strEMessage);

	bToggle = TRUE;
}

void CMessageError::Lf_initFontset() {
	mFont[0].CreateFont(150, 70, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[1].CreateFont(60, 26, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[2].CreateFont(30, 13, 0, 0, FW_BOLD, TRUE, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	m_btnErrClose.SetFont(&mFont[2]);

	mFont[3].CreateFont(24, 11, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	m_sttErrMessage.SetFont(&mFont[3]);

	mFont[4].CreateFont(19, 8, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[5].CreateFont(16, 7, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
}

void CMessageError::Lf_initColorBrush() {
	// 각 Control의 COLOR 설정을 위한 Brush를 Setting 한다.
	Brush[COLOR_IDX_BLACK].CreateSolidBrush(COLOR_BLACK);
	Brush[COLOR_IDX_WHITE].CreateSolidBrush(COLOR_WHITE);
	Brush[COLOR_IDX_RED].CreateSolidBrush(COLOR_RED);
	Brush[COLOR_IDX_GREEN].CreateSolidBrush(COLOR_GREEN);
	Brush[COLOR_IDX_BLUE].CreateSolidBrush(COLOR_BLUE);
	Brush[COLOR_IDX_SEABLUE].CreateSolidBrush(COLOR_SEABLUE);
	Brush[COLOR_IDX_ORANGE].CreateSolidBrush(COLOR_ORANGE);
	Brush[COLOR_IDX_VERDANT].CreateSolidBrush(COLOR_VERDANT);
	Brush[COLOR_IDX_JADEGREEN].CreateSolidBrush(COLOR_JADEGREEN);
	Brush[COLOR_IDX_JADEBLUE].CreateSolidBrush(COLOR_JADEBLUE);
	Brush[COLOR_IDX_JADERED].CreateSolidBrush(COLOR_JADERED);
	Brush[COLOR_IDX_LIGHT_RED].CreateSolidBrush(COLOR_LIGHT_RED);
	Brush[COLOR_IDX_LIGHT_GREEN].CreateSolidBrush(COLOR_LIGHT_GREEN);
	Brush[COLOR_IDX_LIGHT_BLUE].CreateSolidBrush(COLOR_LIGHT_BLUE);
	Brush[COLOR_IDX_LIGHT_ORANGE].CreateSolidBrush(COLOR_LIGHT_ORANGE);
	Brush[COLOR_IDX_DARK_RED].CreateSolidBrush(COLOR_DARK_RED);
	Brush[COLOR_IDX_DARK_ORANGE].CreateSolidBrush(COLOR_DARK_ORANGE);
	Brush[COLOR_IDX_GRAY128].CreateSolidBrush(COLOR_GRAY128);
	Brush[COLOR_IDX_GRAY224].CreateSolidBrush(COLOR_GRAY224);
}


void CMessageError::Lf_initButtonIcon() {
	//	m_btnErrClose.SetIcon(AfxGetApp()->LoadIcon(IDI_ICON_CLOSE));
}
