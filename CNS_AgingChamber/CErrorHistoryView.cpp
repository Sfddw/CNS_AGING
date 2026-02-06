#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "CErrorHistoryView.h"

IMPLEMENT_DYNAMIC(CErrorHistoryView, CDialog)

CErrorHistoryView::CErrorHistoryView(CWnd* pParent /*=NULL*/)
	: CDialog(CErrorHistoryView::IDD, pParent) {

}

CErrorHistoryView::~CErrorHistoryView() {}

void CErrorHistoryView::DoDataExchange(CDataExchange* pDX) {
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_ERROR_MSG, m_lstErrorMsg);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_btnExit);
	DDX_Control(pDX, IDC_LOGDATEPICKER, m_ctrlLogDateTime);
	DDX_Control(pDX, IDC_BTN_SORT, m_btn_sort);
}


BEGIN_MESSAGE_MAP(CErrorHistoryView, CDialog)
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_CLOSE, &CErrorHistoryView::OnBnClickedBtnClose)
	ON_NOTIFY(DTN_DATETIMECHANGE, IDC_LOGDATEPICKER, &CErrorHistoryView::OnDtnDatetimechangeLogdatepicker)
	ON_BN_CLICKED(IDC_BTN_SORT, &CErrorHistoryView::OnBnClickedBtnSort)
	ON_BN_CLICKED(IDC_BTN_OPEN, &CErrorHistoryView::OnBnClickedBtnOpen)
END_MESSAGE_MAP()


// CErrorHistoryView 메시지 처리기입니다.

BOOL CErrorHistoryView::OnInitDialog() {
	CDialog::OnInitDialog();

	lpSystemInfo = m_pApp->GetSystemInfo();
	lpModelInfo = m_pApp->GetModelInfo();
	lpWorkInfo = m_pApp->GetWorkInfo();

	Lf_initFontset();
	Lf_initColorBrush();
	Lf_initBtnDesign();

	CString text;
	text.Format(list_sort == SORT_ASC ? _T("ASC ▲") : _T("DESC ▼"));
	m_btn_sort.SetWindowTextW(text);

	Lf_setMassageView();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CErrorHistoryView::OnDestroy() {
	CDialog::OnDestroy();


	for (int i = 0; i < COLOR_IDX_MAX; i++)		mBrush[i].DeleteObject();
	for (int i = 0; i < FONT_IDX_MAX; i++)		mFont[i].DeleteObject();
}

void CErrorHistoryView::OnPaint() {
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

void CErrorHistoryView::Lf_initBtnDesign() {
	m_btnExit.LoadBitmaps(IDB_BIT_CANCEL, IDB_BIT_CANCEL_F, IDB_BIT_CANCEL, IDB_BIT_CANCEL);
	m_btnExit.SizeToContent();
}

void CErrorHistoryView::read_log_file(COleDateTime date, CStringList& list)
{
	CString file_name;
	file_name.Format(_T(".\\Logs\\MLog\\%s_%d%02d%02d.txt"), lpSystemInfo->m_sEqpName, date.GetYear(), date.GetMonth(), date.GetDay());

	/* 파일 없으면 'no log' Return */
	if(GetFileAttributes(file_name) == -1)
	{
		current_file_name = _T("");

		CString data;
		data.Format(_T("'%d-%02d-%02d' no logs..."), date.GetYear(), date.GetMonth(), date.GetDay());
		list.AddHead(data);
		return;
	}

	current_file_name = file_name;
	CStdioFile file(file_name, CFile::modeRead | CFile::typeText);

	CString item;
	while (true)
	{
		if (!file.ReadString(item))
			break;

		/* ERROR 로그 검색*/
		int pos = item.MakeUpper().Find(_T("ERROR"));

		if(pos > -1)
		{
			// SORT에 따라 추가
			if(list_sort == SORT_ASC)
			{
				list.AddTail(item);
			}
			else
			{
				list.AddHead(item);
			}
			
		}
	}
	file.Close();

	/* list 비었으면 'no log' Return */
	if(list.GetCount() == 0)
	{
		CString data;
		data.Format(_T("'%d-%02d-%02d' no error logs..."), date.GetYear(), date.GetMonth(), date.GetDay());
		list.AddHead(data);
	}
}

void CErrorHistoryView::open_log_file()
{
	if (current_file_name.IsEmpty())
	{
		AfxMessageBox(_T("Not Exist Log File."));
		return;
	}

	ShellExecute(NULL,
		L"open",
		L"notepad", 
		current_file_name,
		NULL,
		SW_SHOW);
}

void CErrorHistoryView::Lf_setMassageView() {
	CStringList list;

	COleDateTime cOleDateTime;
	m_ctrlLogDateTime.GetTime(cOleDateTime);

	read_log_file(cOleDateTime, list);

	m_lstErrorMsg.ResetContent();

	POSITION pos = list.GetHeadPosition();
	while(pos != NULL)
	{
		CString item = list.GetNext(pos);
		m_lstErrorMsg.AddString(item);
	}
}

HBRUSH CErrorHistoryView::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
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

void CErrorHistoryView::Lf_initFontset() {
	mFont[0].CreateFont(150, 70, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[1].CreateFont(44, 20, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_STT_ERR_MSG_TITLE)->SetFont(&mFont[1]);

	mFont[2].CreateFont(26, 12, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));

	mFont[3].CreateFont(24, 10, 0, 0, FW_MEDIUM, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_BTN_CLOSE)->SetFont(&mFont[3]);

	mFont[4].CreateFont(19, 8, 0, 0, FW_MEDIUM, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
	GetDlgItem(IDC_LIST_ERROR_MSG)->SetFont(&mFont[4]);
	GetDlgItem(IDC_BTN_OPEN)->SetFont(&mFont[4]);
	m_ctrlLogDateTime.SetFont(&mFont[4]);
	m_btn_sort.SetFont(&mFont[4]);

	mFont[5].CreateFont(16, 7, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("ARIAL"));
}

void CErrorHistoryView::Lf_initColorBrush() {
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

void CErrorHistoryView::OnBnClickedBtnClose() {

	CDialog::OnCancel();
}

void CErrorHistoryView::OnDtnDatetimechangeLogdatepicker(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMDATETIMECHANGE pDTChange = reinterpret_cast<LPNMDATETIMECHANGE>(pNMHDR);

	*pResult = 0;

	Lf_setMassageView();
}


void CErrorHistoryView::OnBnClickedBtnSort()
{
	CString text;

	list_sort = list_sort == SORT_ASC ? SORT_DESC : SORT_ASC;
	text.Format(list_sort == SORT_ASC ? _T("ASC ▲") : _T("DESC ▼"));

	m_btn_sort.SetWindowTextW(text);

	Lf_setMassageView();
}


void CErrorHistoryView::OnBnClickedBtnOpen()
{
	open_log_file();
}
