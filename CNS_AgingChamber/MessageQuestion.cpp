// MessageQuestion.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "MessageQuestion.h"


// CMessageQuestion 대화 상자입니다.

IMPLEMENT_DYNAMIC(CMessageQuestion, CDialog)

CMessageQuestion::CMessageQuestion(CWnd* pParent /*=NULL*/)
	: CDialog(CMessageQuestion::IDD, pParent) {

}

CMessageQuestion::~CMessageQuestion() {}

void CMessageQuestion::DoDataExchange(CDataExchange* pDX) {
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STT_MSG_MESSAGE, m_sttMsgMessage);
	DDX_Control(pDX, IDC_BTN_MSG_CONFIRM, m_btnMsgConfirm);
	DDX_Control(pDX, IDC_BTN_MSG_CLOSE, m_btnMsgClose);
	DDX_Control(pDX, IDC_PIC_QUESTION, m_picTitleQuestion);
}


BEGIN_MESSAGE_MAP(CMessageQuestion, CDialog)
	ON_BN_CLICKED(IDC_BTN_MSG_CONFIRM, &CMessageQuestion::OnBnClickedBtnMsgConfirm)
	ON_BN_CLICKED(IDC_BTN_MSG_CLOSE, &CMessageQuestion::OnBnClickedBtnMsgClose)
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CMessageQuestion 메시지 처리기입니다.

BOOL CMessageQuestion::OnInitDialog() {
	CDialog::OnInitDialog();

	m_pApp->Gf_writeMLog("[Question Message Event]", "Dialog Open");

	Lf_initLocalValue();
	Lf_initFontset();
	Lf_initColorBrush();
	Lf_initIcon();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CMessageQuestion::OnDestroy() {
	CDialog::OnDestroy();


	for (int i = 0; i < COLOR_IDX_MAX; i++)		mBrush[i].DeleteObject();
	for (int i = 0; i < FONT_IDX_MAX; i++)		mFont[i].DeleteObject();
}

void CMessageQuestion::OnBnClickedBtnMsgConfirm() {

	m_pApp->Gf_writeMLog(_T("[Question Message Event]"), _T("Confirm"));
	CDialog::OnOK();
}

void CMessageQuestion::OnBnClickedBtnMsgClose() {

	m_pApp->Gf_writeMLog(_T("[Question Message Event]"), _T("Cancel"));
	CDialog::OnCancel();
}

void CMessageQuestion::Lf_initLocalValue() {
	m_sttMsgMessage.SetWindowText(m_strQMessage);

	m_pApp->Gf_writeMLog(_T("[Question Message]"), m_strQMessage);

	if (m_strLButton.IsEmpty() == FALSE)
		m_btnMsgConfirm.SetWindowText(m_strLButton);

	if (m_strRButton.IsEmpty() == FALSE)
		m_btnMsgClose.SetWindowText(m_strRButton);
}

void CMessageQuestion::Lf_initFontset() {
	mFont[0].CreateFont(150, 70, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[1].CreateFont(44, 20, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[2].CreateFont(26, 12, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[3].CreateFont(24, 10, 0, 0, FW_MEDIUM, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_BTN_MSG_CONFIRM)->SetFont(&mFont[3]);
	GetDlgItem(IDC_BTN_MSG_CLOSE)->SetFont(&mFont[3]);

	mFont[4].CreateFont(19, 8, 0, 0, FW_MEDIUM, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[5].CreateFont(16, 7, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[6].CreateFont(34, 16, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_STT_MSG_MESSAGE)->SetFont(&mFont[6]);
}

void CMessageQuestion::Lf_initColorBrush() {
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
}

void CMessageQuestion::Lf_initIcon() {
	CBitmap m_Bit;

	m_Bit.LoadBitmap(IDC_BIT_QUESTION);
	m_picTitleQuestion.SetBitmap(m_Bit);
	m_Bit.Detach();
}

HBRUSH CMessageQuestion::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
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
// 		if(pWnd->GetDlgCtrlID()==IDC_STT_MSG_MESSAGE)
// 		{
// 			pDC->SetBkColor(COLOR_WHITE);
// 			pDC->SetTextColor(COLOR_BLACK);
// 			return mBrush[COLOR_IDX_WHITE];
// 		}
		break;
	}
	return hbr;
}


