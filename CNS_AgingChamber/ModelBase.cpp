// ModelBase.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "ModelBase.h"
#include "MessageError.h"
#include "MessageQuestion.h"

// CModelBase 대화 상자입니다.

IMPLEMENT_DYNAMIC(CModelBase, CDialog)

CModelBase::CModelBase(CWnd* pParent /*=NULL*/)
	: CDialog(CModelBase::IDD, pParent) {
	m_pModelInfoMst = NULL;
	m_pModelInfoSlv = NULL;
	m_pModelInfoScenario = NULL;
}

CModelBase::~CModelBase() {
	delete m_pModelInfoMst;
	delete m_pModelInfoSlv;
	delete m_pModelInfoScenario;
}

void CModelBase::DoDataExchange(CDataExchange* pDX) {
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB_MODEL_INFO, m_tabModelInfo);
	DDX_Control(pDX, IDC_CMB_MODEL_GROUP, m_cmbModModelGroup);
	DDX_Control(pDX, IDC_CMB_MODEL_NAME, m_cmbModModelList);
	DDX_Control(pDX, IDC_BTN_SAVE, m_btnSave);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
	DDX_Control(pDX, IDC_BTN_COPY, m_btnCopy);
}


BEGIN_MESSAGE_MAP(CModelBase, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()

	ON_CBN_EDITCHANGE(IDC_CMB_MODEL_GROUP, &CModelBase::OnCbnEditchangeCmbModelGroup)
	ON_CBN_SELCHANGE(IDC_CMB_MODEL_GROUP, &CModelBase::OnCbnSelchangeCmbModelGroup)
	ON_CBN_EDITCHANGE(IDC_CMB_MODEL_NAME, &CModelBase::OnCbnEditchangeCmbModelName)
	ON_CBN_SELCHANGE(IDC_CMB_MODEL_NAME, &CModelBase::OnCbnSelchangeCmbModelName)
	ON_BN_CLICKED(IDC_BTN_SAVE, &CModelBase::OnBnClickedBtnSave)
	ON_BN_CLICKED(IDCANCEL, &CModelBase::OnBnClickedCancel)
	ON_BN_CLICKED(IDC_BTN_COPY, &CModelBase::OnBnClickedBtnCopy)
END_MESSAGE_MAP()


// CModelBase 메시지 처리기입니다.

BOOL CModelBase::OnInitDialog() {
	CDialog::OnInitDialog();

	m_pApp->Gf_writeMLog("[Model Information]", "Dialog Open");

	lpSystemInfo = m_pApp->GetSystemInfo();
	lpModelInfo = m_pApp->GetModelInfo();
	lpWorkInfo = m_pApp->GetWorkInfo();

	Lf_initFontset();
	Lf_initColorBrush();
	Lf_initTabControl();
	Lf_initButtonIcon();

	Lf_loadCmbModModelGroup(TRUE);
	Lf_loadCmbModModelList(TRUE);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CModelBase::Lf_initButtonIcon() {
	m_btnCopy.LoadBitmaps(IDB_BIT_COPY_N, IDB_BIT_COPY_F, IDB_BIT_COPY_N, IDB_BIT_COPY_N);
	m_btnCopy.SizeToContent();

	m_btnSave.LoadBitmaps(IDB_BIT_SAVE, IDC_BTN_SAVE_F, IDB_BIT_SAVE, IDB_BIT_SAVE);
	m_btnSave.SizeToContent();

	m_btnCancel.LoadBitmaps(IDB_BIT_CANCEL, IDB_BIT_CANCEL_F, IDB_BIT_CANCEL, IDB_BIT_CANCEL);
	m_btnCancel.SizeToContent();
}

HBRUSH CModelBase::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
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
		if (pWnd->GetDlgCtrlID() == IDC_STT_MODEL_BASE_TITLE) {
			pDC->SetBkColor(COLOR_PRIMARY_DARK);
			pDC->SetTextColor(COLOR_WHITE);
			return Brush[COLOR_IDX_PRIMARY_DARK];
		}

		break;
	}
	return hbr;
}

void CModelBase::OnPaint() {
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
}

