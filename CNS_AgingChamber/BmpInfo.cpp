// BmpInfo.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "BmpInfo.h"


// CBmpInfo 대화 상자입니다.

IMPLEMENT_DYNAMIC(CBmpInfo, CDialog)

CBmpInfo::CBmpInfo(CWnd* pParent /*=NULL*/)
	: CDialog(CBmpInfo::IDD, pParent) {

}

CBmpInfo::~CBmpInfo() {}

void CBmpInfo::DoDataExchange(CDataExchange* pDX) {
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_BMP_PATTERN, m_lstBmpList);
	DDX_Control(pDX, IDC_PIC_PTNPREVIEW, m_picPtnPreview);
	DDX_Control(pDX, IDC_LC_MST_REG_LIST, m_lcMstRegPattern);
	DDX_Control(pDX, IDC_LC_SLV_REG_LIST, m_lcSlvRegPattern);
	DDX_Control(pDX, IDC_STT_STATUS, m_sttStatusBar);
	DDX_Control(pDX, IDC_PROGRESS_BMP_UPLOAD, m_progBmpUpload);
	DDX_Control(pDX, IDC_STT_PERCENT, m_sttPercentage);
	DDX_Control(pDX, IDCANCEL, m_btnBmpCancel);
	DDX_Control(pDX, IDC_STT_BMP_FILE_LIST, m_sttBmpFileListTit);
	DDX_Control(pDX, IDC_STT_REG_LIST, m_sttMstRegableTit);
	DDX_Control(pDX, IDC_STT_SLV_REG_LIST, m_sttSlvRegableTit);
	DDX_Control(pDX, IDC_STT_BMP_PREVIEW, m_sttBmpPreview);
}


BEGIN_MESSAGE_MAP(CBmpInfo, CDialog)
	ON_WM_DESTROY()
	ON_LBN_SELCHANGE(IDC_LIST_BMP_PATTERN, &CBmpInfo::OnLbnSelchangeListBmpPattern)
	ON_BN_CLICKED(IDC_BTN_MST_ADD, &CBmpInfo::OnBnClickedBtnMstAdd)
	ON_BN_CLICKED(IDC_BTN_MST_DEL, &CBmpInfo::OnBnClickedBtnMstDel)
	ON_BN_CLICKED(IDC_BTN_MST_UP, &CBmpInfo::OnBnClickedBtnMstUp)
	ON_BN_CLICKED(IDC_BTN_MST_DOWN, &CBmpInfo::OnBnClickedBtnMstDown)
	ON_BN_CLICKED(IDC_BTN_SLV_ADD, &CBmpInfo::OnBnClickedBtnSlvAdd)
	ON_BN_CLICKED(IDC_BTN_SLV_DEL, &CBmpInfo::OnBnClickedBtnSlvDel)
	ON_BN_CLICKED(IDC_BTN_SLV_UP, &CBmpInfo::OnBnClickedBtnSlvUp)
	ON_BN_CLICKED(IDC_BTN_SLV_DOWN, &CBmpInfo::OnBnClickedBtnSlvDown)
	ON_BN_CLICKED(IDC_BTN_MST_START, &CBmpInfo::OnBnClickedBtnMstStart)
	ON_BN_CLICKED(IDC_BTN_SLV_START, &CBmpInfo::OnBnClickedBtnSlvStart)
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDCANCEL, &CBmpInfo::OnBnClickedCancel)
	//	ON_BN_CLICKED(IDC_BTN_MST_MAIN1, &CBmpInfo::OnBnClickedBtnMstMain1)
	ON_BN_CLICKED(IDC_BTN_MSTSLV_START, &CBmpInfo::OnBnClickedBtnMstslvStart)
END_MESSAGE_MAP()


// CBmpInfo 메시지 처리기입니다.

