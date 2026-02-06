#pragma once
#include <afxwin.h>


class CAlarmMessageViewThread :public CWinThread {

protected:
	DECLARE_DYNCREATE(CAlarmMessageViewThread)
	DECLARE_MESSAGE_MAP()

public:
	CAlarmMessageViewThread();
	~CAlarmMessageViewThread();
	BOOL InitInstance() override;
public:
	CDialog* m_pDlg;
	int alarm_idx = 0;
};

