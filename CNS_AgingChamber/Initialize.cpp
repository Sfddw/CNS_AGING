// Initialize.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "Initialize.h"


// CInitialize 대화 상자입니다.

IMPLEMENT_DYNAMIC(CInitialize, CDialog)

CInitialize::CInitialize(CWnd* pParent /*=NULL*/)
	: CDialog(CInitialize::IDD, pParent) {

}

CInitialize::~CInitialize() {}

void CInitialize::DoDataExchange(CDataExchange* pDX) {
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CInitialize, CDialog)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CInitialize 메시지 처리기입니다.

BOOL CInitialize::OnInitDialog() {
	CDialog::OnInitDialog();

	lpSystemInfo = m_pApp->GetSystemInfo();
	lpModelInfo = m_pApp->GetModelInfo();
	lpWorkInfo = m_pApp->GetWorkInfo();

	Lf_initVariable();

	SetTimer(1, 500, NULL);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CInitialize::OnDestroy() {
	CDialog::OnDestroy();


}

HBRUSH CInitialize::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	return hbr;
}

void CInitialize::OnPaint() {
	CPaintDC dc(this); // device context for painting

	// 그리기 메시지에 대해서는 CDialog::OnPaint()을(를) 호출하지 마십시오.
}

void CInitialize::OnTimer(UINT_PTR nIDEvent) {
	if (nIDEvent == 1) {
		KillTimer(1);
		Lf_getEthernetConnected();
	}

	CDialog::OnTimer(nIDEvent);
}

void CInitialize::Lf_initVariable() {
	int i = 0;

	m_psttGrpStatus[i++] = (CStatic*)GetDlgItem(IDC_STT_GROUP_A_STATUS);
	m_psttGrpStatus[i++] = (CStatic*)GetDlgItem(IDC_STT_GROUP_B_STATUS);
	m_psttGrpStatus[i++] = (CStatic*)GetDlgItem(IDC_STT_GROUP_C_STATUS);
	m_psttGrpStatus[i++] = (CStatic*)GetDlgItem(IDC_STT_GROUP_D_STATUS);
	m_psttGrpStatus[i++] = (CStatic*)GetDlgItem(IDC_STT_GROUP_E_STATUS);
	m_psttGrpStatus[i++] = (CStatic*)GetDlgItem(IDC_STT_GROUP_F_STATUS);
}

void CInitialize::Lf_getEthernetConnected() {
	int grp = 0, ch = 0;
	CString sdata = _T("");

	for (grp = 0; grp < MAX_GROUP; grp++) {
		ZeroMemory(lpWorkInfo->m_nAreYouReady, sizeof(lpWorkInfo->m_nAreYouReady));

		m_pApp->m_pCommand->Gf_getAreYouReady(grp);
		delayMs(500);//최대 500ms기다려주고 에크체크하자.

		for (const char ready : lpWorkInfo->m_nAreYouReady) {
			if (ready != TRUE) continue;

			ch++;
			sdata.Format(_T("%d"), ch);
			m_psttGrpStatus[grp]->SetWindowText(sdata);
		}
	}

}