BOOL CBmpInfo::OnInitDialog() {
	CDialog::OnInitDialog();

	m_pApp->Gf_writeMLog("[BMP Information]", "Dialog Open");

	lpWorkInfo = m_pApp->GetWorkInfo();
	lpModelInfo = m_pApp->GetModelInfo();
	lpSystemInfo = m_pApp->GetSystemInfo();

	Lf_initVariable();
	Lf_initDesign();
	Lf_initFont();
	Lf_initColorBrush();
	Lf_initBtnIcon();
	Lf_initRegistrationPatternList();
	Lf_initTotalPatternListBmp();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CBmpInfo::OnDestroy() {
	CDialog::OnDestroy();

	for (int i = 0; i < COLOR_IDX_MAX; i++)		mBrush[i].DeleteObject();
	for (int i = 0; i < FONT_IDX_MAX; i++)		mFont[i].DeleteObject();
}

void CBmpInfo::Lf_initDesign() {
	CRect rectOdd, rectCl, rectSlv, rectEven;

	GetDlgItem(IDC_BTN_MST_MAIN1)->GetWindowRect(rectCl);
	ScreenToClient(rectCl);

	GetDlgItem(IDC_BTN_SLV_MAIN1)->GetWindowRect(rectSlv);
	ScreenToClient(rectSlv);

	rectCl.top -= 10;
	rectCl.left -= 10;
	rectCl.right = (rectSlv.right + 10);
	rectCl.bottom = (rectSlv.bottom + 35);

	rectOdd = rectCl;
	rectEven = rectCl;

	rectEven.left = rectOdd.right + 10;
	rectEven.right = rectEven.left + 247;

	for (int i = 0; i < 10; i++) {
		if (i % 2 == 0) {
			m_psttMainBg[i]->MoveWindow(rectOdd);
			rectOdd.top = rectOdd.bottom + 10;
			rectOdd.bottom = rectOdd.top + 75;
		} else {
			m_psttMainBg[i]->MoveWindow(rectEven);
			rectEven.top = rectEven.bottom + 10;
			rectEven.bottom = rectEven.top + 75;
		}
	}
	//GetDlgItem(IDC_STT_IND_BG_M1)->MoveWindow(rectCl);
	m_sttPercentage.SetWindowText(_T("0"));
}

void CBmpInfo::Lf_initVariable() {
	int i = 0;

	m_psttBmpStatusMst[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_MST_M1);
	m_psttBmpStatusMst[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_MST_M2);
	m_psttBmpStatusMst[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_MST_M3);
	m_psttBmpStatusMst[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_MST_M4);
	m_psttBmpStatusMst[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_MST_M5);
	m_psttBmpStatusMst[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_MST_M6);
	m_psttBmpStatusMst[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_MST_M7);
	m_psttBmpStatusMst[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_MST_M8);
	m_psttBmpStatusMst[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_MST_M9);
	m_psttBmpStatusMst[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_MST_M10);

	i = 0;
	m_psttBmpStatusSlv[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_SLV_M1);
	m_psttBmpStatusSlv[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_SLV_M2);
	m_psttBmpStatusSlv[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_SLV_M3);
	m_psttBmpStatusSlv[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_SLV_M4);
	m_psttBmpStatusSlv[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_SLV_M5);
	m_psttBmpStatusSlv[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_SLV_M6);
	m_psttBmpStatusSlv[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_SLV_M7);
	m_psttBmpStatusSlv[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_SLV_M8);
	m_psttBmpStatusSlv[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_SLV_M9);
	m_psttBmpStatusSlv[i++] = (CStatic*)GetDlgItem(IDC_STT_BMP_STATUS_SLV_M10);

	i = 0;
	m_psttMainBg[i++] = (CStatic*)GetDlgItem(IDC_STT_IND_BG_M1);
	m_psttMainBg[i++] = (CStatic*)GetDlgItem(IDC_STT_IND_BG_M2);
	m_psttMainBg[i++] = (CStatic*)GetDlgItem(IDC_STT_IND_BG_M3);
	m_psttMainBg[i++] = (CStatic*)GetDlgItem(IDC_STT_IND_BG_M4);
	m_psttMainBg[i++] = (CStatic*)GetDlgItem(IDC_STT_IND_BG_M5);
	m_psttMainBg[i++] = (CStatic*)GetDlgItem(IDC_STT_IND_BG_M6);
	m_psttMainBg[i++] = (CStatic*)GetDlgItem(IDC_STT_IND_BG_M7);
	m_psttMainBg[i++] = (CStatic*)GetDlgItem(IDC_STT_IND_BG_M8);
	m_psttMainBg[i++] = (CStatic*)GetDlgItem(IDC_STT_IND_BG_M9);
	m_psttMainBg[i++] = (CStatic*)GetDlgItem(IDC_STT_IND_BG_M10);
}

void CBmpInfo::Lf_initFont() {
	mFont[0].CreateFont(150, 70, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[1].CreateFont(44, 20, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_STT_BMP_DOWNLOAD_TITLE)->SetFont(&mFont[1]);

	mFont[2].CreateFont(24, 10, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_LIST_BMP_PATTERN)->SetFont(&mFont[2]);
	GetDlgItem(IDC_LC_MST_REG_LIST)->SetFont(&mFont[2]);
	GetDlgItem(IDC_LC_SLV_REG_LIST)->SetFont(&mFont[2]);
	GetDlgItem(IDC_BTN_MST_START)->SetFont(&mFont[2]);
	GetDlgItem(IDC_BTN_SLV_START)->SetFont(&mFont[2]);
	GetDlgItem(IDC_BTN_MSTSLV_START)->SetFont(&mFont[2]);

	mFont[3].CreateFont(24, 10, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_STT_STATUS)->SetFont(&mFont[3]);

	mFont[4].CreateFont(19, 8, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_BTN_MST_ADD)->SetFont(&mFont[4]);
	GetDlgItem(IDC_BTN_MST_DEL)->SetFont(&mFont[4]);
	GetDlgItem(IDC_BTN_MST_UP)->SetFont(&mFont[4]);
	GetDlgItem(IDC_BTN_MST_DOWN)->SetFont(&mFont[4]);
	GetDlgItem(IDC_BTN_SLV_ADD)->SetFont(&mFont[4]);
	GetDlgItem(IDC_BTN_SLV_DEL)->SetFont(&mFont[4]);
	GetDlgItem(IDC_BTN_SLV_UP)->SetFont(&mFont[4]);
	GetDlgItem(IDC_BTN_SLV_DOWN)->SetFont(&mFont[4]);
	GetDlgItem(IDC_STT_PERCENT)->SetFont(&mFont[4]);

	mFont[5].CreateFont(15, 6, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	for (int i = 0; i < 10; i++) {
		m_psttBmpStatusMst[i]->SetFont(&mFont[5]);
		m_psttBmpStatusSlv[i]->SetFont(&mFont[5]);
	}
	GetDlgItem(IDC_BTN_MST_MAIN1)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_MST_MAIN2)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_MST_MAIN3)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_MST_MAIN4)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_MST_MAIN5)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_MST_MAIN6)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_MST_MAIN7)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_MST_MAIN8)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_MST_MAIN9)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_MST_MAIN10)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_SLV_MAIN1)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_SLV_MAIN2)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_SLV_MAIN3)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_SLV_MAIN4)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_SLV_MAIN5)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_SLV_MAIN6)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_SLV_MAIN7)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_SLV_MAIN8)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_SLV_MAIN9)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_SLV_MAIN10)->SetFont(&mFont[5]);

	mFont[6].CreateFont(26, 11, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
}