void CModelBase::Lf_initFontset() {
	mFontH1[0].CreateFont(150, 70, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFontH1[1].CreateFont(44, 20, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_STT_M_TITLE)->SetFont(&mFontH1[1]);

	mFontH1[2].CreateFont(32, 13, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_STT_MODEL_GROUP)->SetFont(&mFontH1[2]);
	GetDlgItem(IDC_CMB_MODEL_GROUP)->SetFont(&mFontH1[2]);
	GetDlgItem(IDC_STT_MODEL_NAME)->SetFont(&mFontH1[2]);
	GetDlgItem(IDC_CMB_MODEL_NAME)->SetFont(&mFontH1[2]);

	mFontH1[3].CreateFont(20, 8, 0, 0, FW_SEMIBOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	m_tabModelInfo.SetFont(&mFontH1[3]);

	mFontH1[4].CreateFont(19, 8, 0, 0, FW_BOLD, TRUE, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFontH1[5].CreateFont(16, 7, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
}

void CModelBase::Lf_initTabControl() {
	m_pModelInfoMst = new CModeInfoA;
	m_pModelInfoMst->Create(CModeInfoA::IDD, &m_tabModelInfo);
	m_tabModelInfo.AddTab(m_pModelInfoMst, _T("  Master(Ch1&Ch2) Model Setting  "), 0);

	m_pModelInfoSlv = new CModeInfoB;
	m_pModelInfoSlv->Create(CModeInfoB::IDD, &m_tabModelInfo);
	m_tabModelInfo.AddTab(m_pModelInfoSlv, _T("  Slave(Ch3&Ch4) Model Setting  "), 0);

	m_pModelInfoScenario = new CModelScenario;
	m_pModelInfoScenario->Create(CModelScenario::IDD, &m_tabModelInfo);
	m_tabModelInfo.AddTab(m_pModelInfoScenario, _T("  SCENARIO Setting  "), 0);

	//** customizing the tab control --------
	m_tabModelInfo.SetDisabledColor(RGB(0, 0, 0));
	m_tabModelInfo.SetSelectedColor(RGB(0, 0, 255));

}

void CModelBase::Lf_initColorBrush() {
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
	Brush[COLOR_IDX_BLUISH].CreateSolidBrush(COLOR_BLUISH);
	Brush[COLOR_IDX_N_BLUE].CreateSolidBrush(COLOR_N_BLUE);

	Brush[COLOR_IDX_PRIMARY].CreateSolidBrush(COLOR_PRIMARY);
	Brush[COLOR_IDX_PRIMARY_LIGHT].CreateSolidBrush(COLOR_PRIMARY_LIGHT);
	Brush[COLOR_IDX_PRIMARY_DARK].CreateSolidBrush(COLOR_PRIMARY_DARK);
	Brush[COLOR_IDX_SECONDARY].CreateSolidBrush(COLOR_SECONDARY);
	Brush[COLOR_IDX_INFO].CreateSolidBrush(COLOR_INFO);
	Brush[COLOR_IDX_WARNING].CreateSolidBrush(COLOR_WARNING);
	Brush[COLOR_IDX_SUCCESS].CreateSolidBrush(COLOR_SUCCESS);
	Brush[COLOR_IDX_DANGER].CreateSolidBrush(COLOR_DANGER);
	Brush[COLOR_IDX_BG].CreateSolidBrush(COLOR_BG);
}

void CModelBase::Lf_saveModelGroup(CString groupName) {
	char szGroupPath[256] = { 0, };
	char szGroupName[256] = { 0, };

	wchar_To_char(groupName.GetBuffer(0), szGroupName);
	sprintf_s(szGroupPath, ".\\Model\\%s\\", szGroupName);

	if (_access(szGroupPath, 0) == -1) {
		_mkdir(szGroupPath);
	}
}

void CModelBase::Lf_saveModelInformation() {
	CString	strModelGroup = _T(""), strModelName = _T("");
	CString sdata;

	// Group명을 저장한다.
	GetDlgItem(IDC_CMB_MODEL_GROUP)->GetWindowText(strModelGroup);
	// Model명을 저장한다.
	GetDlgItem(IDC_CMB_MODEL_NAME)->GetWindowText(strModelName);

	// Model Group 폴더를 확인하고 생성한다.
	Lf_saveModelGroup(strModelGroup);

	// Model Information Data를 저장.
	m_pModelInfoMst->Gf_saveModelData(strModelGroup, strModelName);

	// Model Information Data를 저장.
	m_pModelInfoSlv->Gf_saveModelData(strModelGroup, strModelName);

	// Model Aging/Pattern Data를 저장.
	m_pModelInfoScenario->Gf_saveModelInfoScenario(strModelGroup, strModelName);
}

void CModelBase::Lf_loadCmbModModelGroup(BOOL bSelLastGroup) {
	CString szPath = _T("");
	CString files;
	CString groupName;
	CString selGroup;

	m_cmbModModelGroup.GetWindowText(selGroup);
	m_cmbModModelGroup.ResetContent();

	files.Format(_T(".\\Model\\*.*"));
	CFileFind ffinder;
	BOOL bWorking = ffinder.FindFile(files);
	while (bWorking) {
		bWorking = ffinder.FindNextFile();
		if (ffinder.IsDirectory()) {
			if (ffinder.GetFileName() == _T(".") || ffinder.GetFileName() == _T("..")) continue;

			groupName.Format(_T("%s"), ffinder.GetFileName());
			groupName.MakeUpper();
			m_cmbModModelGroup.AddString(groupName);
		}
	}

	if (bSelLastGroup == TRUE) {
		for (int i = 0; i < m_cmbModModelGroup.GetCount(); i++) {
			m_cmbModModelGroup.GetLBText(i, groupName);
			if (groupName == lpSystemInfo->m_sLastModelGroup[m_pApp->m_actGroup]) {
				m_cmbModModelGroup.SetCurSel(i);
				break;
			}
		}
	} else {
		for (int i = 0; i < m_cmbModModelGroup.GetCount(); i++) {
			m_cmbModModelGroup.GetLBText(i, groupName);
			if (groupName == selGroup) {
				m_cmbModModelGroup.SetCurSel(i);
				break;
			}
		}
	}
}

void CModelBase::Lf_loadCmbModModelList(BOOL bSelLastModel) {
	CString groupName;
	CString strfilename;
	CString strfilepath;
	CString selModel;
	WIN32_FIND_DATA wfd;
	HANDLE hSearch;

	m_cmbModModelGroup.GetLBText(m_cmbModModelGroup.GetCurSel(), groupName);

	strfilepath.Format(_T(".\\Model\\%s\\*.mod"), groupName);
	hSearch = FindFirstFile(strfilepath, &wfd);

	m_cmbModModelList.GetWindowText(selModel);
	m_cmbModModelList.ResetContent();
	if (hSearch != INVALID_HANDLE_VALUE) {
		if (wfd.dwFileAttributes != FILE_ATTRIBUTE_DIRECTORY) {
			strfilename.Format(_T("%s"), wfd.cFileName);
			strfilename = strfilename.Mid(0, strfilename.GetLength() - 4);
			strfilename.MakeUpper();
			m_cmbModModelList.AddString(strfilename);
		}
		while (FindNextFile(hSearch, &wfd)) {
			if (wfd.dwFileAttributes != FILE_ATTRIBUTE_DIRECTORY) {
				strfilename.Format(_T("%s"), wfd.cFileName);
				strfilename = strfilename.Mid(0, strfilename.GetLength() - 4);
				strfilename.MakeUpper();
				m_cmbModModelList.AddString(strfilename);
			}
		}
		FindClose(hSearch);
	}

	if (bSelLastModel == TRUE) {
		for (int i = 0; i < m_cmbModModelList.GetCount(); i++) {
			m_cmbModModelList.GetLBText(i, strfilename);
			if (strfilename == lpSystemInfo->m_sLastModelName[m_pApp->m_actGroup]) {
				m_cmbModModelList.SetCurSel(i);
				break;
			}
		}
	} else {
		for (int i = 0; i < m_cmbModModelList.GetCount(); i++) {
			m_cmbModModelList.GetLBText(i, strfilename);
			if (strfilename == selModel) {
				m_cmbModModelList.SetCurSel(i);
				break;
			}
		}
	}
}

void CModelBase::OnCbnEditchangeCmbModelGroup() {

	CString sdata;
	m_cmbModModelGroup.GetWindowText(sdata);
	sdata.MakeUpper();
	m_cmbModModelGroup.SetWindowText(sdata);
	m_cmbModModelGroup.SetEditSel(sdata.GetLength(), sdata.GetLength());
}

void CModelBase::OnCbnSelchangeCmbModelGroup() {

	Lf_loadCmbModModelList(FALSE);
}

void CModelBase::OnCbnEditchangeCmbModelName() {

	CString sdata;
	m_cmbModModelList.GetWindowText(sdata);
	sdata.MakeUpper();
	m_cmbModModelList.SetWindowText(sdata);
	m_cmbModModelList.SetEditSel(sdata.GetLength(), sdata.GetLength());
}

void CModelBase::OnCbnSelchangeCmbModelName() {
	CMessageQuestion qmsg_dlg;

	qmsg_dlg.m_strQMessage = _T("Do you want load model data?");

	if (qmsg_dlg.DoModal() == IDOK) {
		// Model Data를 새롭게 Load한다.
		CString groupName, modelName;
		m_cmbModModelGroup.GetLBText(m_cmbModModelGroup.GetCurSel(), groupName);
		m_cmbModModelList.GetLBText(m_cmbModModelList.GetCurSel(), modelName);
		m_pApp->Gf_loadModelInfo(groupName, modelName);

		// Load된 정보를 UI에 Update한다.
		m_pModelInfoMst->Gf_initControlItems();
		m_pModelInfoSlv->Gf_initControlItems();

		// Model Scenario Data를 저장.
		m_pModelInfoScenario->Gf_updateModelInfoScenario();
	}
}

void CModelBase::OnBnClickedBtnSave() {

	CString	groupName, modelName;

	if (m_pModelInfoMst->Gf_getModelLimitValue() == FALSE)		return;
	if (m_pModelInfoSlv->Gf_getModelLimitValue() == FALSE)		return;

	// Model Group명을 가져온다.
	GetDlgItem(IDC_CMB_MODEL_GROUP)->GetWindowText(groupName);
	if (groupName.IsEmpty() == TRUE) {
		CMessageError err_dlg;
		err_dlg.m_strEMessage.Format(_T("Input GROUP NAME"));
		err_dlg.DoModal();
		return;
	}

	// Model명을 가져온다.
	GetDlgItem(IDC_CMB_MODEL_NAME)->GetWindowText(modelName);
	if (modelName.IsEmpty() == TRUE) {
		CMessageError err_dlg;
		err_dlg.m_strEMessage.Format(_T("Input MODEL NAME"));
		err_dlg.DoModal();
		return;
	}

	CMessageQuestion msg_dlg;
	msg_dlg.m_strQMessage = _T("Do you want to save the model information?");
	if (msg_dlg.DoModal() == IDOK) {
		Lf_saveModelInformation();
	}

	Lf_loadCmbModModelGroup(FALSE);
	Lf_loadCmbModModelList(FALSE);
}

void CModelBase::OnBnClickedBtnCopy() {

	CString	groupName, modelName;

	if (m_pModelInfoMst->Gf_getModelLimitValue() == FALSE)		return;
	if (m_pModelInfoSlv->Gf_getModelLimitValue() == FALSE)		return;

	// Model Group명을 가져온다.
	GetDlgItem(IDC_CMB_MODEL_GROUP)->GetWindowText(groupName);
	if (groupName.IsEmpty() == TRUE) {
		CMessageError err_dlg;
		err_dlg.m_strEMessage.Format(_T("Input GROUP NAME"));
		err_dlg.DoModal();
		return;
	}

	// Model명을 가져온다.
	GetDlgItem(IDC_CMB_MODEL_NAME)->GetWindowText(modelName);
	if (modelName.IsEmpty() == TRUE) {
		CMessageError err_dlg;
		err_dlg.m_strEMessage.Format(_T("Input MODEL NAME"));
		err_dlg.DoModal();
		return;
	}

	CMessageQuestion msg_dlg;
	msg_dlg.m_strQMessage = _T("Do you want to copy Master to Slave?");
	if (msg_dlg.DoModal() == IDOK) {
		Lf_saveModelInformation();

		GetDlgItem(IDC_CMB_MODEL_GROUP)->GetWindowText(groupName);
		GetDlgItem(IDC_CMB_MODEL_NAME)->GetWindowText(modelName);
		m_pModelInfoMst->Gf_copyMstToSlv(groupName, modelName);
		m_pModelInfoSlv->Gf_initControlItems();
	}

	Lf_loadCmbModModelGroup(FALSE);
	Lf_loadCmbModModelList(FALSE);
}

void CModelBase::OnBnClickedCancel() {

	OnCancel();
}

