// CAlarmMessageView.cpp: 구현 파일
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "CAlarmMessageView.h"


// CAlarmMessageView 대화 상자

IMPLEMENT_DYNAMIC(CAlarmMessageView, CDialog)

CAlarmMessageView::CAlarmMessageView(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_ALARM_MSG_VIEW, pParent) {

}

CAlarmMessageView::~CAlarmMessageView() {}

void CAlarmMessageView::DoDataExchange(CDataExchange* pDX) {
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_ERROR_MSG, m_lstErrorMsg);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_btnExit);
}


BEGIN_MESSAGE_MAP(CAlarmMessageView, CDialog)
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_CLOSE, &CAlarmMessageView::OnBnClickedBtnClose)
END_MESSAGE_MAP()


BOOL CAlarmMessageView::OnInitDialog() {
	CDialog::OnInitDialog();

	lpModelInfo = m_pApp->GetModelInfo();

	Lf_initFontset();
	Lf_initColorBrush();
	Lf_initBtnDesign();
	Lf_setMessageView();

	return TRUE;  // return TRUE unless you set the focus to a control
}

void CAlarmMessageView::OnDestroy() {
	CDialog::OnDestroy();


	for (int i = 0; i < COLOR_IDX_MAX; i++)		mBrush[i].DeleteObject();
	for (int i = 0; i < FONT_IDX_MAX; i++)		mFont[i].DeleteObject();
}

void CAlarmMessageView::OnPaint() {
	CPaintDC dc(this); // device context for painting

	CRect rect;
	GetClientRect(&rect);

	rect.bottom = 100;
	dc.FillSolidRect(rect, COLOR_WARNING);

	rect.top = rect.bottom;
	rect.bottom += 5;
	dc.FillSolidRect(rect, COLOR_WHITE);

	CDialog::OnPaint();
}

void CAlarmMessageView::Lf_initBtnDesign() {
	m_btnExit.LoadBitmaps(IDB_BIT_CANCEL3, IDB_BIT_CANCEL_F3, IDB_BIT_CANCEL3, IDB_BIT_CANCEL3);
	m_btnExit.SizeToContent();
}

void CAlarmMessageView::Lf_setMessageView() {
	m_lstErrorMsg.ResetContent();

	CTime current_time = CTime::GetCurrentTime();
	int current_year = current_time.GetYear();
	int current_month = current_time.GetMonth();
	int current_day = current_time.GetDay();
	int current_hh = current_time.GetHour();
	int current_mm = current_time.GetMinute();

	int alarm_total_time = lpModelInfo->m_nAlarmTotalTime[alarm_idx];
	int alarm_hh = alarm_total_time / 60;
	int alarm_mm = alarm_total_time % 60;

	CString sdata;

	sdata.Format(_T("Aging Time Alarm %d"), alarm_idx + 1);
	m_lstErrorMsg.AddString(sdata);

	sdata.Format(_T("%d-%d-%d %d:%d"), current_year, current_month, current_day, current_hh, current_mm);
	m_lstErrorMsg.AddString(sdata);

	sdata.Format(_T("Set Time : %dHH %dMM (%d Minutes)"), alarm_hh, alarm_mm, alarm_total_time);
	m_lstErrorMsg.AddString(sdata);
}

HBRUSH CAlarmMessageView::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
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
		if (pWnd->GetDlgCtrlID() == IDC_STT_ERR_MSG_TITLE) {
			pDC->SetBkColor(COLOR_WARNING);
			pDC->SetTextColor(COLOR_WHITE);
			return mBrush[COLOR_IDX_WARNING];
		}

		break;
	}
	return hbr;
}

void CAlarmMessageView::Lf_initFontset() {
	mFont[0].CreateFont(150, 70, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[1].CreateFont(44, 20, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_STT_ERR_MSG_TITLE)->SetFont(&mFont[1]);

	mFont[2].CreateFont(26, 12, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_LIST_ERROR_MSG)->SetFont(&mFont[2]);

	mFont[3].CreateFont(24, 10, 0, 0, FW_MEDIUM, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_BTN_CLOSE)->SetFont(&mFont[3]);

	mFont[4].CreateFont(19, 8, 0, 0, FW_MEDIUM, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[5].CreateFont(16, 7, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
}

void CAlarmMessageView::Lf_initColorBrush() {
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
	mBrush[COLOR_IDX_DARK_GREEN].CreateSolidBrush(COLOR_DARK_GREEN);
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

void CAlarmMessageView::OnBnClickedBtnClose() {
	CDialog::OnCancel();
}