void CBmpInfo::Lf_initColorBrush() {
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

void CBmpInfo::Lf_initBtnIcon() {
	m_btnBmpCancel.LoadBitmaps(IDB_BIT_CANCEL, IDB_BIT_CANCEL_F, IDB_BIT_CANCEL, IDB_BIT_CANCEL);
	m_btnBmpCancel.SizeToContent();

	m_pApp->Gf_setGradientStatic01(&m_sttBmpFileListTit, &mFont[6], TRUE);
	m_pApp->Gf_setGradientStatic01(&m_sttMstRegableTit, &mFont[6], TRUE);
	m_pApp->Gf_setGradientStatic01(&m_sttSlvRegableTit, &mFont[6], TRUE);
	m_pApp->Gf_setGradientStatic01(&m_sttBmpPreview, &mFont[6], TRUE);
}

void CBmpInfo::Lf_initRegistrationPatternList() {
	DWORD dwStype;

	m_lcMstRegPattern.InsertColumn(0, _T("No"), LVCFMT_CENTER, -1, -1);
	m_lcMstRegPattern.SetColumnWidth(0, LVSCW_AUTOSIZE | LVSCW_AUTOSIZE_USEHEADER); // Index
	m_lcMstRegPattern.SetColumnWidth(0, 50);

	m_lcMstRegPattern.InsertColumn(1, _T("Pattern Name"), LVCFMT_LEFT, -1, -1);
	m_lcMstRegPattern.SetColumnWidth(1, LVSCW_AUTOSIZE | LVSCW_AUTOSIZE_USEHEADER); // Pattern Name
	m_lcMstRegPattern.SetColumnWidth(1, 350);

	dwStype = m_lcMstRegPattern.GetExtendedStyle();
	dwStype |= LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES;
	m_lcMstRegPattern.SetExtendedStyle(dwStype);

	m_lcSlvRegPattern.InsertColumn(0, _T("No"), LVCFMT_CENTER, -1, -1);
	m_lcSlvRegPattern.SetColumnWidth(0, LVSCW_AUTOSIZE | LVSCW_AUTOSIZE_USEHEADER); // Index
	m_lcSlvRegPattern.SetColumnWidth(0, 50);

	m_lcSlvRegPattern.InsertColumn(1, _T("Pattern Name"), LVCFMT_LEFT, -1, -1);
	m_lcSlvRegPattern.SetColumnWidth(1, LVSCW_AUTOSIZE | LVSCW_AUTOSIZE_USEHEADER); // Pattern Name
	m_lcSlvRegPattern.SetColumnWidth(1, 350);

	dwStype = m_lcSlvRegPattern.GetExtendedStyle();
	dwStype |= LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES;
	m_lcSlvRegPattern.SetExtendedStyle(dwStype);
}

void CBmpInfo::Lf_initTotalPatternListBmp() {
	CString strfilename;
	CString strfilepath;
	WIN32_FIND_DATA wfd;
	HANDLE hSearch;

	strfilepath.Format(_T("%s\\*.bmp"), PATH_PATTERN_BMP);
	hSearch = FindFirstFile(strfilepath, &wfd);

	if (hSearch != INVALID_HANDLE_VALUE) {
		if (wfd.dwFileAttributes != FILE_ATTRIBUTE_DIRECTORY) {
			strfilename.Format(_T("%s"), wfd.cFileName);
			m_lstBmpList.AddString(strfilename);
		}
		while (FindNextFile(hSearch, &wfd)) {
			if (wfd.dwFileAttributes != FILE_ATTRIBUTE_DIRECTORY) {
				strfilename.Format(_T("%s"), wfd.cFileName);
				m_lstBmpList.AddString(strfilename);
			}
		}
		FindClose(hSearch);
	}
}

void CBmpInfo::Lf_setPreviewArea(CRect* rc) {
	GetDlgItem(IDC_GRP_PREVIEW)->GetWindowRect(rc);
	ScreenToClient(rc);
	rc->left += 10;
	rc->top += 10;
	rc->right -= 10;
	rc->bottom -= 15;
}

void CBmpInfo::Lf_drawPatternPreview(CString pattern) {
	if (this->IsWindowVisible() == FALSE)	return;

	pattern.MakeUpper();

	CString m_bmpPath;
	CRect rc;

	Lf_setPreviewArea(&rc);
	rc.left--;
	rc.top--;
	rc.right--;
	rc.bottom--;

	m_bmpPath.Format(_T("%s\\%s"), PATH_PATTERN_BMP, pattern);
	HBITMAP hBitmap = (HBITMAP)LoadImage(AfxGetInstanceHandle(), m_bmpPath, IMAGE_BITMAP, rc.Width(), rc.Height(), LR_LOADFROMFILE | LR_CREATEDIBSECTION);
	m_picPtnPreview.SetBitmap(hBitmap);
}

void CBmpInfo::Lf_addedItemMstListControl(CString ptnName) {
	CString strIndex, strData;
	int nItemCount = 0;

	nItemCount = m_lcMstRegPattern.GetItemCount();

	POSITION pSelectItemPos = m_lcMstRegPattern.GetFirstSelectedItemPosition();
	int nItemPosition = m_lcMstRegPattern.GetNextSelectedItem(pSelectItemPos);

	// 선택된 Item의 아래 Position 위치를 가져온다.
	nItemPosition++;
	if (nItemPosition < 0) {
		nItemPosition = nItemCount;
	}

	// ITEM을 추가한다.
	strIndex.Format(_T("%d"), (nItemPosition + 1));
	m_lcMstRegPattern.InsertItem(nItemPosition, strIndex);

	// ITEM의 값을 Setting한다.
	m_lcMstRegPattern.SetItem(nItemPosition, 1, LVIF_TEXT, ptnName, 0, LVIF_STATE, 0, 0);

	// List의 Focus 및 Select 상태를 Update한다.
	m_lcMstRegPattern.SetSelectionMark(nItemPosition); // Item Select & Focus
	m_lcMstRegPattern.SetItemState(nItemPosition, LVIS_SELECTED | LVIS_FOCUSED, LVNI_SELECTED | LVNI_FOCUSED);
}

void CBmpInfo::Lf_deleteItemListControl() {
	POSITION pSelectItemPos = m_lcMstRegPattern.GetFirstSelectedItemPosition();
	int nItemPosition = m_lcMstRegPattern.GetNextSelectedItem(pSelectItemPos);

	if (nItemPosition < 0) {
		return;
	}

	m_lcMstRegPattern.DeleteItem(nItemPosition);

	if (!m_lcMstRegPattern.GetItemCount()) {
		return;
	} else {
		if (m_lcMstRegPattern.GetItemCount() <= nItemPosition)
			nItemPosition--;

		m_lcMstRegPattern.SetSelectionMark(nItemPosition); // Item Select & Focus
		m_lcMstRegPattern.SetItemState(nItemPosition, LVIS_SELECTED | LVIS_FOCUSED, LVNI_SELECTED | LVNI_FOCUSED);
		m_lcMstRegPattern.SetFocus();
	}
}

void CBmpInfo::Lf_upItemListControl() {
	POSITION pSelectItemPos = m_lcMstRegPattern.GetFirstSelectedItemPosition();
	int nItemPosition = m_lcMstRegPattern.GetNextSelectedItem(pSelectItemPos);
	if (nItemPosition < 1) {
		return;
	}

	// Item Swap
	WCHAR swapItem1[100];
	WCHAR swapItem2[100];
	int pos1, pos2;
	pos1 = nItemPosition;	// Select Item Position
	pos2 = nItemPosition - 1;	// Upper Item Position
	for (int i = 0; i < 2; i++) {
		m_lcMstRegPattern.GetItemText(pos1, i, swapItem1, 100);
		m_lcMstRegPattern.GetItemText(pos2, i, swapItem2, 100);
		m_lcMstRegPattern.SetItem(pos2, i, LVIF_TEXT, swapItem1, 0, LVIF_STATE, 0, 0);
		m_lcMstRegPattern.SetItem(pos1, i, LVIF_TEXT, swapItem2, 0, LVIF_STATE, 0, 0);
	}
	pSelectItemPos = m_lcMstRegPattern.GetFirstSelectedItemPosition();
	m_lcMstRegPattern.GetNextSelectedItem(pSelectItemPos);
	// Item Swap End

	m_lcMstRegPattern.SetSelectionMark(nItemPosition); // Item Select & Focus
	m_lcMstRegPattern.SetItemState(nItemPosition - 1, LVIS_SELECTED | LVIS_FOCUSED, LVNI_SELECTED | LVNI_FOCUSED);
	m_lcMstRegPattern.SetFocus();
}

void CBmpInfo::Lf_downItemListControl() {
	POSITION pSelectItemPos = m_lcMstRegPattern.GetFirstSelectedItemPosition();
	int nItemPosition = m_lcMstRegPattern.GetNextSelectedItem(pSelectItemPos);
	int count = m_lcMstRegPattern.GetItemCount();

	if (nItemPosition > (count - 2)) {
		return;
	}

	// Item Swap
	WCHAR swapItem1[100];
	WCHAR swapItem2[100];
	int pos1, pos2;
	pos1 = nItemPosition;	// Select Item Position
	pos2 = nItemPosition + 1;	// Upper Item Position
	for (int i = 0; i < 2; i++) {
		m_lcMstRegPattern.GetItemText(pos1, i, swapItem1, 100);
		m_lcMstRegPattern.GetItemText(pos2, i, swapItem2, 100);
		m_lcMstRegPattern.SetItem(pos2, i, LVIF_TEXT, swapItem1, 0, LVIF_STATE, 0, 0);
		m_lcMstRegPattern.SetItem(pos1, i, LVIF_TEXT, swapItem2, 0, LVIF_STATE, 0, 0);
	}
	pSelectItemPos = m_lcMstRegPattern.GetFirstSelectedItemPosition();
	m_lcMstRegPattern.GetNextSelectedItem(pSelectItemPos);
	// Item Swap End


	m_lcMstRegPattern.SetSelectionMark(nItemPosition); // Item Select & Focus
	m_lcMstRegPattern.SetItemState(nItemPosition + 1, LVIS_SELECTED | LVIS_FOCUSED, LVNI_SELECTED | LVNI_FOCUSED);
	m_lcMstRegPattern.SetFocus();
}

void CBmpInfo::Lf_updateItemNumber() {
	CString tstr;
	int nItemCount = m_lcMstRegPattern.GetItemCount();

	for (int i = 0; i < nItemCount; i++) {
		tstr.Format(_T("%d"), i + 1);
		m_lcMstRegPattern.SetItem(i, 0, LVIF_TEXT, tstr, 0, LVIF_STATE, 0, 0);
	}
}

void CBmpInfo::OnLbnSelchangeListBmpPattern() {
	CString pattern;

	if (m_lstBmpList.GetCurSel() == -1)		return;

	m_lstBmpList.GetText(m_lstBmpList.GetCurSel(), pattern);

	Lf_drawPatternPreview(pattern);
}

void CBmpInfo::OnBnClickedBtnMstAdd() {
	CString strPtnName;
	CString strMessage;

	// Total Pattern List에서 선택된 Pattern명을 가져온다.
	if (m_lstBmpList.GetCurSel() == -1) {
		AfxMessageBox(_T("Select Pattern"));
		return;
	}

	m_lstBmpList.GetText(m_lstBmpList.GetCurSel(), strPtnName);

	// Group Pattern List에 삽입한다.
	Lf_addedItemMstListControl(strPtnName);
	Lf_updateItemNumber();
}

void CBmpInfo::OnBnClickedBtnMstDel() {
	Lf_deleteItemListControl();
	Lf_updateItemNumber();
}

void CBmpInfo::OnBnClickedBtnMstUp() {
	Lf_upItemListControl();
	Lf_updateItemNumber();
}

void CBmpInfo::OnBnClickedBtnMstDown() {
	Lf_downItemListControl();
	Lf_updateItemNumber();
}

void CBmpInfo::Lf_addedItemSlvListControl(CString ptnName) {
	CString strIndex, strData;
	int nItemCount = 0;

	nItemCount = m_lcSlvRegPattern.GetItemCount();

	POSITION pSelectItemPos = m_lcSlvRegPattern.GetFirstSelectedItemPosition();
	int nItemPosition = m_lcSlvRegPattern.GetNextSelectedItem(pSelectItemPos);

	// 선택된 Item의 아래 Position 위치를 가져온다.
	nItemPosition++;
	if (nItemPosition < 0) {
		nItemPosition = nItemCount;
	}

	// ITEM을 추가한다.
	strIndex.Format(_T("%d"), (nItemPosition + 1));
	m_lcSlvRegPattern.InsertItem(nItemPosition, strIndex);

	// ITEM의 값을 Setting한다.
	m_lcSlvRegPattern.SetItem(nItemPosition, 1, LVIF_TEXT, ptnName, 0, LVIF_STATE, 0, 0);

	// List의 Focus 및 Select 상태를 Update한다.
	m_lcSlvRegPattern.SetSelectionMark(nItemPosition); // Item Select & Focus
	m_lcSlvRegPattern.SetItemState(nItemPosition, LVIS_SELECTED | LVIS_FOCUSED, LVNI_SELECTED | LVNI_FOCUSED);
}

void CBmpInfo::Lf_deleteItemSlvListControl() {
	POSITION pSelectItemPos = m_lcSlvRegPattern.GetFirstSelectedItemPosition();
	int nItemPosition = m_lcSlvRegPattern.GetNextSelectedItem(pSelectItemPos);

	if (nItemPosition < 0) {
		return;
	}

	m_lcSlvRegPattern.DeleteItem(nItemPosition);

	if (!m_lcMstRegPattern.GetItemCount()) {
		return;
	} else {
		if (m_lcSlvRegPattern.GetItemCount() <= nItemPosition)
			nItemPosition--;

		m_lcSlvRegPattern.SetSelectionMark(nItemPosition); // Item Select & Focus
		m_lcSlvRegPattern.SetItemState(nItemPosition, LVIS_SELECTED | LVIS_FOCUSED, LVNI_SELECTED | LVNI_FOCUSED);
		m_lcSlvRegPattern.SetFocus();
	}
}

void CBmpInfo::Lf_upItemSlvListControl() {
	POSITION pSelectItemPos = m_lcSlvRegPattern.GetFirstSelectedItemPosition();
	int nItemPosition = m_lcSlvRegPattern.GetNextSelectedItem(pSelectItemPos);
	if (nItemPosition < 1) {
		return;
	}

	// Item Swap
	WCHAR swapItem1[100];
	WCHAR swapItem2[100];
	int pos1, pos2;
	pos1 = nItemPosition;	// Select Item Position
	pos2 = nItemPosition - 1;	// Upper Item Position
	for (int i = 0; i < 2; i++) {
		m_lcSlvRegPattern.GetItemText(pos1, i, swapItem1, 100);
		m_lcSlvRegPattern.GetItemText(pos2, i, swapItem2, 100);
		m_lcSlvRegPattern.SetItem(pos2, i, LVIF_TEXT, swapItem1, 0, LVIF_STATE, 0, 0);
		m_lcSlvRegPattern.SetItem(pos1, i, LVIF_TEXT, swapItem2, 0, LVIF_STATE, 0, 0);
	}
	pSelectItemPos = m_lcSlvRegPattern.GetFirstSelectedItemPosition();
	m_lcSlvRegPattern.GetNextSelectedItem(pSelectItemPos);
	// Item Swap End

	m_lcSlvRegPattern.SetSelectionMark(nItemPosition); // Item Select & Focus
	m_lcSlvRegPattern.SetItemState(nItemPosition - 1, LVIS_SELECTED | LVIS_FOCUSED, LVNI_SELECTED | LVNI_FOCUSED);
	m_lcSlvRegPattern.SetFocus();
}

void CBmpInfo::Lf_downItemSlvListControl() {
	POSITION pSelectItemPos = m_lcSlvRegPattern.GetFirstSelectedItemPosition();
	int nItemPosition = m_lcSlvRegPattern.GetNextSelectedItem(pSelectItemPos);
	int count = m_lcSlvRegPattern.GetItemCount();

	if (nItemPosition > (count - 2)) {
		return;
	}

	// Item Swap
	WCHAR swapItem1[100];
	WCHAR swapItem2[100];
	int pos1, pos2;
	pos1 = nItemPosition;	// Select Item Position
	pos2 = nItemPosition + 1;	// Upper Item Position
	for (int i = 0; i < 2; i++) {
		m_lcSlvRegPattern.GetItemText(pos1, i, swapItem1, 100);
		m_lcSlvRegPattern.GetItemText(pos2, i, swapItem2, 100);
		m_lcSlvRegPattern.SetItem(pos2, i, LVIF_TEXT, swapItem1, 0, LVIF_STATE, 0, 0);
		m_lcSlvRegPattern.SetItem(pos1, i, LVIF_TEXT, swapItem2, 0, LVIF_STATE, 0, 0);
	}
	pSelectItemPos = m_lcSlvRegPattern.GetFirstSelectedItemPosition();
	m_lcSlvRegPattern.GetNextSelectedItem(pSelectItemPos);

	// Item Swap End


	m_lcSlvRegPattern.SetSelectionMark(nItemPosition); // Item Select & Focus
	m_lcSlvRegPattern.SetItemState(nItemPosition + 1, LVIS_SELECTED | LVIS_FOCUSED, LVNI_SELECTED | LVNI_FOCUSED);
	m_lcSlvRegPattern.SetFocus();
}

void CBmpInfo::Lf_updateSlvItemNumber() {
	CString tstr;
	int nItemCount = m_lcSlvRegPattern.GetItemCount();

	for (int i = 0; i < nItemCount; i++) {
		tstr.Format(_T("%d"), i + 1);
		m_lcSlvRegPattern.SetItem(i, 0, LVIF_TEXT, tstr, 0, LVIF_STATE, 0, 0);
	}
}

void CBmpInfo::OnBnClickedBtnSlvAdd() {
	CString strPtnName;
	CString strMessage;

	// Total Pattern List에서 선택된 Pattern명을 가져온다.
	if (m_lstBmpList.GetCurSel() == -1) {
		AfxMessageBox(_T("Select Pattern"));
		return;
	}

	m_lstBmpList.GetText(m_lstBmpList.GetCurSel(), strPtnName);

	// Group Pattern List에 삽입한다.
	Lf_addedItemSlvListControl(strPtnName);
	Lf_updateSlvItemNumber();
}

void CBmpInfo::OnBnClickedBtnSlvDel() {
	Lf_deleteItemSlvListControl();
	Lf_updateSlvItemNumber();
}

void CBmpInfo::OnBnClickedBtnSlvUp() {
	Lf_upItemSlvListControl();
	Lf_updateSlvItemNumber();
}

void CBmpInfo::OnBnClickedBtnSlvDown() {
	Lf_downItemSlvListControl();
	Lf_updateSlvItemNumber();
}

BOOL CBmpInfo::Lf_setBMPDownloadToPG(int nID) {
	BOOL bRet = TRUE;

	BITMAPFILEHEADER bmpHeader;
	int	nHorResol, nVerResol;
	int	bmpTotCount = 0, bmpIndex = 0, size = 0;
	int nBmpItemCnt = 0;
	int i = 0;
	CString filename;
	CString filepath, resizefilepath;
	CString sdata;
	CString ptnstring;
	CString strBmpFileCnt = _T("");
	int bmpFileCnt = 0;
	int m_nTarget = 0;

	// BMP Total Count 개수를 구한다.
	if (nID == 0)	nBmpItemCnt = m_lcMstRegPattern.GetItemCount();
	else			nBmpItemCnt = m_lcSlvRegPattern.GetItemCount();

	bmpFileCnt = nBmpItemCnt;

	// BMP Download
	for (i = 0; i < nBmpItemCnt; i++) {
		if (nID == 0) {
			nHorResol = lpModelInfo->m_nOddHorActive;
			nVerResol = lpModelInfo->m_nOddVerActive;
			filename.Format(_T("%s"), m_lcMstRegPattern.GetItemText(bmpIndex, 1));
			filename.MakeUpper();
			strBmpFileCnt.Format(_T("%d/%d"), bmpIndex, bmpFileCnt);
			GetDlgItem(IDC_STT_PERCENT)->SetWindowText(strBmpFileCnt);
			m_nTarget = BMP_TARGET_MASTER;
		} else {
			nHorResol = lpModelInfo->m_nEvenHorActive;
			nVerResol = lpModelInfo->m_nEvenVerActive;
			filename.Format(_T("%s"), m_lcSlvRegPattern.GetItemText(bmpIndex, 1));
			filename.MakeUpper();
			strBmpFileCnt.Format(_T("%d/%d"), bmpIndex, bmpFileCnt);
			GetDlgItem(IDC_STT_PERCENT)->SetWindowText(strBmpFileCnt);
			m_nTarget = BMP_TARGET_SLAVE;
		}

		Lf_drawPatternPreview(filename);

		CString sdata;
		sdata.Format(_T("BMP Download - %s"), filename);

		if (nID == 0)
			sdata.Format(_T("Master Channel Upload %s File..."), filename);
		else
			sdata.Format(_T("Slave Channel Upload %s File..."), filename);

		m_sttStatusBar.SetWindowText(sdata);

		m_pApp->Gf_writeMLog(_T("BMP File Dowlload"), sdata.GetBuffer(0));

		// BMP File의 경로를 가져온다.
		filepath.Format(_T(".\\Pattern\\BMP\\%s"), filename);

		////////////////////////////////////////////////////////////////
		// BMP를 해상도에 맞춰 사이즈 변경하고 새 파일로 저장한다.
		DeleteFile(resizefilepath);	// 동일한 파일이 있으면 삭제한다.

		resizefilepath.Format(_T(".\\Pattern\\BMP\\%s_%d_%d.~bmp"), filename, nHorResol, nVerResol);

		CxImage* m_pImage;
		m_pImage = new CxImage;
		m_pImage->Load(filepath, CXIMAGE_FORMAT_BMP);
		m_pImage->Resample(nHorResol, nVerResol);
		m_pImage->Save(resizefilepath, CXIMAGE_FORMAT_BMP);
		m_pImage->Destroy();

		// BMP File을 Read하여 Size를 가져온다.
		HANDLE fd = CreateFile(resizefilepath, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
		if (fd < 0) {
			continue;
		}

		DWORD len;
		ReadFile(fd, (LPSTR)&bmpHeader, sizeof(bmpHeader), &len, NULL);
		CloseHandle(fd);

		// BMP Download에 필요한 구제체 정보를 저장한다.
		m_pApp->m_pBmpMod->lpBmpDownInfo->m_nBmpIndex = bmpIndex;
		m_pApp->m_pBmpMod->lpBmpDownInfo->m_sBmpFileName = filename;
		m_pApp->m_pBmpMod->lpBmpDownInfo->m_sBmpFilePath = resizefilepath;
		m_pApp->m_pBmpMod->lpBmpDownInfo->m_nBmpFileSize = bmpHeader.bfSize;
		m_pApp->m_pBmpMod->lpBmpDownInfo->m_nLcmHActive = nHorResol;
		m_pApp->m_pBmpMod->lpBmpDownInfo->m_nLcmVActive = nVerResol;
		m_pApp->m_pBmpMod->lpBmpDownInfo->m_pProgress = &m_progBmpUpload;
		m_pApp->m_pBmpMod->lpBmpDownInfo->m_nPercentage = &m_sttPercentage;

		bRet = m_pApp->m_pBmpMod->Gf_setBmpDownload(m_pApp->m_actGroup, m_nTarget, nID, i);
		if (bRet == FALSE) {
			AfxMessageBox(_T("BMP DOWNLOAD FAIL !"));
			DeleteFile(resizefilepath);
			break;
		}

		////////////////////////////////////////////////////////////////
		// BMP Download가 완료되면 임시로 생성된 파일을 삭제한다.
		DeleteFile(resizefilepath);
		/////////////////////////////////////////////////////////////

		Lf_setDoncheck(nID);

		bmpIndex++;

		delayMs(500);
	}

	m_sttStatusBar.SetWindowText(_T("BMP File Upload Complete"));
	return bRet;
}

void CBmpInfo::OnBnClickedBtnMstStart() {
	if (m_lcMstRegPattern.GetItemCount() == 0) {
		AfxMessageBox(_T("Empty Master Registration List"));
		return;
	} else {
		GetDlgItem(IDC_BTN_MST_START)->EnableWindow(FALSE);
		GetDlgItem(IDC_BTN_SLV_START)->EnableWindow(FALSE);
		GetDlgItem(IDC_BTN_MSTSLV_START)->EnableWindow(FALSE);

		m_pApp->m_pCommand->Gf_initDDRMemory(m_pApp->m_actGroup, 0);
		delayMs(1000);//ddr초기화 후 최대 1초 기다려 준다. 

		Lf_setBMPDownloadToPG(0);

		GetDlgItem(IDC_BTN_MST_START)->EnableWindow(TRUE);
		GetDlgItem(IDC_BTN_SLV_START)->EnableWindow(TRUE);
		GetDlgItem(IDC_BTN_MSTSLV_START)->EnableWindow(TRUE);
	}
}

void CBmpInfo::OnBnClickedBtnSlvStart() {
	if (m_lcSlvRegPattern.GetItemCount() == 0) {
		AfxMessageBox(_T("Empty Slave Registration List"));
		return;
	} else {
		GetDlgItem(IDC_BTN_MST_START)->EnableWindow(FALSE);
		GetDlgItem(IDC_BTN_SLV_START)->EnableWindow(FALSE);
		GetDlgItem(IDC_BTN_MSTSLV_START)->EnableWindow(FALSE);

		m_pApp->m_pCommand->Gf_initDDRMemory(m_pApp->m_actGroup, 1);
		delayMs(1000);//ddr초기화 후 최대 1초 기다려 준다.

		Lf_setBMPDownloadToPG(1);

		GetDlgItem(IDC_BTN_MST_START)->EnableWindow(TRUE);
		GetDlgItem(IDC_BTN_SLV_START)->EnableWindow(TRUE);
		GetDlgItem(IDC_BTN_MSTSLV_START)->EnableWindow(TRUE);
	}
}

void CBmpInfo::Lf_setDoncheck(int channel) {
	CString sdata = _T("");

	for (int i = 0; i < MAX_MAIN; i++) {
		sdata.Format(_T("Main%02d"), i + 1);
		if (channel == 0) {
			if ((lpWorkInfo->m_nBmpRawDoneCheck[i] == TRUE) && (lpWorkInfo->m_nMainEthConnect[m_pApp->m_actGroup][i] != 0)) {
				m_psttBmpStatusMst[i]->SetWindowText(_T("OK"));
				m_pApp->Gf_writeMLog(_T("Master Done Check OK : "), sdata.GetBuffer(0));
			} else if ((lpWorkInfo->m_nBmpRawDoneCheck[i] == FALSE) && (lpWorkInfo->m_nMainEthConnect[m_pApp->m_actGroup][i] != 0)) {
				m_psttBmpStatusMst[i]->SetWindowText(_T("FAIL"));
				m_pApp->Gf_writeMLog(_T("Master Done Check NG : "), sdata.GetBuffer(0));
			} else {
				m_psttBmpStatusMst[i]->SetWindowText(_T("Ready"));
			}
		} else {
			if ((lpWorkInfo->m_nBmpRawDoneCheck[i] == TRUE) && (lpWorkInfo->m_nMainEthConnect[m_pApp->m_actGroup][i] != 0)) {
				m_psttBmpStatusSlv[i]->SetWindowText(_T("OK"));
				m_pApp->Gf_writeMLog(_T("Slave Done Check OK : "), sdata.GetBuffer(0));
			} else if ((lpWorkInfo->m_nBmpRawDoneCheck[i] == FALSE) && (lpWorkInfo->m_nMainEthConnect[m_pApp->m_actGroup][i] != 0)) {
				m_psttBmpStatusSlv[i]->SetWindowText(_T("FAIL"));
				m_pApp->Gf_writeMLog(_T("Slave Done Check NG : "), sdata.GetBuffer(0));
			} else {
				m_psttBmpStatusSlv[i]->SetWindowText(_T("Ready"));
			}
		}
	}
}

void CBmpInfo::OnPaint() {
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

HBRUSH CBmpInfo::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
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
		if (pWnd->GetDlgCtrlID() == IDC_STT_BMP_DOWNLOAD_TITLE) {
			pDC->SetBkColor(COLOR_PRIMARY_DARK);
			pDC->SetTextColor(COLOR_WHITE);
			return mBrush[COLOR_IDX_PRIMARY_DARK];
		}

		if ((pWnd->GetDlgCtrlID() == IDC_STT_IND_BG_M1) || (pWnd->GetDlgCtrlID() == IDC_STT_IND_BG_M2) || (pWnd->GetDlgCtrlID() == IDC_STT_IND_BG_M3)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_IND_BG_M4) || (pWnd->GetDlgCtrlID() == IDC_STT_IND_BG_M5) || (pWnd->GetDlgCtrlID() == IDC_STT_IND_BG_M6)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_IND_BG_M7) || (pWnd->GetDlgCtrlID() == IDC_STT_IND_BG_M8) || (pWnd->GetDlgCtrlID() == IDC_STT_IND_BG_M9)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_IND_BG_M10)) {
			pDC->SetBkColor(RGB(224, 224, 224));
			pDC->SetTextColor(COLOR_BLACK);
			return mBrush[COLOR_IDX_GRAY224];
		}

		if (pWnd->GetDlgCtrlID() == IDC_STT_STATUS) {
			pDC->SetBkColor(COLOR_PRIMARY_LIGHT);
			pDC->SetTextColor(COLOR_WHITE);
			return mBrush[COLOR_IDX_PRIMARY_LIGHT];
		}
		break;
	}
	return hbr;
}

void CBmpInfo::OnBnClickedCancel() {
	CDialog::OnCancel();
}

void CBmpInfo::OnBnClickedBtnMstslvStart() {
	OnBnClickedBtnMstStart();
	delayMs(10);
	OnBnClickedBtnSlvStart();
}


