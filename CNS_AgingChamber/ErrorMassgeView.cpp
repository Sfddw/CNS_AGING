// ErrorMassgeView.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "ErrorMassgeView.h"


// CErrorMassgeView 대화 상자입니다.

IMPLEMENT_DYNAMIC(CErrorMassgeView, CDialog)

CErrorMassgeView::CErrorMassgeView(CWnd* pParent /*=NULL*/)
	: CDialog(CErrorMassgeView::IDD, pParent) {

}

CErrorMassgeView::~CErrorMassgeView() {}

void CErrorMassgeView::DoDataExchange(CDataExchange* pDX) {
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_ERROR_MSG, m_lstErrorMsg);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_btnExit);
}


BEGIN_MESSAGE_MAP(CErrorMassgeView, CDialog)
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_CLOSE, &CErrorMassgeView::OnBnClickedBtnClose)
END_MESSAGE_MAP()


// CErrorMassgeView 메시지 처리기입니다.

BOOL CErrorMassgeView::OnInitDialog() {
	CDialog::OnInitDialog();

	m_pApp->Gf_writeMLog("[Error Message View]", "Dialog Open");

	lpSystemInfo = m_pApp->GetSystemInfo();
	lpModelInfo = m_pApp->GetModelInfo();
	lpWorkInfo = m_pApp->GetWorkInfo();

	Lf_initFontset();
	Lf_initColorBrush();
	Lf_initBtnDesign();
	Lf_setMassageView();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CErrorMassgeView::OnDestroy() {
	CDialog::OnDestroy();


	for (int i = 0; i < COLOR_IDX_MAX; i++)		mBrush[i].DeleteObject();
	for (int i = 0; i < FONT_IDX_MAX; i++)		mFont[i].DeleteObject();
}

void CErrorMassgeView::OnPaint() {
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

void CErrorMassgeView::Lf_initBtnDesign() {
	m_btnExit.LoadBitmaps(IDB_BIT_CANCEL, IDB_BIT_CANCEL_F, IDB_BIT_CANCEL, IDB_BIT_CANCEL);
	m_btnExit.SizeToContent();
}

void CErrorMassgeView::Lf_setMassageView() {
	int group = 0, ch = 0;
	CString sdata = _T("");

	m_lstErrorMsg.ResetContent();

	for (group = GROUP_A; group < MAX_GROUP; group++) {
		for (int i = 0; i < MAX_CHANNEL; i++) {
			if (i % 2)	ch = i - 1;
			else	ch = i;

			if (lpWorkInfo->m_nChStatus[group][i] != LIMIT_NONE) {

				/*if (lpWorkInfo->m_nChStatus[group][i] > 0 || lpWorkInfo->m_nChErrResult[group][i] > 0) {
					CString sStr;
					sStr.Format(_T("errMsgView GRP-%c ch-%d err result: %d, name: %d, value: %d, chStatus: %d\n"), group + 65, i + 1, lpWorkInfo->m_nChErrResult[group][i], lpWorkInfo->m_nChErrName[group][i], lpWorkInfo->m_nChErrValue[group][i], lpWorkInfo->m_nChStatus[group][i]);
					OutputDebugString(sStr);
				}*/

				sdata.Format(_T("[%c-Group]  [%02d Ch]  [%s %s]  Set:%s  Measure:%s"), group + 0x41,
					i + 1,
					Lf_getMeasErrorName(lpWorkInfo->m_nChErrName[group][i]),
					((lpWorkInfo->m_nChErrResult[group][i] == LIMIT_HIGH) ? _T("High Limit") : _T("Low Limit")),
					Lf_getLimitSetValue(ch, lpWorkInfo->m_nChErrName[group][i], lpWorkInfo->m_nChErrResult[group][i]),
					Lf_getLimitErrValue(lpWorkInfo->m_nChErrName[group][i], lpWorkInfo->m_nChErrValue[group][i]));

				m_lstErrorMsg.AddString(sdata);
			}
		}
	}
}


CString CErrorMassgeView::Lf_getMeasErrorName(int errIdx) {
	CString retVal;

	if (errIdx == LIMIT_VCC)		return _T("VCC");
	if (errIdx == LIMIT_VDD)		return _T("VDD");
	if (errIdx == LIMIT_VBL)		return _T("VBL");
	if (errIdx == LIMIT_ICC)		return _T("ICC");
	if (errIdx == LIMIT_IDD)		return _T("IDD");
	if (errIdx == LIMIT_IBL)		return _T("IBL");

	return _T("");
}

CString CErrorMassgeView::Lf_getLimitSetValue(int ch, int name, int res) {
	CString rdata;
	float fVolVal = -1;
	float fCurVal = -1;

	if (ch % CH_OF_MAIN) {
		if ((name == LIMIT_VCC) && (res == LIMIT_LOW))			fVolVal = lpModelInfo->m_fEvenLimitVccLow;		// VCC Low
		if ((name == LIMIT_VCC) && (res == LIMIT_HIGH))			fVolVal = lpModelInfo->m_fEvenLimitVccHigh;		// VCC High
		if ((name == LIMIT_ICC) && (res == LIMIT_LOW))			fCurVal = lpModelInfo->m_fEvenLimitIccLow;		// ICC Low
		if ((name == LIMIT_ICC) && (res == LIMIT_HIGH))			fCurVal = lpModelInfo->m_fEvenLimitIccHigh;		// ICC High
		if ((name == LIMIT_VDD) && (res == LIMIT_LOW))			fVolVal = lpModelInfo->m_fEvenLimitVddLow;		// VDD Low
		if ((name == LIMIT_VDD) && (res == LIMIT_HIGH))			fVolVal = lpModelInfo->m_fEvenLimitVddHigh;		// VDD High
		if ((name == LIMIT_IDD) && (res == LIMIT_LOW))			fCurVal = lpModelInfo->m_fEvenLimitIddLow;		// IDD Low
		if ((name == LIMIT_IDD) && (res == LIMIT_HIGH))			fCurVal = lpModelInfo->m_fEvenLimitIddHigh;		// IDD High
		if ((name == LIMIT_VBL) && (res == LIMIT_LOW))			fVolVal = lpModelInfo->m_fEvenLimitVblLow;		// VBL Low
		if ((name == LIMIT_VBL) && (res == LIMIT_HIGH))			fVolVal = lpModelInfo->m_fEvenLimitVblHigh;		// VBL High
		if ((name == LIMIT_IBL) && (res == LIMIT_LOW))			fCurVal = lpModelInfo->m_fEvenLimitIblLow;		// IBL Low
		if ((name == LIMIT_IBL) && (res == LIMIT_HIGH))			fCurVal = lpModelInfo->m_fEvenLimitIblHigh;		// IBL High
	} else {
		if ((name == LIMIT_VCC) && (res == LIMIT_LOW))			fVolVal = lpModelInfo->m_fOddLimitVccLow;		// VCC Low
		if ((name == LIMIT_VCC) && (res == LIMIT_HIGH))			fVolVal = lpModelInfo->m_fOddLimitVccHigh;		// VCC High
		if ((name == LIMIT_ICC) && (res == LIMIT_LOW))			fCurVal = lpModelInfo->m_fOddLimitIccLow;		// ICC Low
		if ((name == LIMIT_ICC) && (res == LIMIT_HIGH))			fCurVal = lpModelInfo->m_fOddLimitIccHigh;		// ICC High
		if ((name == LIMIT_VDD) && (res == LIMIT_LOW))			fVolVal = lpModelInfo->m_fOddLimitVddLow;		// VDD Low
		if ((name == LIMIT_VDD) && (res == LIMIT_HIGH))			fVolVal = lpModelInfo->m_fOddLimitVddHigh;		// VDD High
		if ((name == LIMIT_IDD) && (res == LIMIT_LOW))			fCurVal = lpModelInfo->m_fOddLimitIddLow;		// IDD Low
		if ((name == LIMIT_IDD) && (res == LIMIT_HIGH))			fCurVal = lpModelInfo->m_fOddLimitIddHigh;		// IDD High
		if ((name == LIMIT_VBL) && (res == LIMIT_LOW))			fVolVal = lpModelInfo->m_fOddLimitVblLow;		// VBL Low
		if ((name == LIMIT_VBL) && (res == LIMIT_HIGH))			fVolVal = lpModelInfo->m_fOddLimitVblHigh;		// VBL High
		if ((name == LIMIT_IBL) && (res == LIMIT_LOW))			fCurVal = lpModelInfo->m_fOddLimitIblLow;		// IBL Low
		if ((name == LIMIT_IBL) && (res == LIMIT_HIGH))			fCurVal = lpModelInfo->m_fOddLimitIblHigh;		// IBL High
	}

	if (fVolVal > -1)	rdata.Format(_T("%.2fV"), fVolVal);
	if (fCurVal > -1)	rdata.Format(_T("%.2fA"), fCurVal);

	return rdata;
}

CString CErrorMassgeView::Lf_getLimitErrValue(int name, int val) {
	CString rdata;
	int   nVal = 0;
	float fVal = 0;

	if (name == LIMIT_VCC)		rdata.Format(_T("%.2fV"), (float)(val / 1000.0));
	if (name == LIMIT_ICC)		rdata.Format(_T("%.2fA"), (float)(val / 1000.0));
	if (name == LIMIT_VDD)		rdata.Format(_T("%.2fV"), (float)(val / 1000.0));
	if (name == LIMIT_IDD)		rdata.Format(_T("%.2fA"), (float)(val / 1000.0));
	if (name == LIMIT_VBL)		rdata.Format(_T("%.2fV"), (float)(val / 1000.0));
	if (name == LIMIT_IBL)		rdata.Format(_T("%.2fA"), (float)(val / 1000.0));

	return rdata;
}

HBRUSH CErrorMassgeView::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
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
			pDC->SetBkColor(COLOR_PRIMARY_DARK);
			pDC->SetTextColor(COLOR_WHITE);
			return mBrush[COLOR_IDX_PRIMARY_DARK];
		}

		break;
	}
	return hbr;
}

void CErrorMassgeView::Lf_initFontset() {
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

void CErrorMassgeView::Lf_initColorBrush() {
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

void CErrorMassgeView::OnBnClickedBtnClose() {

	CDialog::OnCancel();
}