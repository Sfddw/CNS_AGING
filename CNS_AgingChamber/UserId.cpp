// UserId.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "UserId.h"


// CUserId 대화 상자입니다.

IMPLEMENT_DYNAMIC(CUserId, CDialog)

CUserId::CUserId(CWnd* pParent /*=NULL*/)
	: CDialog(CUserId::IDD, pParent) {

}

CUserId::~CUserId() {}

void CUserId::DoDataExchange(CDataExchange* pDX) {
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PIC_USERID, m_picUserID);
	DDX_Text(pDX, IDC_EDIT_USER_ID, m_sUserId);
}


BEGIN_MESSAGE_MAP(CUserId, CDialog)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BTN_OK, &CUserId::OnBnClickedBtnOk)
END_MESSAGE_MAP()


// CUserId 메시지 처리기입니다.

BOOL CUserId::OnInitDialog() {
	CDialog::OnInitDialog();

	m_pApp->Gf_writeMLog("[User ID]", "Dialog Open");

	lpSystemInfo = m_pApp->GetSystemInfo();
	lpModelInfo = m_pApp->GetModelInfo();
	lpWorkInfo = m_pApp->GetWorkInfo();

	Lf_initFontset();
	Lf_initColorBrush();
	Lf_initBtnIcon();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CUserId::OnDestroy() {
	CDialog::OnDestroy();


	for (int i = 0; i < COLOR_IDX_MAX; i++)		mBrush[i].DeleteObject();
	for (int i = 0; i < FONT_IDX_MAX; i++)		mFont[i].DeleteObject();
}

HBRUSH CUserId::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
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
		if (pWnd->GetDlgCtrlID() == IDC_STT_USERID_TITLE) {
			pDC->SetBkColor(COLOR_PRIMARY_DARK);
			pDC->SetTextColor(COLOR_WHITE);
			return mBrush[COLOR_IDX_PRIMARY_DARK];
		}
		if (pWnd->GetDlgCtrlID() == IDC_STT_USERID_TIT) {
			pDC->SetBkColor(COLOR_INFO);
			pDC->SetTextColor(COLOR_WHITE);
			return mBrush[COLOR_IDX_INFO];
		}

		break;
	}
	return hbr;
}

void CUserId::Lf_initFontset() {
	mFont[0].CreateFont(150, 70, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[1].CreateFont(44, 20, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_STT_USERID_TITLE)->SetFont(&mFont[1]);

	mFont[2].CreateFont(40, 16, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_EDIT_USER_ID)->SetFont(&mFont[2]);

	mFont[3].CreateFont(24, 10, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_BTN_OK)->SetFont(&mFont[3]);

	mFont[4].CreateFont(19, 8, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_STT_USERID_TIT)->SetFont(&mFont[4]);

	mFont[5].CreateFont(16, 7, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
}

void CUserId::Lf_initColorBrush() {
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

void CUserId::OnPaint() {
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

void CUserId::Lf_initBtnIcon() {
	CBitmap m_Bit;
	m_Bit.LoadBitmap(IDB_BIT_USERID_BG);
	m_picUserID.SetBitmap(m_Bit);
	m_Bit.Detach();
}

void CUserId::OnBnClickedBtnOk() {

	CString sdata = _T("");

	UpdateData();

	GetDlgItem(IDC_BTN_OK)->EnableWindow(FALSE);

	sdata = m_pApp->Read_AdminPassword();

	m_pApp->m_bUserIdMaster = FALSE;

	if ((!m_sUserId.Compare(sdata)))//if((!m_sUserId.Compare(_T("TS"))) || (!m_sUserId.Compare(_T("ts"))))
	{
		m_sUserId.MakeUpper();
		lpWorkInfo->m_sUserID = m_sUserId;

		m_pApp->m_bUserIdMaster = TRUE;
		m_pApp->Gf_writeMLog("[User ID]", "Master ID");
		CDialog::OnOK();
	} else if ((!m_sUserId.Compare(_T("admin"))) || (!m_sUserId.Compare(_T("ADMIN")))) {
		m_sUserId.MakeUpper();
		lpWorkInfo->m_sUserID = m_sUserId;

		m_pApp->m_bUserIdTs = TRUE;
		m_pApp->Gf_writeMLog("[User ID]", "Admin ID");
		CDialog::OnOK();
	} else {
		if (m_sUserId.GetLength() > 1) {
			lpWorkInfo->m_sUserID = m_sUserId;
			m_pApp->Gf_writeMLog(_T("[User ID]"), lpWorkInfo->m_sUserID);
			CDialog::OnOK();
		} else {
			MessageBox(_T("Input again 'UserID'"));
			GetDlgItem(IDC_EDIT_USER_ID)->SetWindowText(_T(""));
			GetDlgItem(IDC_EDIT_USER_ID)->SetFocus();
			GetDlgItem(IDC_BTN_OK)->EnableWindow(TRUE);
		}
	}
}

BOOL CUserId::PreTranslateMessage(MSG* pMsg) {
	if (pMsg->message == WM_SYSKEYDOWN && pMsg->wParam == VK_F4) {
		if (::GetKeyState(VK_MENU) < 0)	return TRUE;
	}

	// 일반 Key 동작에 대한 Event
	if (pMsg->message == WM_KEYDOWN) {
		switch (pMsg->wParam) {
		case VK_ESCAPE:
		{
			return 1;
		}
		case VK_RETURN:
		{
			OnBnClickedBtnOk();
			return 1;
		}
		case VK_SPACE:		return 1;
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}
