// SensorView.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "SensorView.h"


// CSensorView 대화 상자입니다.

IMPLEMENT_DYNAMIC(CSensorView, CDialog)

CSensorView::CSensorView(CWnd* pParent /*=NULL*/)
	: CDialog(CSensorView::IDD, pParent) {

}

CSensorView::~CSensorView() {}

void CSensorView::DoDataExchange(CDataExchange* pDX) {
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_EXIT, m_btnExit);
	DDX_Control(pDX, IDC_PIC_SENSOR, m_picSensorPosition);
}


BEGIN_MESSAGE_MAP(CSensorView, CDialog)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_EXIT, &CSensorView::OnBnClickedBtnExit)
	ON_WM_PAINT()
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CSensorView 메시지 처리기입니다.

BOOL CSensorView::OnInitDialog() {
	CDialog::OnInitDialog();

	m_pApp->Gf_writeMLog("[Sensor View]", "Dialog Open");

	lpSystemInfo = m_pApp->GetSystemInfo();
	lpModelInfo = m_pApp->GetModelInfo();
	lpWorkInfo = m_pApp->GetWorkInfo();

	Lf_initControlItem();
	Lf_initFontset();
	Lf_initBtnIcon();
	Lf_initColorBrush();

	SetTimer(1, 1000, NULL);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSensorView::OnDestroy() {
	CDialog::OnDestroy();


	for (int i = 0; i < COLOR_IDX_MAX; i++)		mBrush[i].DeleteObject();
	for (int i = 0; i < FONT_IDX_MAX; i++)		mFont[i].DeleteObject();
}

BOOL CSensorView::PreTranslateMessage(MSG* pMsg) {
	return CDialog::PreTranslateMessage(pMsg);
}

HBRUSH CSensorView::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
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
		if (pWnd->GetDlgCtrlID() == IDC_STT_SENSOR_VIEW_TITLE) {
			pDC->SetBkColor(COLOR_PRIMARY_DARK);
			pDC->SetTextColor(COLOR_WHITE);
			return mBrush[COLOR_IDX_PRIMARY_DARK];
		}

		break;
	}
	return hbr;
}

void CSensorView::Lf_initControlItem() {
	int i = 0;

	p_sttSideTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_S01S);
	p_sttSideTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_S02S);
	p_sttSideTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_S03S);
	p_sttSideTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_S04S);
	p_sttSideTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_S05S);
	p_sttSideTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_S06S);
	p_sttSideTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_S07S);
	p_sttSideTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_S08S);
	p_sttSideTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_S09S);
	p_sttSideTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_S10S);
	p_sttSideTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_S11S);
	p_sttSideTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_S12S);

	i = 0;
	p_sttTopTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_T01);
	p_sttTopTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_T02);
	p_sttTopTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_T03);
	p_sttTopTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_T04);
	p_sttTopTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_T05);
	p_sttTopTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_T06);
	p_sttTopTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_T07);
	p_sttTopTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_T08);
	p_sttTopTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_T09);
	p_sttTopTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_T10);
	p_sttTopTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_T11);
	p_sttTopTemp[i++] = (CStatic*)GetDlgItem(IDC_STT_TEMP_T12);
}

void CSensorView::Lf_initFontset() {
	mFont[0].CreateFont(150, 70, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[1].CreateFont(44, 20, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_STT_SENSOR_VIEW_TITLE)->SetFont(&mFont[1]);

	mFont[2].CreateFont(26, 12, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[3].CreateFont(24, 10, 0, 0, FW_MEDIUM, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[4].CreateFont(19, 8, 0, 0, FW_MEDIUM, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[5].CreateFont(16, 7, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	for (int i = 0; i < 12; i++) {
		p_sttSideTemp[i]->SetFont(&mFont[5]);
		p_sttTopTemp[i]->SetFont(&mFont[5]);
	}
}

void CSensorView::Lf_initColorBrush() {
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

void CSensorView::Lf_initBtnIcon() {
	CBitmap m_Bit;

	m_btnExit.LoadBitmaps(IDB_BIT_CANCEL, IDB_BIT_CANCEL_F, IDB_BIT_CANCEL, IDB_BIT_CANCEL);
	m_btnExit.SizeToContent();

	m_Bit.LoadBitmap(IDB_BIT_SENSOR_POSITION);
	m_picSensorPosition.SetBitmap(m_Bit);
	m_Bit.Detach();
}
void CSensorView::OnBnClickedBtnExit() {

	CDialog::OnCancel();
}

void CSensorView::OnPaint() {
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

void CSensorView::OnTimer(UINT_PTR nIDEvent) {
	if (nIDEvent == 1) {
		KillTimer(1);

		CString sdata = _T("");

		for (int i = 0; i < 12; i++) {
			sdata.Format(_T("%.1f"), lpWorkInfo->m_fTempReadVal[i]);
			p_sttSideTemp[i]->SetWindowText(sdata);
			p_sttTopTemp[i]->SetWindowText(sdata);
		}

		SetTimer(1, 1000, NULL);
	}
	CDialog::OnTimer(nIDEvent);
}
