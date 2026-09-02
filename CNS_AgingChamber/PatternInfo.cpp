// PatternInfo.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "PatternInfo.h"
#include "MessageError.h"

// CPatternInfo 대화 상자입니다.

IMPLEMENT_DYNAMIC(CPatternInfo, CDialog)

CPatternInfo::CPatternInfo(CWnd* pParent /*=NULL*/)
	: CDialog(CPatternInfo::IDD, pParent) {

}

CPatternInfo::~CPatternInfo() {}

void CPatternInfo::DoDataExchange(CDataExchange* pDX) {
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_LST_PTN_GROUP_LIST, m_lstPtnGroupList);
	DDX_Control(pDX, IDC_LST_PTN_REGPTN_LIST, m_lstPtnRegptnList);
	DDX_Control(pDX, IDC_LST_PTN_PATTERN_LIST, m_lstPtnPatternList);
	DDX_Control(pDX, IDC_PIC_PTN_PTNPREVIEW, m_picPtnPatternPreview);

	// 	DDX_Control(pDX, IDC_BTN_PTN_NEWGROUP, m_btnPtnNewGroup);
	// 	DDX_Control(pDX, IDC_BTN_PTN_DELETEGROUP, m_btnPtnDelGroup);
	// 	DDX_Control(pDX, IDC_BTN_PTN_RELOAD, m_btnPtnGroupReload);
	// 	DDX_Control(pDX, IDC_BTN_PTN_MAIN, m_btnPtnMain);
	// 	DDX_Control(pDX, IDC_BTN_PTN_ADDPATTERN, m_btnPtnAddPattern);
	// 	DDX_Control(pDX, IDC_BTN_PTN_DELPATTERN, m_btnPtnDelPattern);
	// 	DDX_Control(pDX, IDC_BTN_PTN_UPPATTERN, m_btnPtnUpPattern);
	// 	DDX_Control(pDX, IDC_BTN_PTN_DOWNPATTERN, m_btnPtnDownPattern);
	DDX_Control(pDX, IDC_STT_PTN_GROUP_TIT, m_sttPtnGrpListTit);
	DDX_Control(pDX, IDC_STT_PTN_REGPTN_TIT, m_sttRegisterableListTit);
	DDX_Control(pDX, IDC_STT_PTN_PATTERN_TIT, m_sttPtnListTit);
	DDX_Control(pDX, IDC_BTN_PTN_MAIN, m_btnMain);
}


BEGIN_MESSAGE_MAP(CPatternInfo, CDialog)
	ON_WM_DESTROY()
	ON_LBN_SELCHANGE(IDC_LST_PTN_GROUP_LIST, &CPatternInfo::OnLbnSelchangeLstPtnGroupList)
	ON_LBN_SELCHANGE(IDC_LST_PTN_REGPTN_LIST, &CPatternInfo::OnLbnSelchangeLstPtnRegptnList)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_PTN_ADDPATTERN, &CPatternInfo::OnBnClickedBtnPtnAddpattern)
	ON_BN_CLICKED(IDC_BTN_PTN_DELPATTERN, &CPatternInfo::OnBnClickedBtnPtnDelpattern)
	ON_BN_CLICKED(IDC_BTN_PTN_UPPATTERN, &CPatternInfo::OnBnClickedBtnPtnUppattern)
	ON_BN_CLICKED(IDC_BTN_PTN_DOWNPATTERN, &CPatternInfo::OnBnClickedBtnPtnDownpattern)
	ON_LBN_SELCHANGE(IDC_LST_PTN_PATTERN_LIST, &CPatternInfo::OnLbnSelchangeLstPtnPatternList)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BTN_PTN_MAIN, &CPatternInfo::OnBnClickedBtnPtnMain)
	ON_BN_CLICKED(IDC_BTN_PTN_NEWGROUP, &CPatternInfo::OnBnClickedBtnPtnNewgroup)
	ON_BN_CLICKED(IDC_BTN_PTN_DELETEGROUP, &CPatternInfo::OnBnClickedBtnPtnDeletegroup)
	ON_BN_CLICKED(IDC_BTN_PTN_RELOAD, &CPatternInfo::OnBnClickedBtnPtnReload)
