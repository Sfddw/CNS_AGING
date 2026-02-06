#include "stdafx.h"
#include "CAlarmMessageViewThread.h"
#include "CAlarmMessageView.h"
#include "resource.h"

IMPLEMENT_DYNCREATE(CAlarmMessageViewThread, CWinThread)

BEGIN_MESSAGE_MAP(CAlarmMessageViewThread, CWinThread)
	//ON_THREAD_MESSAGE
END_MESSAGE_MAP()

CAlarmMessageViewThread::CAlarmMessageViewThread() {

}

CAlarmMessageViewThread::~CAlarmMessageViewThread() {

}

BOOL CAlarmMessageViewThread::InitInstance() {
	CAlarmMessageView* alarm_view = new CAlarmMessageView;
	alarm_view->alarm_idx = alarm_idx;
	m_pDlg = alarm_view;
	m_pDlg->Create(IDD_ALARM_MSG_VIEW);
	m_pDlg->ShowWindow(SW_SHOW);
	UpdateWindow(*m_pDlg);

	return TRUE;
}