END_MESSAGE_MAP()


// CPatternInfo 메시지 처리기입니다.

BOOL CPatternInfo::OnInitDialog() {
	CDialog::OnInitDialog();

	m_pApp->Gf_writeMLog("[Pattern Information]", "Dialog Open");

	Lf_initFontset();
	Lf_initColorBrush();
	Lf_initDesing();
	Lf_initPatternArea();

	Lf_initPatternGroupList();
	Lf_initRegPatternListLogical();
	//	Lf_initRegPatternListBMP();


	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CPatternInfo::OnDestroy() {
	CDialog::OnDestroy();


	for (int i = 0; i < COLOR_IDX_MAX; i++)		mBrush[i].DeleteObject();
	for (int i = 0; i < FONT_IDX_MAX; i++)		mFont[i].DeleteObject();
}

void CPatternInfo::Lf_initDesing() {
	m_pApp->Gf_setGradientStatic01(&m_sttPtnGrpListTit, &mFont[2], TRUE);
	m_pApp->Gf_setGradientStatic01(&m_sttRegisterableListTit, &mFont[2], TRUE);
	m_pApp->Gf_setGradientStatic01(&m_sttPtnListTit, &mFont[2], TRUE);

	m_btnMain.LoadBitmaps(IDB_BIT_CANCEL, IDB_BIT_CANCEL_F, IDB_BIT_CANCEL, IDB_BIT_CANCEL);
	m_btnMain.SizeToContent();

}

void CPatternInfo::Lf_initFontset() {
	mFont[0].CreateFont(150, 70, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[1].CreateFont(44, 20, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_STT_PTN_TITLE)->SetFont(&mFont[1]);

	mFont[2].CreateFont(26, 12, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_STT_PTN_GROUP_TIT)->SetFont(&mFont[2]);
	GetDlgItem(IDC_STT_PTN_REGPTN_TIT)->SetFont(&mFont[2]);
	GetDlgItem(IDC_STT_PTN_PATTERN_TIT)->SetFont(&mFont[2]);
	GetDlgItem(IDC_EDT_CREATE_NEW_GROUP)->SetFont(&mFont[2]);

	mFont[3].CreateFont(24, 10, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_LST_PTN_GROUP_LIST)->SetFont(&mFont[3]);
	GetDlgItem(IDC_LST_PTN_REGPTN_LIST)->SetFont(&mFont[3]);
	GetDlgItem(IDC_LST_PTN_PATTERN_LIST)->SetFont(&mFont[3]);

	mFont[4].CreateFont(19, 8, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_BTN_PTN_NEWGROUP)->SetFont(&mFont[4]);
	GetDlgItem(IDC_BTN_PTN_DELETEGROUP)->SetFont(&mFont[4]);
	GetDlgItem(IDC_BTN_PTN_RELOAD)->SetFont(&mFont[4]);
	GetDlgItem(IDC_BTN_PTN_ADDPATTERN)->SetFont(&mFont[4]);
	GetDlgItem(IDC_BTN_PTN_DELPATTERN)->SetFont(&mFont[4]);
	GetDlgItem(IDC_BTN_PTN_UPPATTERN)->SetFont(&mFont[4]);
	GetDlgItem(IDC_BTN_PTN_DOWNPATTERN)->SetFont(&mFont[4]);

	mFont[5].CreateFont(16, 7, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
}

void CPatternInfo::Lf_initColorBrush() {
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

void CPatternInfo::Lf_getPreviewArea(CRect* rc) {
	GetDlgItem(IDC_GRP_PTN_PREVIEW)->GetWindowRect(rc);
	ScreenToClient(rc);
	rc->left += 10;
	rc->top += 20;
	rc->right -= 10;
	rc->bottom -= 10;
}

void CPatternInfo::Lf_initPatternArea() {
	CRect rcLCD;
	CRect rctmp, rcFrame;

	// Pic Preview의 배치
	CRect rc;
	Lf_getPreviewArea(&rc);
	m_picPtnPatternPreview.MoveWindow(rc);

	// 제품의 해상도 설정
	rcLCD.top = 0;
	rcLCD.left = 0;
	rcLCD.right = 1919;
	rcLCD.bottom = 1079;

	// Preview 영역 설정
	m_picPtnPatternPreview.GetWindowRect(rcFrame);
	ScreenToClient(rcFrame);

	// Preview 영역 초기화
	m_pApp->m_pPattern->InitPatternRect(GetDC(), rcLCD, rcFrame);
	m_pApp->m_pPattern->InitPatternPath(PATH_PATTERN_LOGICAL);
	m_pApp->m_pPattern->InitBmpPatternPath(PATH_PATTERN_BMP);
}

void CPatternInfo::Lf_initPatternGroupList() {
	CString compStr;
	CString strfilename;
	CString strfilepath;
	WIN32_FIND_DATA wfd;
	HANDLE hSearch;

	strfilepath.Format(_T("%s\\*.ptg"), PATH_PATTERN_GROUP);
	hSearch = FindFirstFile(strfilepath, &wfd);

	m_lstPtnGroupList.ResetContent();
	m_lstPtnGroupList.AddString(_T("SSA(10MS)"));
	m_lstPtnGroupList.AddString(_T("SSA(30MS)"));
	if (hSearch != INVALID_HANDLE_VALUE) {
		if (wfd.dwFileAttributes != FILE_ATTRIBUTE_DIRECTORY) {
			strfilename.Format(_T("%s"), wfd.cFileName);
			strfilename = strfilename.Mid(0, strfilename.GetLength() - 4);
			compStr = strfilename;
			compStr.MakeUpper();
			if (compStr != _T("SSA")) {
				m_lstPtnGroupList.AddString(strfilename);
			}
		}
		while (FindNextFile(hSearch, &wfd)) {
			if (wfd.dwFileAttributes != FILE_ATTRIBUTE_DIRECTORY) {
				strfilename.Format(_T("%s"), wfd.cFileName);
				strfilename = strfilename.Mid(0, strfilename.GetLength() - 4);
				compStr = strfilename;
				compStr.MakeUpper();
				if (compStr != _T("SSA")) {
					m_lstPtnGroupList.AddString(strfilename);
				}
			}
		}
		FindClose(hSearch);
	}
}

void CPatternInfo::Lf_initRegPatternListLogical() {
	CString strfilename;
	CString strfilepath;
	WIN32_FIND_DATA wfd;
	HANDLE hSearch;

	strfilepath.Format(_T("%s\\*.pdb"), PATH_PATTERN_LOGICAL);
	hSearch = FindFirstFile(strfilepath, &wfd);

	if (hSearch != INVALID_HANDLE_VALUE) {
		if (wfd.dwFileAttributes != FILE_ATTRIBUTE_DIRECTORY) {
			strfilename.Format(_T("%s"), wfd.cFileName);
			strfilename = strfilename.Mid(0, strfilename.GetLength() - 4);
			m_lstPtnRegptnList.AddString(strfilename);
		}
		while (FindNextFile(hSearch, &wfd)) {
			if (wfd.dwFileAttributes != FILE_ATTRIBUTE_DIRECTORY) {
				strfilename.Format(_T("%s"), wfd.cFileName);
				strfilename = strfilename.Mid(0, strfilename.GetLength() - 4);
				m_lstPtnRegptnList.AddString(strfilename);
			}
		}
		FindClose(hSearch);
	}
}

void CPatternInfo::Lf_initRegPatternListBMP() {
	CString strfilename;
	CString strfilepath;
	WIN32_FIND_DATA wfd;
	HANDLE hSearch;

	strfilepath.Format(_T("%s\\*.bmp"), PATH_PATTERN_BMP);
	hSearch = FindFirstFile(strfilepath, &wfd);

	if (hSearch != INVALID_HANDLE_VALUE) {
		if (wfd.dwFileAttributes != FILE_ATTRIBUTE_DIRECTORY) {
			strfilename.Format(_T("%s"), wfd.cFileName);
			m_lstPtnRegptnList.AddString(strfilename);
		}
		while (FindNextFile(hSearch, &wfd)) {
			if (wfd.dwFileAttributes != FILE_ATTRIBUTE_DIRECTORY) {
				strfilename.Format(_T("%s"), wfd.cFileName);
				m_lstPtnRegptnList.AddString(strfilename);
			}
		}
		FindClose(hSearch);
	}
}

void CPatternInfo::Lf_drawPatternPreview(CString pattern) {
	if (this->IsWindowVisible() == FALSE)	return;

	/* Preview 영역 */
	CRect rc;
	Lf_getPreviewArea(&rc);

	/* 이전 패턴 지우기 */
	CBrush brush;
	brush.CreateSolidBrush(RGB(252, 249, 252));
	GetDC()->FillRect(rc, &brush);

	/* Draw */
	pattern.MakeUpper();
	if (pattern.Right(4) == _T(".BMP")) {
		CString m_bmpPath;
		m_bmpPath.Format(_T("%s\\%s"), PATH_PATTERN_BMP, pattern);
		HBITMAP hBitmap = (HBITMAP)LoadImage(AfxGetInstanceHandle(), m_bmpPath, IMAGE_BITMAP, rc.Width(), rc.Height(), LR_LOADFROMFILE | LR_CREATEDIBSECTION);
		m_picPtnPatternPreview.SetBitmap(hBitmap);
	} else {
		m_pApp->m_pPattern->drawPattern(pattern);
	}
}

void CPatternInfo::Lf_loadPatternList(CString patternGroup) {
	CString iniFileName;
	CString patternName;
	CString skey;
	int index = 0;

	iniFileName.Format(_T("%s\\%s.ptg"), PATH_PATTERN_GROUP, patternGroup);

	m_lstPtnPatternList.ResetContent();
	while (true) {
		skey.Format(_T("%d"), index);
		Read_ProfileString(iniFileName, _T("PATTERN LIST"), skey, &patternName);
		if (patternName.GetLength() == 0)	break;

		m_lstPtnPatternList.AddString(patternName);
		index++;
	}
}

void CPatternInfo::OnLbnSelchangeLstPtnGroupList() {

	int index;
	CString patternGroup;

	index = m_lstPtnGroupList.GetCurSel();
	if (index == -1)	return;

	m_lstPtnGroupList.GetText(index, patternGroup);
	if (patternGroup == _T("SSA(10MS)") || patternGroup == _T("SSA(30MS)")) {
		m_lstPtnRegptnList.EnableWindow(FALSE);
		m_lstPtnPatternList.EnableWindow(FALSE);
		// 		m_btnPtnDelGroup.EnableWindow(FALSE);
		// 		m_btnPtnAddPattern.EnableWindow(FALSE);
		// 		m_btnPtnDelPattern.EnableWindow(FALSE);
		// 		m_btnPtnUpPattern.EnableWindow(FALSE);
		// 		m_btnPtnDownPattern.EnableWindow(FALSE);

		m_lstPtnPatternList.ResetContent();
		m_lstPtnPatternList.AddString(_T("WHITE"));
		m_lstPtnPatternList.AddString(_T("BLACK"));
	} else {
		m_lstPtnRegptnList.EnableWindow(TRUE);
		m_lstPtnPatternList.EnableWindow(TRUE);
		// 		m_btnPtnDelGroup.EnableWindow(TRUE);
		// 		m_btnPtnAddPattern.EnableWindow(TRUE);
		// 		m_btnPtnDelPattern.EnableWindow(TRUE);
		// 		m_btnPtnUpPattern.EnableWindow(TRUE);
		// 		m_btnPtnDownPattern.EnableWindow(TRUE);
		Lf_loadPatternList(patternGroup);
	}
}

void CPatternInfo::OnLbnSelchangeLstPtnRegptnList() {

	int index;
	CString pattern;

	index = m_lstPtnRegptnList.GetCurSel();
	if (index == -1)	return;

	m_lstPtnRegptnList.GetText(index, pattern);

	Lf_drawPatternPreview(pattern);

	m_pApp->m_pCommand->Gf_setPGInfoPatternName(m_pApp->m_actGroup, pattern);
}

HBRUSH CPatternInfo::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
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
		if (pWnd->GetDlgCtrlID() == IDC_STT_PTN_TITLE) {
			pDC->SetBkColor(COLOR_PRIMARY_DARK);
			pDC->SetTextColor(COLOR_WHITE);
			return mBrush[COLOR_IDX_PRIMARY_DARK];
		}

		break;
	}
	return hbr;
}

void CPatternInfo::OnBnClickedBtnPtnAddpattern() {

	CString strPtnName;
	CString strMessage;

	// Total Pattern List에서 선택된 Pattern명을 가져온다.
	if (m_lstPtnRegptnList.GetCurSel() == -1) {
		CMessageError err_dlg;
		err_dlg.m_strEMessage.Format(_T("Select Registerable Pattern !!"));
		err_dlg.DoModal();
		return;
	}

	if (m_lstPtnGroupList.GetCurSel() == -1) {
		CMessageError err_dlg;
		err_dlg.m_strEMessage.Format(_T("Select Pattern Group List !!"));
		err_dlg.DoModal();
		return;
	}

	m_lstPtnRegptnList.GetText(m_lstPtnRegptnList.GetCurSel(), strPtnName);

	// Group Pattern List에 삽입한다.
	Lf_addedItemListControl(strPtnName);

	// Pattern List를 저장한다.
	Lf_savePatternList();
}

void CPatternInfo::OnBnClickedBtnPtnDelpattern() {

	if (Lf_deleteItemListControl() < 0) {
		CMessageError err_dlg;
		err_dlg.m_strEMessage.Format(_T("No item selected !!"));
		err_dlg.DoModal();
		return;
	}
	// Pattern List를 저장한다.
	Lf_savePatternList();
}

void CPatternInfo::OnBnClickedBtnPtnUppattern() {

	if (m_lstPtnPatternList.GetCurSel() == -1) {
		CMessageError err_dlg;
		err_dlg.m_strEMessage.Format(_T("Select Pattern !!"));
		err_dlg.DoModal();
		return;
	}

	Lf_upItemListControl();

	// Pattern List를 저장한다.
	Lf_savePatternList();
}

void CPatternInfo::OnBnClickedBtnPtnDownpattern() {

	if (m_lstPtnPatternList.GetCurSel() == -1) {
		CMessageError err_dlg;
		err_dlg.m_strEMessage.Format(_T("Select Pattern !!"));
		err_dlg.DoModal();
		return;
	}

	Lf_downItemListControl();

	// Pattern List를 저장한다.
	Lf_savePatternList();
}

void CPatternInfo::Lf_savePatternList() {
	CString iniFileName;
	CString patternName;
	CString skey;
	int index = 0;

	// Pattern Group 이름을 가져온다.
	CString patternGroup;
	m_lstPtnGroupList.GetText(m_lstPtnGroupList.GetCurSel(), patternGroup);

	// Pattern List를 저장할때 이전 Data는 삭제한다.
	iniFileName.Format(_T("%s\\%s.ptg"), PATH_PATTERN_GROUP, patternGroup);
	DeleteFile(iniFileName);

	for (index = 0; index < m_lstPtnPatternList.GetCount(); index++) {
		skey.Format(_T("%d"), index);
		m_lstPtnPatternList.GetText(index, patternName);
		Write_ProfileString(iniFileName, _T("PATTERN LIST"), skey, patternName);
	}
}

void CPatternInfo::Lf_addedItemListControl(CString patternName) {
	int sel_index;

	sel_index = m_lstPtnPatternList.InsertString(m_lstPtnPatternList.GetCurSel(), patternName) + 1;
	m_lstPtnPatternList.SetCurSel(sel_index);
}

int CPatternInfo::Lf_deleteItemListControl() {
	int sel_index;

	// 선택된 패턴 인덱스를 가져온다.
	sel_index = m_lstPtnPatternList.GetCurSel();

	// Pattern이 선택되지 않으면 삭제되지 않도록 한다.
	if (sel_index == -1)
		return -1;

	// 선택된 Index를 삭제한다.
	m_lstPtnPatternList.DeleteString(sel_index);

	// 커서 삭제된 Index위치를 선택하도록 한다.
	m_lstPtnPatternList.SetCurSel(sel_index);

	// 마지막 Pattern을 삭제했을 경우에는 마지막 Pattern이 선택되도 한다.
	sel_index = m_lstPtnPatternList.GetCurSel();
	if (sel_index == -1) {
		m_lstPtnPatternList.SetCurSel(m_lstPtnPatternList.GetCount() - 1);
	}

	return TRUE;
}

void CPatternInfo::Lf_upItemListControl() {
	int sel_index;
	CString strPtn1st, strPtn2nd;

	// 선택된 Pattern의 Index를 가져온다.
	sel_index = m_lstPtnPatternList.GetCurSel();

	// 첫번째 Pattern일 경우 Return한다.
	if (sel_index == 0)	return;

	// SWAP할 2개의 Pattern Name을 가져온다.
	m_lstPtnPatternList.GetText(sel_index, strPtn1st);
	m_lstPtnPatternList.GetText(sel_index - 1, strPtn2nd);

	// SWAP할 2개의 Pattern Name을 삭제한다.
	m_lstPtnPatternList.DeleteString(sel_index);
	m_lstPtnPatternList.DeleteString(sel_index - 1);

	// SWAP할 2개의 Pattern Name을 추가한다.
	m_lstPtnPatternList.InsertString(sel_index - 1, strPtn2nd);
	m_lstPtnPatternList.InsertString(sel_index - 1, strPtn1st);

	// 이동된 Pattern을 선택하도록 한다.
	m_lstPtnPatternList.SetCurSel(sel_index - 1);
}

void CPatternInfo::Lf_downItemListControl() {
	int sel_index;
	CString strPtn1st, strPtn2nd;

	// 선택된 Pattern의 Index를 가져온다.
	sel_index = m_lstPtnPatternList.GetCurSel();

	// 마지막 Pattern일 경우 Return한다.
	if (sel_index == m_lstPtnPatternList.GetCount() - 1)
		return;

	// SWAP할 2개의 Pattern Name을 가져온다.
	m_lstPtnPatternList.GetText(sel_index, strPtn1st);
	m_lstPtnPatternList.GetText(sel_index + 1, strPtn2nd);

	// SWAP할 2개의 Pattern Name을 삭제한다.
	m_lstPtnPatternList.DeleteString(sel_index + 1);
	m_lstPtnPatternList.DeleteString(sel_index);

	// SWAP할 2개의 Pattern Name을 추가한다.
	m_lstPtnPatternList.InsertString(sel_index, strPtn1st);
	m_lstPtnPatternList.InsertString(sel_index, strPtn2nd);

	// 이동된 Pattern을 선택하도록 한다.
	m_lstPtnPatternList.SetCurSel(sel_index + 1);
}

void CPatternInfo::OnLbnSelchangeLstPtnPatternList() {

	int index;
	CString pattern;

	index = m_lstPtnPatternList.GetCurSel();
	if (index == -1)	return;

	m_lstPtnPatternList.GetText(index, pattern);

	Lf_drawPatternPreview(pattern);
}

void CPatternInfo::OnPaint() {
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

void CPatternInfo::OnBnClickedBtnPtnMain() {

	CDialog::OnCancel();
}

void CPatternInfo::Lf_createPatternGroup() {
	CString sgroup;

	GetDlgItem(IDC_EDT_CREATE_NEW_GROUP)->GetWindowText(sgroup);

	m_lstPtnGroupList.InsertString(0, sgroup);
	m_lstPtnGroupList.SetCurSel(0);
	m_lstPtnPatternList.ResetContent();
}

void CPatternInfo::Lf_deletePatternGroup() {
	CString sGroupName;
	int groupIdx;

	// Pattern Group의 선택 여부를 확인한다.
	groupIdx = m_lstPtnGroupList.GetCurSel();
	if (groupIdx == -1) {
		AfxMessageBox(_T("Pattern Group Not Select !!"), MB_ICONWARNING);
		return;
	}

	// Pattern Group 삭제 여부를 확인한다.
	m_lstPtnGroupList.GetText(groupIdx, sGroupName);
	if (AfxMessageBox(_T("Delete select group?"), MB_OKCANCEL | MB_ICONQUESTION) == IDOK) {
		CString sPath;
		sPath.Format(_T("%s\\%s.ptg"), PATH_PATTERN_GROUP, sGroupName);
		DeleteFile(sPath);

		// Group List를 다시 Load한다.
		Lf_initPatternGroupList();

		// Pattern List를 Update한다.
		m_lstPtnGroupList.SetCurSel(0);
		m_lstPtnGroupList.GetText(0, sGroupName);
		Lf_loadPatternList(sGroupName);
	}
}


void CPatternInfo::Lf_confirmPatternNew() {
	CString compStr;
	CString sNewGroup;
	GetDlgItem(IDC_EDT_CREATE_NEW_GROUP)->GetWindowText(sNewGroup);//m_edtPgnPatternNew.GetWindowText(sNewGroup);
	compStr = sNewGroup;

	compStr.MakeUpper();
	if (compStr == _T("SSA")) {
		AfxMessageBox(_T("'SSA' File exists. Please Input a new name."), MB_ICONERROR);
		return;
	}

	m_lstPtnGroupList.InsertString(0, sNewGroup);
	m_lstPtnGroupList.SetCurSel(0);
	m_lstPtnPatternList.ResetContent();

	/////////////////////////////////////////////////
	// Pattern Group을 생성한다.
	FILE* fp;

	char fileName[256] = { 0, };
	char filepath[1024] = { 0, };
	char groupPath[1024] = { 0, };
	char dataline[4096] = { 0, };

	sprintf_s(groupPath, "%s", wchar_To_char(PATH_PATTERN_GROUP));

	// 1. 경로를 찾고 없으면 생성한다.
	if ((_access(groupPath, 0)) == -1)
		_mkdir(groupPath);

	// 2. 파일 Name과 경로를 만든다.
	wchar_To_char(sNewGroup.GetBuffer(0), fileName);
	sprintf_s(filepath, "%s\\%s.ptg", groupPath, fileName);


	// 3. 파일을 찾고 있으면 Return한다.
	if ((_access(filepath, 0)) != -1) {
		CString sdata;
		sdata.Format(_T("'%s' File exists. Please Input a new name."), char_To_wchar(fileName));
		AfxMessageBox(sdata, MB_ICONERROR);
		return;
	}

	// 4. file을 Create 한다.
	fopen_s(&fp, filepath, "w");
	if (fp == NULL) // 2007-08-01 : fseek.c(101) error
	{
		AfxMessageBox(_T("'Pattern Group' file create fail."), MB_ICONERROR);
		return;
	}

	// 3. File을 닫는다.
	fclose(fp);
	/////////////////////////////////////////////////
}

void CPatternInfo::OnBnClickedBtnPtnNewgroup() {

	Lf_confirmPatternNew();
	/*	Lf_createPatternGroup();*/
}

void CPatternInfo::OnBnClickedBtnPtnDeletegroup() {

	Lf_deletePatternGroup();
}

void CPatternInfo::OnBnClickedBtnPtnReload() {

	Lf_initPatternGroupList();
	m_lstPtnPatternList.ResetContent();
}
