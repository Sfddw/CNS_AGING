
// CNS_AgingChamber.cpp : 응용 프로그램에 대한 클래스 동작을 정의합니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "CNS_AgingChamberDlg.h"
#include "UserId.h"
#include "Initialize.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CCNS_AgingChamberApp

BEGIN_MESSAGE_MAP(CCNS_AgingChamberApp, CWinAppEx)
	ON_COMMAND(ID_HELP, &CWinApp::OnHelp)
END_MESSAGE_MAP()

// 유일한 CCNS_AgingChamberApp 개체입니다.

CCNS_AgingChamberApp theApp;
CCNS_AgingChamberApp* m_pApp;

// CCNS_AgingChamberApp 생성

CCNS_AgingChamberApp::CCNS_AgingChamberApp() {
	m_pApp = (CCNS_AgingChamberApp*)AfxGetApp();

	lpModelInfo = new MODELINFO;
	lpSystemInfo = new SYSTEMINFO;
	lpWorkInfo = new WORKINFO;

	m_pUDPSocket = new CUDPSocket();			// UDP Socket Class 생성
	m_pCommand = new CCommand();
	m_pPattern = new CPattern();
	m_pBmpMod = new CBMPDownload();	// BMP Download Class
	m_pRs232Ctrl = new CRs232Ctrl();

	ZeroMemory(lpWorkInfo->m_nMeasVcc, sizeof(lpWorkInfo->m_nMeasVcc));
	ZeroMemory(lpWorkInfo->m_nMeasVdd, sizeof(lpWorkInfo->m_nMeasVdd));
	ZeroMemory(lpWorkInfo->m_nMeasVbl, sizeof(lpWorkInfo->m_nMeasVbl));
	ZeroMemory(lpWorkInfo->m_nMeasIcc, sizeof(lpWorkInfo->m_nMeasIcc));
	ZeroMemory(lpWorkInfo->m_nMeasIdd, sizeof(lpWorkInfo->m_nMeasIdd));
	ZeroMemory(lpWorkInfo->m_nMeasIbl, sizeof(lpWorkInfo->m_nMeasIbl));
	ZeroMemory(lpWorkInfo->m_nMainEthConnect, sizeof(lpWorkInfo->m_nMainEthConnect));
	ZeroMemory(lpWorkInfo->m_nGrpEthConnect, sizeof(lpWorkInfo->m_nGrpEthConnect));
	ZeroMemory(lpWorkInfo->m_nMainStatus, sizeof(lpWorkInfo->m_nMainStatus));

	ZeroMemory(lpWorkInfo->m_nChStatus, sizeof(lpWorkInfo->m_nChStatus));
	ZeroMemory(lpWorkInfo->m_nChErrName, sizeof(lpWorkInfo->m_nChErrName));
	ZeroMemory(lpWorkInfo->m_nChErrResult, sizeof(lpWorkInfo->m_nChErrResult));
	ZeroMemory(lpWorkInfo->m_nChErrValue, sizeof(lpWorkInfo->m_nChErrValue));
	ZeroMemory(lpWorkInfo->m_nGroupStatusOld, sizeof(lpWorkInfo->m_nGroupStatusOld));
	ZeroMemory(lpWorkInfo->m_nOnDelay, sizeof(lpWorkInfo->m_nOnDelay));
	ZeroMemory(lpWorkInfo->m_nOffDelay, sizeof(lpWorkInfo->m_nOffDelay));
}

// CCNS_AgingChamberApp 초기화

BOOL CCNS_AgingChamberApp::InitInstance() {
	// 응용 프로그램 매니페스트가 ComCtl32.dll 버전 6 이상을 사용하여 비주얼 스타일을
	// 사용하도록 지정하는 경우, Windows XP 상에서 반드시 InitCommonControlsEx()가 필요합니다.
	// InitCommonControlsEx()를 사용하지 않으면 창을 만들 수 없습니다.
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	// 응용 프로그램에서 사용할 모든 공용 컨트롤 클래스를 포함하도록
	// 이 항목을 설정하십시오.
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinAppEx::InitInstance();

	if (!AfxSocketInit()) {
		AfxMessageBox(IDP_SOCKETS_INIT_FAILED);
		return FALSE;
	}

	AfxEnableControlContainer();

	// 표준 초기화
	// 이들 기능을 사용하지 않고 최종 실행 파일의 크기를 줄이려면
	// 아래에서 필요 없는 특정 초기화
	// 루틴을 제거해야 합니다.
	// 해당 설정이 저장된 레지스트리 키를 변경하십시오.
	// 이 문자열을 회사 또는 조직의 이름과 같은
	// 적절한 내용으로 수정해야 합니다.
	SetRegistryKey(_T("로컬 응용 프로그램 마법사에서 생성된 응용 프로그램"));

	CreateMutex(NULL, TRUE, _T("CNS_AgingChamber"));
	if (GetLastError() == ERROR_ALREADY_EXISTS) {
		AfxMessageBox(_T("'CNS Auto Chamber'  Already Running!!"), MB_ICONSTOP);
		PostQuitMessage(0);
		return FALSE;
	}

	Lf_initCreateFolder();

	Lf_initGlobalVariable();

	Gf_loadSystemInfo();

	Lf_initLoadModelInfo();

	Lf_initProgramTitle();

	Lf_initGlobalVariable();

	Lf_initCreateUdpSocket();

	Gf_initComPortOpen();
	//	CInitialize initDlg;
	//	initDlg.DoModal();

	if (OPERATION_MODE == MODE_OP) {
		m_pApp->m_bUserIdMaster = FALSE;
		m_pApp->m_bUserIdTs = FALSE;
	} else if (OPERATION_MODE == MODE_PM) {
		m_pApp->m_bUserIdMaster = TRUE;
		m_pApp->m_bUserIdTs = FALSE;
	}

	// 	CUserId userDlg;
	// 	if(userDlg.DoModal() == IDOK)
	// 	{
	// 
	// 	}
	// 	else
	// 	{
	// 		return FALSE;
	// 	}

	CCNS_AgingChamberDlg dlg;
	m_pMainWnd = &dlg;
	INT_PTR nResponse = dlg.DoModal();
	if (nResponse == IDOK) {

	} else if (nResponse == IDCANCEL) {

	}

	// 대화 상자가 닫혔으므로 응용 프로그램의 메시지 펌프를 시작하지 않고  응용 프로그램을 끝낼 수 있도록 FALSE를
	// 반환합니다.
	return FALSE;
}

int CCNS_AgingChamberApp::ExitInstance() {
	////////////////////////////////////////////////////////////////////////////
	// 모메리 릭 발생해서 app종료될때 delete를 해주긴하는데 이게 맞는지는 모르겠다.....
	delete lpModelInfo;
	delete lpSystemInfo;
	delete lpWorkInfo;
	delete m_pBmpMod;

	return CWinAppEx::ExitInstance();
}
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
LPMODELINFO CCNS_AgingChamberApp::GetModelInfo() {
	ASSERT(NULL != lpModelInfo);
	VERIFY(NULL != lpModelInfo);

	return lpModelInfo;
}

LPSYSTEMINFO CCNS_AgingChamberApp::GetSystemInfo() {
	ASSERT(NULL != lpSystemInfo);
	VERIFY(NULL != lpSystemInfo);

	return lpSystemInfo;
}

LPWORKINFO CCNS_AgingChamberApp::GetWorkInfo() {
	ASSERT(NULL != lpWorkInfo);
	VERIFY(NULL != lpWorkInfo);

	return lpWorkInfo;
}

BOOL CCNS_AgingChamberApp::Lf_initLocalHostIPAddress() {
	// Receive Message 처리를 제외할 자신의 IP와 GateIP를 가져온다.
	//	m_pUDPSocket->m_bEthernetInit = FALSE;

	m_pUDPSocket->getLocalIPAddress();
	m_pUDPSocket->getLocalGateWay();

	return TRUE;
}

void CCNS_AgingChamberApp::Lf_initCreateUdpSocket() {
	if (m_pUDPSocket->CreatSocket(UDP_SOCKET_PORT, SOCK_DGRAM) == FALSE) {
		AfxMessageBox(_T("UDP Socket Create Fail"), MB_ICONERROR);
		return;
	}

	Lf_initLocalHostIPAddress();
}

void CCNS_AgingChamberApp::Lf_initGlobalVariable() {
	m_actGroup = GROUP_A;
	m_nLogFlagAccessing = FALSE;
	m_nAlarmLogFlagAccessing = FALSE;
	m_nDownloadCountUp = FALSE;
	m_nDownloadReadyAckCount = 0;
	m_bUserIdMaster = FALSE;
	m_bUserIdTs = FALSE;
	m_bProcExit = FALSE;

	memset(m_bThreadStartGroup, STOP, sizeof(m_bThreadStartGroup));
	memset(m_bScenarioModeGroup, FALSE, sizeof(m_bScenarioModeGroup));
	memset(m_bThreadPtnRollingHold, FALSE, sizeof(m_bThreadPtnRollingHold));//초기화 추가
	memset(m_pClientSocket, 0, sizeof(m_pClientSocket));

	ZeroMemory(lpWorkInfo->m_nAgingTotalTime, sizeof(lpWorkInfo->m_nAgingTotalTime));
	ZeroMemory(lpWorkInfo->m_nAgingTimeOut, sizeof(lpWorkInfo->m_nAgingTimeOut));
	ZeroMemory(lpWorkInfo->m_nAgingTimeSec, sizeof(lpWorkInfo->m_nAgingTimeSec));
	lpWorkInfo->m_nTowerStatus = 0;
	lpWorkInfo->m_bRs232Open = 0;
	lpWorkInfo->m_bAlarmOccur = FALSE;
	lpWorkInfo->m_nTLampConnect = FALSE;
	lpWorkInfo->m_nTempAlarmHighStatus = FALSE;
	lpWorkInfo->m_nTempAlarmLowStatus = FALSE;
	lpWorkInfo->m_nTempLowStatus = 0;
	lpWorkInfo->m_nTempHighStatus = 0;
}

void CCNS_AgingChamberApp::Lf_initCreateFolder() {
	if (_access(".\\Logs\\", 0) == -1) { _mkdir(".\\Logs"); }
	if (_access(".\\Logs\\MLog\\", 0) == -1) { _mkdir(".\\Logs\\MLog"); }
	if (_access(".\\Logs\\AlarmLog\\", 0) == -1) { _mkdir(".\\Logs\\AlarmLog"); }
	if (_access(".\\Logs\\PowerSensingLog\\", 0) == -1) { _mkdir(".\\Logs\\PowerSensingLog"); }
	if (_access(".\\Logs\\TemperatureLog\\", 0) == -1) { _mkdir(".\\Logs\\TemperatureLog"); }
	if (_access(".\\INI\\", 0) == -1) { _mkdir(".\\INI"); }
	if (_access(".\\Model\\", 0) == -1) { _mkdir(".\\Model"); }
	if (_access(".\\Pattern\\", 0) == -1) { _mkdir(".\\Pattern"); }
	if (_access(".\\Pattern\\Logical\\", 0) == -1) { _mkdir(".\\Pattern\\Logical"); }
	if (_access(".\\Pattern\\Bmp\\", 0) == -1) { _mkdir(".\\Pattern\\Bmp"); }
}

void CCNS_AgingChamberApp::Lf_initProgramTitle() {
	CString strPGMTitle;
	char D_String[15] = { 0, };
	char Date_String[15] = { 0, };
	char* Date[12] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };

	sprintf_s(D_String, "%s", __DATE__);
	for (int i = 12; i; i--) {
		for (int j = 3; j; j--) {
			if (D_String[j - 1] != *(Date[i - 1] + (j - 1)))
				break;
			if (j == 1) {
				if (D_String[4] == 0x20)	D_String[4] = 0x30;
				sprintf_s(Date_String, "%c%c%c%c-%02d-%c%c", D_String[7], D_String[8], D_String[9], D_String[10], i, D_String[4], D_String[5]);
				i = 1; j = 1;
				break;
			}
		}
	}

	if (OPERATION_MODE == MODE_OP)
		m_softwareTitle.Format(_T("DL CNS Auto Aging - %s  %s OP Mode"), SW_VERSION, char_To_wchar(Date_String));
	else
		m_softwareTitle.Format(_T("DL CNS Auto Aging - %s  %s PM Mode"), SW_VERSION, char_To_wchar(Date_String));

	Gf_writeMLog(_T("Start Software"), m_softwareTitle);
}

void CCNS_AgingChamberApp::Lf_initLoadModelInfo() {
	CString groupName, modelName;

	groupName = lpSystemInfo->m_sLastModelGroup[m_actGroup];
	modelName = lpSystemInfo->m_sLastModelName[m_actGroup];

	Gf_loadModelInfo(groupName, modelName);
}

void CCNS_AgingChamberApp::Gf_writeMLog(CString Event, CString Data) {
	char szevent[MLOG_LENGTH] = { 0, };
	char szdata[MLOG_LENGTH] = { 0, };

	wchar_To_char(Event.GetBuffer(0), szevent);
	wchar_To_char(Data.GetBuffer(0), szdata);

	Gf_writeMLog(szevent, szdata);
}

void CCNS_AgingChamberApp::Gf_writeMLog(char Event[MLOG_LENGTH], char Data[MLOG_LENGTH]) {
	while (true) {
		if (m_nLogFlagAccessing == TRUE) {
			ProcessMessage();
			continue;
		}
		Gf_writeData(Event, Data);
		break;
	}
}

void CCNS_AgingChamberApp::Gf_writeData(char Event[MLOG_LENGTH], char Data[MLOG_LENGTH]) {
	FILE* fp;

	char filepath[128] = { 0 };
	char filepath2[128] = { 0 };
	char buff[256] = { 0 };
	char dataline[MLOG_LENGTH] = { 0 };
	char szeqpname[50] = { 0, };

	m_nLogFlagAccessing = TRUE;

	SYSTEMTIME sysTime;
	::GetSystemTime(&sysTime);
	CTime time = CTime::GetCurrentTime();

	wchar_To_char(lpSystemInfo->m_sEqpName.GetBuffer(0), szeqpname);
	//sprintf_s(szeqpname, "%s", /*"GiCAuto"*/);
	sprintf_s(buff, "%04d%02d%02d", time.GetYear(), time.GetMonth(), time.GetDay());

	if (time.GetHour() > 22) {
		time = time + CTimeSpan(1, 0, 0, 0);
		sprintf_s(buff, "%s_%04d%02d%02d", szeqpname, time.GetYear(), time.GetMonth(), time.GetDay());
		time = time + CTimeSpan(-1, 0, 0, 0);
	} else {
		sprintf_s(buff, "%s_%04d%02d%02d", szeqpname, time.GetYear(), time.GetMonth(), time.GetDay());
	}

	sprintf_s(filepath, ".\\Logs\\MLog\\%s.txt", buff);
	sprintf_s(filepath2, ".\\Logs\\MLog\\%s_2.txt", buff);
	fopen_s(&fp, filepath, "r+");
	if (fp == NULL) {
		if ((_access(".\\Logs", 0)) == -1)
			_mkdir(".\\Logs");

		if ((_access(".\\Logs\\MLog", 0)) == -1)
			_mkdir(".\\Logs\\MLog");

		delayMs(1);
		fopen_s(&fp, filepath, "a+");
		if (fp == NULL) {
			if ((_access(filepath, 2)) != -1) {
				delayMs(1);
				fopen_s(&fp, filepath, "a+");
				if (fp == NULL) {
					fopen_s(&fp, filepath2, "a+");
				}
			}
		}
	}
	fseek(fp, 0L, SEEK_END);

	sprintf_s(buff, "[%02d:%02d:%02d %03d] %06d%03d", time.GetHour(), time.GetMinute(), time.GetSecond(), sysTime.wMilliseconds, (time.GetHour() * 3600) + (time.GetMinute() * 60) + time.GetSecond(), sysTime.wMilliseconds);

	char* pos = dataline;

	sprintf_s(dataline, "%s	%s : %s\n", buff, Event, Data);
	fprintf(fp, "%s", pos);

	fclose(fp);

	m_nLogFlagAccessing = FALSE;
}

void CCNS_AgingChamberApp::Gf_writeAlarmLog(CString Event, CString Data) {
	char szevent[MLOG_LENGTH] = { 0, };
	char szdata[MLOG_LENGTH] = { 0, };

	wchar_To_char(Event.GetBuffer(0), szevent);
	wchar_To_char(Data.GetBuffer(0), szdata);

	Gf_writeAlarmLog(szevent, szdata);
}

void CCNS_AgingChamberApp::Gf_writeAlarmLog(char Event[MLOG_LENGTH], char Data[MLOG_LENGTH]) {
	while (true) {
		if (m_nAlarmLogFlagAccessing == TRUE) {
			ProcessMessage();
			continue;
		}
		Gf_writeAlarmData(Event, Data);
		break;
	}
}

void CCNS_AgingChamberApp::Gf_writeAlarmData(char Event[MLOG_LENGTH], char Data[MLOG_LENGTH]) {
	FILE* fp;

	char filepath[128] = { 0 };
	char filepath2[128] = { 0 };
	char buff[256] = { 0 };
	char dataline[MLOG_LENGTH] = { 0 };
	char szeqpname[50] = { 0, };

	m_nAlarmLogFlagAccessing = TRUE;

	SYSTEMTIME sysTime;
	::GetSystemTime(&sysTime);
	CTime time = CTime::GetCurrentTime();

	wchar_To_char(lpSystemInfo->m_sEqpName.GetBuffer(0), szeqpname);
	//sprintf_s(szeqpname, "%s", /*"GiCAuto"*/);
	sprintf_s(buff, "%04d%02d%02d", time.GetYear(), time.GetMonth(), time.GetDay());

	if (time.GetHour() > 22) {
		time = time + CTimeSpan(1, 0, 0, 0);
		sprintf_s(buff, "%s_%04d%02d%02d", szeqpname, time.GetYear(), time.GetMonth(), time.GetDay());
		time = time + CTimeSpan(-1, 0, 0, 0);
	} else {
		sprintf_s(buff, "%s_%04d%02d%02d", szeqpname, time.GetYear(), time.GetMonth(), time.GetDay());
	}

	sprintf_s(filepath, ".\\Logs\\AlarmLog\\%s.txt", buff);
	sprintf_s(filepath2, ".\\Logs\\AlarmLog\\%s_2.txt", buff);
	fopen_s(&fp, filepath, "r+");
	if (fp == NULL) {
		if ((_access(".\\Logs", 0)) == -1)
			_mkdir(".\\Logs");

		if ((_access(".\\Logs\\AlarmLog", 0)) == -1)
			_mkdir(".\\Logs\\AlarmLog");

		delayMs(1);
		fopen_s(&fp, filepath, "a+");
		if (fp == NULL) {
			if ((_access(filepath, 2)) != -1) {
				delayMs(1);
				fopen_s(&fp, filepath, "a+");
				if (fp == NULL) {
					fopen_s(&fp, filepath2, "a+");
				}
			}
		}
	}
	fseek(fp, 0L, SEEK_END);

	sprintf_s(buff, "[%02d:%02d:%02d %03d] %06d%03d", time.GetHour(), time.GetMinute(), time.GetSecond(), sysTime.wMilliseconds, (time.GetHour() * 3600) + (time.GetMinute() * 60) + time.GetSecond(), sysTime.wMilliseconds);

	char* pos = dataline;

	sprintf_s(dataline, "%s	%s : %s\n", buff, Event, Data);
	fprintf(fp, "%s", pos);

	fclose(fp);

	m_nAlarmLogFlagAccessing = FALSE;
}

void CCNS_AgingChamberApp::Gf_writePowerSensingLog(int group) {
	FILE* fp;

	char filepath[128] = { 0 };
	char buff[256] = { 0 };
	char dataline[MLOG_LENGTH] = { 0 };

	SYSTEMTIME sysTime;
	::GetSystemTime(&sysTime);
	CTime time = CTime::GetCurrentTime();

	sprintf_s(filepath, ".\\Logs\\PowerSensingLog\\PowerSensingLog_%04d%02d%02d.txt", time.GetYear(), time.GetMonth(), time.GetDay());
	fopen_s(&fp, filepath, "r+");
	if (fp == NULL) {
		if ((_access(".\\Logs\\PowerSensingLog", 0)) == -1)
			_mkdir(".\\Logs\\PowerSensingLog");

		delayMs(1);
		fopen_s(&fp, filepath, "a+");
		if (fp == NULL) // 2007-08-01 : fseek.c(101) error
		{
			if ((_access(filepath, 2)) != -1) // 2007-09-02 : fseek.c(101) error
			{
				delayMs(1);
				fopen_s(&fp, filepath, "a+");
				if (fp == NULL) // 2007-09-02 : fseek.c(101) error
				{
					return;
				}
			}
		}
	}
	fseek(fp, 0L, SEEK_END);

	char* pos = dataline;
	char szPID[50] = { 0, };
	for (int ch = 0; ch < MAX_CHANNEL; ch++) {
		sprintf_s(buff, "%02d:%02d:%02d  GROUP[%c]  CH[%02d]  VCC:%.2fV  VDD:%.2fV  VBL:%.2fV  ICC:%.2f  IDD:%.2fA  IBL:%.2fA",
			time.GetHour(),
			time.GetMinute(),
			time.GetSecond(),
			group + 'A',
			ch + 1,
			(float)(lpWorkInfo->m_nMeasVcc[group][ch] / 1000.0),
			(float)(lpWorkInfo->m_nMeasVdd[group][ch] / 1000.0),
			(float)(lpWorkInfo->m_nMeasVbl[group][ch] / 1000.0),
			(float)(lpWorkInfo->m_nMeasIcc[group][ch] / 1000.0),
			(float)(lpWorkInfo->m_nMeasIdd[group][ch] / 1000.0),
			(float)(lpWorkInfo->m_nMeasIbl[group][ch] / 1000.0)
		);

		sprintf_s(dataline, "%s\n", buff);
		fprintf(fp, "%s", pos);
	}

	fclose(fp);
}

void CCNS_AgingChamberApp::Gf_writeWorkingRatio(int group, int runStatus) {
	char szbuf[100] = { 0, };
	char szYear[5] = { 0, };
	char szMonth[5] = { 0, };
	CString filePath, fileName;

	CTime time = CTime::GetCurrentTime();

	// 1. 경로를 찾고 없으면 생성한다.
	sprintf_s(szYear, "%04d", time.GetYear());
	sprintf_s(szMonth, "%02d", time.GetMonth());

	if ((_access(".\\Logs\\WorkingRatio", 0)) == -1)
		_mkdir(".\\Logs\\WorkingRatio");

	sprintf_s(szbuf, ".\\Logs\\WorkingRatio\\%s", szYear);
	if ((_access(szbuf, 0)) == -1)
		_mkdir(szbuf);

	sprintf_s(szbuf, ".\\Logs\\WorkingRatio\\%s\\%s", szYear, szMonth);
	if ((_access(szbuf, 0)) == -1)
		_mkdir(szbuf);

	// 2. file 이름 및 경로를 생성한다.
	fileName.Format(_T("WorkingRatio_Group%c_%04d%02d%02d.ini"), group + 'A', time.GetYear(), time.GetMonth(), time.GetDay());
	filePath.Format(_T(".\\Logs\\WorkingRatio\\%04d\\%02d\\%s"), time.GetYear(), time.GetMonth(), fileName);

	// 3. 마지막 Index 번호와 ING 상태를 가져온다.
	int workIdx = 0;
	CString strKey, strVal, strIng;
	while (true) {
		strKey.Format(_T("WORK_STA_%03d"), workIdx);
		Read_WorkingRatioFile(filePath, _T("WORKING_RATIO"), strKey, &strVal);
		if (strVal.IsEmpty() == TRUE)
			break;
		workIdx++;
	}

	// 4. Log를 Write한다.
	if (runStatus == WORK_RATIO_START) {
		strKey.Format(_T("WORK_STA_%03d"), workIdx);
		strVal.Format(_T("%ld"), time.GetTime());
		Write_WorkingRatioFile(filePath, _T("WORKING_RATIO"), strKey, strVal);

		strKey.Format(_T("WORK_ING_%03d"), workIdx);
		strVal.Format(_T("1"));
		Write_WorkingRatioFile(filePath, _T("WORKING_RATIO"), strKey, strVal);

		strKey.Format(_T("WORK_END_%03d"), workIdx);
		strVal.Format(_T("%ld"), time.GetTime());
		Write_WorkingRatioFile(filePath, _T("WORKING_RATIO"), strKey, strVal);
	} else if (runStatus == WORK_RATIO_ING) {
		workIdx--;
		// workIdx가 0보다 작으면 24시가 지나서 날짜가 변경된 것이다. WORK_START와, WORK_END 값을 같이 Write한다.
		if (workIdx < 0) {
			workIdx = 0;

			strKey.Format(_T("WORK_STA_%03d"), workIdx);
			strVal.Format(_T("%ld"), time.GetTime());
			Write_WorkingRatioFile(filePath, _T("WORKING_RATIO"), strKey, strVal);

			strKey.Format(_T("WORK_ING_%03d"), workIdx);
			strVal.Format(_T("1"));
			Write_WorkingRatioFile(filePath, _T("WORKING_RATIO"), strKey, strVal);

			strKey.Format(_T("WORK_END_%03d"), workIdx);
			strVal.Format(_T("%ld"), time.GetTime());
			Write_WorkingRatioFile(filePath, _T("WORKING_RATIO"), strKey, strVal);
		} else {
			strKey.Format(_T("WORK_ING_%03d"), workIdx);
			Read_WorkingRatioFile(filePath, _T("WORKING_RATIO"), strKey, &strIng);

			// ING Flag가 1일 경우에만 END Time을 Update한다.
			if (!strIng.Compare(_T("1"))) {
				strKey.Format(_T("WORK_END_%03d"), workIdx);
				strVal.Format(_T("%ld"), time.GetTime());
				Write_WorkingRatioFile(filePath, _T("WORKING_RATIO"), strKey, strVal);
			}
		}
	} else if (runStatus == WORK_RATIO_END) {
		workIdx--;

		strKey.Format(_T("WORK_ING_%03d"), workIdx);
		Read_WorkingRatioFile(filePath, _T("WORKING_RATIO"), strKey, &strIng);

		// ING Flag가 1일 경우에만 END Time을 1회 Write하도록 하기위하여 ING Flag를 Read하여 비교한다.
		if (!strIng.Compare(_T("1"))) {
			strKey.Format(_T("WORK_ING_%03d"), workIdx);
			strVal.Format(_T("0"));
			Write_WorkingRatioFile(filePath, _T("WORKING_RATIO"), strKey, strVal);

			strKey.Format(_T("WORK_END_%03d"), workIdx);
			strVal.Format(_T("%ld"), time.GetTime());
			Write_WorkingRatioFile(filePath, _T("WORKING_RATIO"), strKey, strVal);
		}
	}
}

void CCNS_AgingChamberApp::Gf_loadSystemInfo() {
	CString skey, sdata;
	char szbuf[10] = { 0, };
	int grp = 0, ch = 0;

	for (grp = 0; grp < MAX_GROUP; grp++) {
		skey.Format(_T("LAST_MODELGROUP_%c"), (grp + 'A'));
		Read_SysIniFile(_T("SYSTEM"), skey, &lpSystemInfo->m_sLastModelGroup[grp]);

		skey.Format(_T("LAST_MODELNAME_%c"), (grp + 'A'));
		Read_SysIniFile(_T("SYSTEM"), skey, &lpSystemInfo->m_sLastModelName[grp]);

		skey.Format(_T("LAST_PATTERNGROUP_%c"), (grp + 'A'));
		Read_SysIniFile(_T("SYSTEM"), skey, &lpSystemInfo->m_sLastPatternGroup[grp]);

		skey.Format(_T("LAST_PATTERNSCAN_%c"), (grp + 'A'));
		Read_SysIniFile(_T("SYSTEM"), skey, &sdata);
		if (sdata.GetLength() == 0)													lpSystemInfo->m_sLastPatternScan[grp] = _T("1");
		else																		lpSystemInfo->m_sLastPatternScan[grp] = sdata;
	}

	Read_SysIniFile(_T("SYSTEM"), _T("TEMP_CONTROLLER_PORT"), &lpSystemInfo->m_nTempComtPort);
	Read_SysIniFile(_T("SYSTEM"), _T("EQP_NAME"), &lpSystemInfo->m_sEqpName);
	Read_SysIniFile(_T("SYSTEM"), _T("LOG_WRITE_INTERVAL"), &lpSystemInfo->m_nLogInterval);
	Read_SysIniFile(_T("SYSTEM"), _T("ETH_INIT_TIME"), &lpSystemInfo->m_nEthInitTime);
	Read_SysIniFile(_T("SYSTEM"), _T("TURN_OFF_AFT_AGING"), &lpSystemInfo->m_nTurnOffAfterAging);

	Read_SysIniFile(_T("SYSTEM"), _T("TEMP_HIGH_LIMIT"), &lpSystemInfo->m_fTempHighLimit);
	Read_SysIniFile(_T("SYSTEM"), _T("TEMP_LOW_LIMIT"), &lpSystemInfo->m_fTempLowLimit);
}

BOOL CCNS_AgingChamberApp::Gf_loadModelInfo(CString groupName, CString modelName) {
	CString skey, sdata;

	// Model File이 존재하는지 확인한다.
	FILE* fp;
	char filepath[128] = { 0 };
	char szGroup[256] = { 0, };
	char szModel[256] = { 0, };

	wchar_To_char(groupName.GetBuffer(0), szGroup);
	wchar_To_char(modelName.GetBuffer(0), szModel);

	sprintf_s(filepath, ".\\Model\\%s\\%s.mod", szGroup, szModel);
	fopen_s(&fp, filepath, "r");
	if (fp == NULL) {
		AfxMessageBox(_T("Cannot find the model file from the path."));
	} else {
		fclose(fp);
	}

	// Model File을 Load한다.
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("MAIN_CLOCK"), &lpModelInfo->m_fOddMainClock);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("HOR_TOTAL"), &lpModelInfo->m_nOddHorTotal);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("HOR_ACTIVE"), &lpModelInfo->m_nOddHorActive);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("HOR_FRONTPORCH"), &lpModelInfo->m_nOddHorFrontPorch);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("HOR_BACKPORCH"), &lpModelInfo->m_nOddHorBackPorch);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("HOR_WIDTH"), &lpModelInfo->m_nOddHorWidth);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VER_TOTAL"), &lpModelInfo->m_nOddVerTotal);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VER_ACTIVE"), &lpModelInfo->m_nOddVerActive);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VER_FRONTPORCH"), &lpModelInfo->m_nOddVerFrontPorch);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VER_BACKPORCH"), &lpModelInfo->m_nOddVerBackPorch);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VER_WIDTH"), &lpModelInfo->m_nOddVerWidth);

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("SIGNAL_TYPE"), &lpModelInfo->m_nOddSignalType);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("SIGNAL_BIT"), &lpModelInfo->m_nOddSignalBit);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("SIGNAL_PIXEL"), &lpModelInfo->m_nOddSignalPixel);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("BIT_SWAP"), &lpModelInfo->m_nOddBitSwap);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ODD_EVEN_SEL"), &lpModelInfo->m_nOddOddEvenSel);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LVDS_RS_SEL"), &lpModelInfo->m_nOddLvdsRsSel);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("DP_MODULE_SET"), &lpModelInfo->m_nMstDpModuleSet);

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL1"), &lpModelInfo->m_nOddPwrOnSeqSel1);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL2"), &lpModelInfo->m_nOddPwrOnSeqSel2);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL3"), &lpModelInfo->m_nOddPwrOnSeqSel3);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL4"), &lpModelInfo->m_nOddPwrOnSeqSel4);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL5"), &lpModelInfo->m_nOddPwrOnSeqSel5);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL6"), &lpModelInfo->m_nOddPwrOnSeqSel6);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL7"), &lpModelInfo->m_nOddPwrOnSeqSel7);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL8"), &lpModelInfo->m_nOddPwrOnSeqSel8);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL9"), &lpModelInfo->m_nOddPwrOnSeqSel9);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL10"), &lpModelInfo->m_nOddPwrOnSeqSel10);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_SEL11"), &lpModelInfo->m_nOddPwrOnSeqSel11);

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY1"), &lpModelInfo->m_nOddPwrOnSeqDelay1);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY2"), &lpModelInfo->m_nOddPwrOnSeqDelay2);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY3"), &lpModelInfo->m_nOddPwrOnSeqDelay3);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY4"), &lpModelInfo->m_nOddPwrOnSeqDelay4);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY5"), &lpModelInfo->m_nOddPwrOnSeqDelay5);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY6"), &lpModelInfo->m_nOddPwrOnSeqDelay6);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY7"), &lpModelInfo->m_nOddPwrOnSeqDelay7);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY8"), &lpModelInfo->m_nOddPwrOnSeqDelay8);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY9"), &lpModelInfo->m_nOddPwrOnSeqDelay9);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("ON_SEQUENCE_DELAY10"), &lpModelInfo->m_nOddPwrOnSeqDelay10);

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL1"), &lpModelInfo->m_nOddPwrOffSeqSel1);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL2"), &lpModelInfo->m_nOddPwrOffSeqSel2);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL3"), &lpModelInfo->m_nOddPwrOffSeqSel3);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL4"), &lpModelInfo->m_nOddPwrOffSeqSel4);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL5"), &lpModelInfo->m_nOddPwrOffSeqSel5);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL6"), &lpModelInfo->m_nOddPwrOffSeqSel6);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL7"), &lpModelInfo->m_nOddPwrOffSeqSel7);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL8"), &lpModelInfo->m_nOddPwrOffSeqSel8);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL9"), &lpModelInfo->m_nOddPwrOffSeqSel9);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL10"), &lpModelInfo->m_nOddPwrOffSeqSel10);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_SEL11"), &lpModelInfo->m_nOddPwrOffSeqSel11);

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY1"), &lpModelInfo->m_nOddPwrOffSeqDelay1);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY2"), &lpModelInfo->m_nOddPwrOffSeqDelay2);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY3"), &lpModelInfo->m_nOddPwrOffSeqDelay3);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY4"), &lpModelInfo->m_nOddPwrOffSeqDelay4);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY5"), &lpModelInfo->m_nOddPwrOffSeqDelay5);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY6"), &lpModelInfo->m_nOddPwrOffSeqDelay6);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY7"), &lpModelInfo->m_nOddPwrOffSeqDelay7);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY8"), &lpModelInfo->m_nOddPwrOffSeqDelay8);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY9"), &lpModelInfo->m_nOddPwrOffSeqDelay9);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("OFF_SEQUENCE_DELAY10"), &lpModelInfo->m_nOddPwrOffSeqDelay10);

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VCC"), &lpModelInfo->m_fOddVoltVcc);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VDD"), &lpModelInfo->m_fOddVoltVdd);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VBL"), &lpModelInfo->m_fOddVoltVbl);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VBR"), &lpModelInfo->m_fOddVoltVbr);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VCC_OFFSET"), &lpModelInfo->m_fOddVoltVccOffset);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VDD_OFFSET"), &lpModelInfo->m_fOddVoltVddOffset);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("VBL_OFFSET"), &lpModelInfo->m_fOddVoltVblOffset);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_VCC_LOW"), &lpModelInfo->m_fOddLimitVccLow);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_VCC_HIGH"), &lpModelInfo->m_fOddLimitVccHigh);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_VDD_LOW"), &lpModelInfo->m_fOddLimitVddLow);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_VDD_HIGH"), &lpModelInfo->m_fOddLimitVddHigh);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_VBL_LOW"), &lpModelInfo->m_fOddLimitVblLow);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_VBL_HIGH"), &lpModelInfo->m_fOddLimitVblHigh);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_ICC_LOW"), &lpModelInfo->m_fOddLimitIccLow);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_ICC_HIGH"), &lpModelInfo->m_fOddLimitIccHigh);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_IDD_LOW"), &lpModelInfo->m_fOddLimitIddLow);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_IDD_HIGH"), &lpModelInfo->m_fOddLimitIddHigh);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_IBL_LOW"), &lpModelInfo->m_fOddLimitIblLow);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("LIMIT_IBL_HIGH"), &lpModelInfo->m_fOddLimitIblHigh);

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("INV_MODE"), &lpModelInfo->m_nOddInvMode);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("DIMMING_SELECT"), &lpModelInfo->m_nOddDimmingSelect);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("PWM_FREQ"), &lpModelInfo->m_nOddPwmFreq);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("PWM_DUTY"), &lpModelInfo->m_nOddPwmDuty);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("USER_CABLE_CHECK"), &lpModelInfo->m_nOddUserCableCheck);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("STRING_COUNT"), &lpModelInfo->m_nOddStringCount);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("STRING_CURRENT"), &lpModelInfo->m_nOddStringCurrent);

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("AGING_TOTAL_TIME"), &lpModelInfo->m_nAgingTotalTime);

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("GPIO_0_NAME"), &lpModelInfo->m_oddGPIO0Name);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("GPIO_1_NAME"), &lpModelInfo->m_oddGPIO1Name);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("GPIO_2_NAME"), &lpModelInfo->m_oddGPIO2Name);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("GPIO_3_NAME"), &lpModelInfo->m_oddGPIO3Name);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("GPIO_4_NAME"), &lpModelInfo->m_oddGPIO4Name);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("GPIO_5_NAME"), &lpModelInfo->m_oddGPIO5Name);

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("POWER_OFF_DELAY"), &lpModelInfo->m_OddPwrOffDelay);

	for (size_t i = 0; i < MAX_ALARM; i++) {
		skey.Format(_T("ALARM_TOTAL_TIME_%d"), i);
		Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), skey, &lpModelInfo->m_nAlarmTotalTime[i]);
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("MAIN_CLOCK"), &lpModelInfo->m_fEvenMainClock);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("HOR_TOTAL"), &lpModelInfo->m_nEvenHorTotal);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("HOR_ACTIVE"), &lpModelInfo->m_nEvenHorActive);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("HOR_FRONTPORCH"), &lpModelInfo->m_nEvenHorFrontPorch);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("HOR_BACKPORCH"), &lpModelInfo->m_nEvenHorBackPorch);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("HOR_WIDTH"), &lpModelInfo->m_nEvenHorWidth);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VER_TOTAL"), &lpModelInfo->m_nEvenVerTotal);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VER_ACTIVE"), &lpModelInfo->m_nEvenVerActive);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VER_FRONTPORCH"), &lpModelInfo->m_nEvenVerFrontPorch);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VER_BACKPORCH"), &lpModelInfo->m_nEvenVerBackPorch);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VER_WIDTH"), &lpModelInfo->m_nEvenVerWidth);

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("SIGNAL_TYPE"), &lpModelInfo->m_nEvenSignalType);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("SIGNAL_BIT"), &lpModelInfo->m_nEvenSignalBit);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("SIGNAL_PIXEL"), &lpModelInfo->m_nEvenSignalPixel);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("BIT_SWAP"), &lpModelInfo->m_nEvenBitSwap);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LVDS_RS_SEL"), &lpModelInfo->m_nEvenLvdsRsSel);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ODD_EVEN_SEL"), &lpModelInfo->m_nEvenOddEvenSel);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("DP_MODULE_SET"), &lpModelInfo->m_nSlvDpModuleSet);

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL1"), &lpModelInfo->m_nEvenPwrOnSeqSel1);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL2"), &lpModelInfo->m_nEvenPwrOnSeqSel2);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL3"), &lpModelInfo->m_nEvenPwrOnSeqSel3);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL4"), &lpModelInfo->m_nEvenPwrOnSeqSel4);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL5"), &lpModelInfo->m_nEvenPwrOnSeqSel5);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL6"), &lpModelInfo->m_nEvenPwrOnSeqSel6);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL7"), &lpModelInfo->m_nEvenPwrOnSeqSel7);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL8"), &lpModelInfo->m_nEvenPwrOnSeqSel8);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL9"), &lpModelInfo->m_nEvenPwrOnSeqSel9);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL10"), &lpModelInfo->m_nEvenPwrOnSeqSel10);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_SEL11"), &lpModelInfo->m_nEvenPwrOnSeqSel11);

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY1"), &lpModelInfo->m_nEvenPwrOnSeqDelay1);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY2"), &lpModelInfo->m_nEvenPwrOnSeqDelay2);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY3"), &lpModelInfo->m_nEvenPwrOnSeqDelay3);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY4"), &lpModelInfo->m_nEvenPwrOnSeqDelay4);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY5"), &lpModelInfo->m_nEvenPwrOnSeqDelay5);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY6"), &lpModelInfo->m_nEvenPwrOnSeqDelay6);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY7"), &lpModelInfo->m_nEvenPwrOnSeqDelay7);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY8"), &lpModelInfo->m_nEvenPwrOnSeqDelay8);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY9"), &lpModelInfo->m_nEvenPwrOnSeqDelay9);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("ON_SEQUENCE_DELAY10"), &lpModelInfo->m_nEvenPwrOnSeqDelay10);

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL1"), &lpModelInfo->m_nEvenPwrOffSeqSel1);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL2"), &lpModelInfo->m_nEvenPwrOffSeqSel2);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL3"), &lpModelInfo->m_nEvenPwrOffSeqSel3);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL4"), &lpModelInfo->m_nEvenPwrOffSeqSel4);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL5"), &lpModelInfo->m_nEvenPwrOffSeqSel5);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL6"), &lpModelInfo->m_nEvenPwrOffSeqSel6);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL7"), &lpModelInfo->m_nEvenPwrOffSeqSel7);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL8"), &lpModelInfo->m_nEvenPwrOffSeqSel8);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL9"), &lpModelInfo->m_nEvenPwrOffSeqSel9);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL10"), &lpModelInfo->m_nEvenPwrOffSeqSel10);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_SEL11"), &lpModelInfo->m_nEvenPwrOffSeqSel11);

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY1"), &lpModelInfo->m_nEvenPwrOffSeqDelay1);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY2"), &lpModelInfo->m_nEvenPwrOffSeqDelay2);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY3"), &lpModelInfo->m_nEvenPwrOffSeqDelay3);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY4"), &lpModelInfo->m_nEvenPwrOffSeqDelay4);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY5"), &lpModelInfo->m_nEvenPwrOffSeqDelay5);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY6"), &lpModelInfo->m_nEvenPwrOffSeqDelay6);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY7"), &lpModelInfo->m_nEvenPwrOffSeqDelay7);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY8"), &lpModelInfo->m_nEvenPwrOffSeqDelay8);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY9"), &lpModelInfo->m_nEvenPwrOffSeqDelay9);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("OFF_SEQUENCE_DELAY10"), &lpModelInfo->m_nEvenPwrOffSeqDelay10);

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VCC"), &lpModelInfo->m_fEvenVoltVcc);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VDD"), &lpModelInfo->m_fEvenVoltVdd);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VBL"), &lpModelInfo->m_fEvenVoltVbl);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VBR"), &lpModelInfo->m_fEvenVoltVbr);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VCC_OFFSET"), &lpModelInfo->m_fEvenVoltVccOffset);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VDD_OFFSET"), &lpModelInfo->m_fEvenVoltVddOffset);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("VBL_OFFSET"), &lpModelInfo->m_fEvenVoltVblOffset);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_VCC_LOW"), &lpModelInfo->m_fEvenLimitVccLow);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_VCC_HIGH"), &lpModelInfo->m_fEvenLimitVccHigh);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_VDD_LOW"), &lpModelInfo->m_fEvenLimitVddLow);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_VDD_HIGH"), &lpModelInfo->m_fEvenLimitVddHigh);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_VBL_LOW"), &lpModelInfo->m_fEvenLimitVblLow);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_VBL_HIGH"), &lpModelInfo->m_fEvenLimitVblHigh);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_ICC_LOW"), &lpModelInfo->m_fEvenLimitIccLow);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_ICC_HIGH"), &lpModelInfo->m_fEvenLimitIccHigh);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_IDD_LOW"), &lpModelInfo->m_fEvenLimitIddLow);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_IDD_HIGH"), &lpModelInfo->m_fEvenLimitIddHigh);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_IBL_LOW"), &lpModelInfo->m_fEvenLimitIblLow);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("LIMIT_IBL_HIGH"), &lpModelInfo->m_fEvenLimitIblHigh);

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("INV_MODE"), &lpModelInfo->m_nEvenInvMode);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("DIMMING_SELECT"), &lpModelInfo->m_nEvenDimmingSelect);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("PWM_FREQ"), &lpModelInfo->m_nEvenPwmFreq);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("PWM_DUTY"), &lpModelInfo->m_nEvenPwmDuty);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("USER_CABLE_CHECK"), &lpModelInfo->m_nEvenUserCableCheck);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("STRING_COUNT"), &lpModelInfo->m_nEvenStringCount);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("STRING_CURRENT"), &lpModelInfo->m_nEvenStringCurrent);

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("GPIO_0_NAME"), &lpModelInfo->m_evenGPIO0Name);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("GPIO_1_NAME"), &lpModelInfo->m_evenGPIO1Name);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("GPIO_2_NAME"), &lpModelInfo->m_evenGPIO2Name);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("GPIO_3_NAME"), &lpModelInfo->m_evenGPIO3Name);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("GPIO_4_NAME"), &lpModelInfo->m_evenGPIO4Name);
	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("GPIO_5_NAME"), &lpModelInfo->m_evenGPIO5Name);

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	for (int i = 0; i < lpModelInfo->m_nPatternTotalCount; i++) {
		sdata.Format(_T("%d"), i);
		Read_ModelFile(groupName, modelName, _T("PATTERN_INFO"), sdata, &lpModelInfo->m_sPatternName[i]);
	}

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// SCENARIO 정보를 Load한다.   20-12-22 시나리오 추가 - max scenario 수만큼 읽기
	CString stitle;
	for (int cur = 0; cur < MAX_SCENARIO; cur++) {
		if (cur == 0) {
			stitle.Format(_T("SCENARIO_MODE"));
		} else {
			stitle.Format(_T("SCENARIO_MODE_%d"), cur + 1);
		}

		// 이름 불러오기
		sdata.Format(_T("NAME"));
		Read_ModelFile(groupName, modelName, stitle, sdata, &lpModelInfo->m_sSceName[cur]);
		if (lpModelInfo->m_sSceName[cur].IsEmpty()) {
			lpModelInfo->m_sSceName[cur].Format(_T("SCENARIO_MODE_%d"), cur + 1);
		}

		for (int step = 0; step < SCE_MAX_STEP; step++) {
			sdata.Format(_T("STEP%d_ENABLE"), step + 1);
			Read_ModelFile(groupName, modelName, stitle, sdata, &lpModelInfo->m_nSceStepEnable[cur][step]);

			sdata.Format(_T("STEP%d_TIME"), step + 1);
			Read_ModelFile(groupName, modelName, stitle, sdata, &lpModelInfo->m_nSceAgingTime[cur][step]);

			sdata.Format(_T("STEP%d_PATTERN_GROUP"), step + 1);
			Read_ModelFile(groupName, modelName, stitle, sdata, &lpModelInfo->m_sScePatternGroup[cur][step]);

			sdata.Format(_T("STEP%d_VCC_CH1"), step + 1);
			Read_ModelFile(groupName, modelName, stitle, sdata, &lpModelInfo->m_fOddSceSetVcc[cur][step]);

			sdata.Format(_T("STEP%d_VCC_CH2"), step + 1);
			Read_ModelFile(groupName, modelName, stitle, sdata, &lpModelInfo->m_fEvenSceSetVcc[cur][step]);

			sdata.Format(_T("STEP%d_VDD_CH1"), step + 1);
			Read_ModelFile(groupName, modelName, stitle, sdata, &lpModelInfo->m_fOddSceSetVdd[cur][step]);

			sdata.Format(_T("STEP%d_VDD_CH2"), step + 1);
			Read_ModelFile(groupName, modelName, stitle, sdata, &lpModelInfo->m_fEvenSceSetVdd[cur][step]);

			sdata.Format(_T("STEP%d_VBL_MST"), step + 1);
			Read_ModelFile(groupName, modelName, stitle, sdata, &lpModelInfo->m_fOddSceSetVbl[cur][step]);

			sdata.Format(_T("STEP%d_VBL_SLV"), step + 1);
			Read_ModelFile(groupName, modelName, stitle, sdata, &lpModelInfo->m_fEvenSceSetVbl[cur][step]);

			sdata.Format(_T("STEP%d_DOTCLK_CH1"), step + 1);
			Read_ModelFile(groupName, modelName, stitle, sdata, &lpModelInfo->m_fOddSceSetDotClk[cur][step]);

			sdata.Format(_T("STEP%d_DOTCLK_CH2"), step + 1);
			Read_ModelFile(groupName, modelName, stitle, sdata, &lpModelInfo->m_fEvenSceSetDotClk[cur][step]);

			sdata.Format(_T("STEP%d_ONOFF"), step + 1);
			Read_ModelFile(groupName, modelName, stitle, sdata, &lpModelInfo->m_nSceSetOnOff[cur][step]);

			sdata.Format(_T("STEP%d_DELAY"), step + 1);
			Read_ModelFile(groupName, modelName, stitle, sdata, &lpModelInfo->m_nSceSetDelay[cur][step]);
		}
	}
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	return TRUE;
}

void CCNS_AgingChamberApp::Gf_setGradientStatic01(CGradientStatic* pGStt, CFont* pFont, BOOL bSplit) {
	pGStt->SetFont(pFont);
	pGStt->SetTextAlign(TEXT_ALIGN_LEFT);
	pGStt->SetColor(RGB(255, 255, 255));
	//pGStt->SetGradientColor(RGB(0,200,184));//RGB(84,208,216)
	pGStt->SetGradientColor(COLOR_INFO);//RGB(84,208,216)
	pGStt->SetVerticalGradient();
	if (bSplit == TRUE)	pGStt->SetSplitMode(TRUE);
	pGStt->SetTextColor(RGB(255, 255, 255));
}

void CCNS_AgingChamberApp::Gf_setGradientStatic02(CGradientStatic* pGStt, CFont* pFont, BOOL bSplit) {
	pGStt->SetFont(pFont);
	pGStt->SetTextAlign(TEXT_ALIGN_LEFT);
	pGStt->SetColor(RGB(255, 255, 255));
	//pGStt->SetGradientColor(RGB(255,203,205));
	pGStt->SetGradientColor(COLOR_PRIMARY_LIGHT);
	pGStt->SetVerticalGradient();
	if (bSplit == TRUE)	pGStt->SetSplitMode(TRUE);
	pGStt->SetTextColor(RGB(255, 255, 255));
}

void CCNS_AgingChamberApp::Gf_setServerOpen() {
	/*
		if(m_pApp->m_pListenSocket->Create(50001, SOCK_STREAM))
		{ // 소켓생성
			if(!m_pApp->m_pListenSocket->Listen())
			{
				AfxMessageBox(_T("ERROR:Listen() return False"));
			}
			else
			{
	//			GetDlgItem(IDC_STT_STATUS)->SetWindowText(_T("Opened."));
			}
		}
		else
		{
			AfxMessageBox(_T("ERROR:Failed to create server socket!"));
	//		GetDlgItem(IDC_STT_STATUS)->SetWindowText(_T("Closed."));
		}
	*/
}


CString CCNS_AgingChamberApp::Load_AdminPassword() {
	CFile fp;
	char buf[64] = { 0, };
	int nFileLength;
	CString spath = _T("");
	CString sdata = _T("");

	spath.Format(_T(".\\_Admin.txt"));

	fp.Open(spath, CFile::modeRead);

	nFileLength = (int)fp.GetLength();

	if (fp) {
		if (fp.Read(buf, nFileLength)) {
			sdata = char_To_wchar(buf);
			fp.Close();
		} else {
			fp.Close();
		}
	} else {
		fp.Close();
	}

	return sdata;
}

CString CCNS_AgingChamberApp::Read_AdminPassword() {
	WIN32_FIND_DATA wfd;
	HANDLE hSearch;
	CString sdata = _T(""), spath = _T("");

	spath.Format(_T(".\\_Admin.txt"));

	hSearch = FindFirstFile(spath, &wfd);

	if (hSearch != INVALID_HANDLE_VALUE) {
		sdata = Load_AdminPassword();
	} else {
		sdata.Format(_T("Empty"));
	}

	return sdata;
}

BOOL CCNS_AgingChamberApp::procWaitRecvACK(int cmd, ULONGLONG waitTime) {
	ULONGLONG stTick = ::GetTickCount64();

	while (true) {
		ULONGLONG edTick = GetTickCount64();
		if ((edTick - stTick) > waitTime)
			return FALSE;

		if (cmd == m_nAckCmd) {
			return TRUE;
		}

		ProcessMessage();
	}
}

void CCNS_AgingChamberApp::Lf_procParseFusingSystem(int recvMain, CString packet) {
	const int retcode = _ttoi(packet.Mid(PACKET_PT_RET, 1));

	lpWorkInfo->m_nFusingRetSys[recvMain] = retcode == 0 ? FUSING_OK : FUSING_NG_PG;
}

void CCNS_AgingChamberApp::Lf_procParseFusingGroupControl(int recvMain, CString packet) {
	const int retcode = _ttoi(packet.Mid(PACKET_PT_RET, 1));

	lpWorkInfo->m_nFusingRetGrp[recvMain] = retcode == 0 ? FUSING_OK : FUSING_NG_GRP;
}

void CCNS_AgingChamberApp::Lf_procParseBmpRawDataDoneCheck(int recvMain, CString packet) {
	const int retcode = _ttoi(packet.Mid(PACKET_PT_RET, 1));

	lpWorkInfo->m_nBmpRawDoneCheck[recvMain] = retcode == 0 ? TRUE : FALSE;
}

void CCNS_AgingChamberApp::Lf_procParseMeasurePower(int recvGr, int recvMain, CString packet) {
	const int retcode = _ttoi(packet.Mid(PACKET_PT_RET, 1));

	if (retcode == 0) {
		int ptr = PACKET_PT_DATA;

		for(int i = 0; i < 4; i++)
		{
			const int len = 5;
			CString sdata = packet.Mid(ptr, len);
			const int vcc = _ttoi(sdata);
			ptr += len;

			sdata = packet.Mid(ptr, len);
			const int vdd = _ttoi(sdata);
			ptr += len;

			sdata = packet.Mid(ptr, len);
			const int vbl = _ttoi(sdata);
			ptr += len;

			sdata = packet.Mid(ptr, len);
			const int icc = _ttoi(sdata);
			ptr += len;

			sdata = packet.Mid(ptr, len);
			const int idd = _ttoi(sdata);
			ptr += len;

			sdata = packet.Mid(ptr, len);
			const int ibl = _ttoi(sdata);
			ptr += len;


			lpWorkInfo->m_nMeasVcc[recvGr][(recvMain * 4) + i] = vcc;
			lpWorkInfo->m_nMeasVdd[recvGr][(recvMain * 4) + i] = vdd;
			lpWorkInfo->m_nMeasVbl[recvGr][(recvMain * 4) + i] = vbl;
			lpWorkInfo->m_nMeasIcc[recvGr][(recvMain * 4) + i] = icc;
			lpWorkInfo->m_nMeasIdd[recvGr][(recvMain * 4) + i] = idd;
			lpWorkInfo->m_nMeasIbl[recvGr][(recvMain * 4) + i] = ibl;
		}
	}
}

void CCNS_AgingChamberApp::Lf_procParseAgingStatus(int recvGr, int recvMain, CString packet) {
	int retcode = _ttoi(packet.Mid(PACKET_PT_RET, 1));

	if (retcode == 0) {
		CString sdata;

		int ptr = PACKET_PT_DATA;
		int len = 1;

		int mainStatus = _ttoi(packet.Mid(ptr, len));
		lpWorkInfo->m_nMainStatus[recvGr][recvMain] = mainStatus;

		ptr += len;	len = 1;
		int ssaStatus = _ttoi(packet.Mid(ptr, len));
		lpWorkInfo->m_nMainSSAStatus[recvGr][recvMain] = ssaStatus;

		for (int i = 0; i < CH_OF_MAIN; i++) {
			ptr += len;	len = 1;
			sdata = packet.Mid(ptr, len);
			int errResult = _ttoi(sdata);

			ptr += len;	len = 1;
			sdata = packet.Mid(ptr, len);
			int errName = _ttoi(sdata);

			ptr += len;	len = 5;
			sdata = packet.Mid(ptr, len);
			int errValue = _ttoi(sdata);

			int chStatus = errResult;

			lpWorkInfo->m_nChStatus[recvGr][(recvMain * CH_OF_MAIN) + i] = chStatus;
			lpWorkInfo->m_nChErrResult[recvGr][(recvMain * CH_OF_MAIN) + i] = errResult;
			lpWorkInfo->m_nChErrName[recvGr][(recvMain * CH_OF_MAIN) + i] = errName;
			lpWorkInfo->m_nChErrValue[recvGr][(recvMain * CH_OF_MAIN) + i] = errValue;
		}

		/* Channel OnOff Info */
		ptr += len;	len = 3;
		sdata = packet.Mid(ptr, len);
		int chOnOffValue = _ttoi(sdata);

		for (int idx = 0; idx < CH_OF_MAIN; idx++) {
			int onoff_status = (chOnOffValue & 1 << idx) > 0 ? CH_ENABLE : CH_DISABLE;
			/*const int enable_status = (chOnOffValue & 1 << (idx + 3)) > 0 ? CH_ENABLE : CH_DISABLE;

			if (onoff_status == CH_ENABLE && enable_status == CH_DISABLE) {
				onoff_status = CH_DISABLE;
			}*/

			lpWorkInfo->m_nChOnOffStatus[recvGr][(recvMain * CH_OF_MAIN) + idx] = onoff_status;
		}

		//////////////////////////////////////////////////////////////////////////
		for (int mCh = 0; mCh < MAX_MAIN; mCh++) {	// ERROR 상태를 Check하고, 연결이 끊어진 Channel은 ERROR 상태를 Clear한다.
			if (lpWorkInfo->m_nMainEthConnect[recvGr][recvMain] == FALSE) {
				lpWorkInfo->m_nMainStatus[recvGr][recvMain] = AGING_READY;

				lpWorkInfo->m_nChErrResult[recvGr][(mCh * CH_OF_MAIN) + 0] = LIMIT_NONE;
				lpWorkInfo->m_nChErrResult[recvGr][(mCh * CH_OF_MAIN) + 1] = LIMIT_NONE;
			}
		}
		//////////////////////////////////////////////////////////////////////////
	}
}

void CCNS_AgingChamberApp::Lf_procParseFWVersion(int recvMain, CString packet) {
	CString sdata;

	int retcode = _ttoi(packet.Mid(PACKET_PT_RET, 1));
	int token = packet.Find(_T("Multi"));

	if (token == -1) {
		if (retcode == 0) {
			int mcuLen = 40;
			int fpgaLen = 17;

			sdata = packet.Mid(PACKET_PT_DATA, mcuLen);
			lpWorkInfo->m_sMainFWVersion[recvMain] = sdata;

			sdata = packet.Mid(PACKET_PT_DATA + mcuLen, fpgaLen);
			lpWorkInfo->m_sFpgaMstVersion[recvMain] = sdata;
		}
	} else {
		sdata = packet.Mid(PACKET_PT_DATA, (packet.GetLength() - 17));

		lpWorkInfo->m_sMainFWVersion[recvMain] = sdata;
	}
}

void CCNS_AgingChamberApp::Lf_procParseGotoBootDSection(CString packet) {
	int retcode = _ttoi(packet.Mid(PACKET_PT_RET, 1));

	if (retcode == 0 && m_nDownloadCountUp == TRUE) {
		m_nDownloadCountUp = FALSE;
		m_nDownloadReadyAckCount++;
	}
}

void CCNS_AgingChamberApp::Lf_procParseBmpDownloadTarget(int recvMain, CString packet) {
	int retcode = _ttoi(packet.Mid(PACKET_PT_RET, 1));

	lpWorkInfo->m_nRecvCmdACKCommon[recvMain] = retcode == 0 ? TRUE : FALSE;
}

void CCNS_AgingChamberApp::Lf_procParseAreYouReady(int recvMain, CString packet) {
	int retcode = _ttoi(packet.Mid(PACKET_PT_RET, 1));

	lpWorkInfo->m_nAreYouReady[recvMain] = retcode == 0 ? TRUE : FALSE;
}

void CCNS_AgingChamberApp::Gf_processPacket(CString strPacket) {
	CString recvPacket;
	CString recvIP;
	int IPaddr;
	int recvGr;
	int recvMain;
	int recvCMD = 0;
	int ntoken = 0;
	int target = 0;

	// Receive된 Packet에서 IP주소와 Data Packet정보를 추출한다.
	ntoken = strPacket.Find(_T("#"));
	if (ntoken == -1)	return;

	recvIP = strPacket.Left(ntoken);
	recvPacket = strPacket.Mid(ntoken + 1);

	// IP에서 Channel/Group 정보를 추출한다.
	IPaddr = _ttoi(recvIP.Right(recvIP.GetLength() - recvIP.ReverseFind(_T('.')) - 1));
	if (IPaddr == 0xFF)	return;

	recvMain = (IPaddr - 1) % MAX_MAIN;
	recvGr = (IPaddr - 1) / MAX_MAIN;

	target = _tcstol(recvPacket.Mid(PACKET_PT_SOURCE, 2), NULL, 16);

	// Receive Packet에서 Group, Command 정보를 추출한다.
	recvCMD = _tcstol(recvPacket.Mid(PACKET_PT_CMD, 2), NULL, 16);

	// ACK Receive된 Channel은 Ethernet이 연결된 것으로 간주한다.
	if (IPaddr <= (MAX_GROUP * MAX_MAIN)) {
		lpWorkInfo->m_nMainEthConnect[recvGr][recvMain] = 5;
	} else {
		if (IPaddr == 61)	lpWorkInfo->m_nGrpEthConnect[0] = 5;
		else if (IPaddr == 62)	lpWorkInfo->m_nGrpEthConnect[1] = 5;
		else if (IPaddr == 63)	lpWorkInfo->m_nGrpEthConnect[2] = 5;
		else if (IPaddr == 64)	lpWorkInfo->m_nGrpEthConnect[3] = 5;
		else if (IPaddr == 65)	lpWorkInfo->m_nGrpEthConnect[4] = 5;
		else if (IPaddr == 66)	lpWorkInfo->m_nGrpEthConnect[5] = 5;
		else if (IPaddr == 100)lpWorkInfo->m_nTLampConnect = TRUE;
	}

	// Message 처리
	switch (recvCMD) {
	case CMD_SET_FUSINGSYSTEMINFO:
		Lf_procParseFusingSystem(recvMain, recvPacket);
		break;
	case CMD_SET_FUSING_GRP_CTRL_INFO:
		Lf_procParseFusingGroupControl(recvMain, recvPacket);
		break;
	case CMD_SET_PG_BMP_DONE_CHECK:
		Lf_procParseBmpRawDataDoneCheck(recvMain, recvPacket);
		break;
	case CMD_GET_ALLPOWERMEASURE:
		Lf_procParseMeasurePower(recvGr, recvMain, recvPacket);
		break;
	case CMD_GET_AGINGSTATUS:
		Lf_procParseAgingStatus(recvGr, recvMain, recvPacket);
		break;
	case CMD_SET_PG_BMP_DOWNLOAD_TARGET:
	case CMD_SET_PG_BMP_WRITE_ADDR:
		Lf_procParseBmpDownloadTarget(recvMain, recvPacket);
		break;
	case CMD_GOTOBOOT_DSECTION:
		Lf_procParseGotoBootDSection(recvPacket);
		break;
	case CMD_SET_AGINGSTARTSTOP:
		lpWorkInfo->m_nCommonCmdACK[recvMain] = TRUE;
		break;
	case CMD_GET_FW_VERSION:
		Lf_procParseFWVersion(recvMain, recvPacket);
		break;
	default:
		break;
	}

	// ACK Receive Check는 모든 Packet처리가 완료된 이후 Set한다.
	m_nAckCmd = recvCMD;
	lpWorkInfo->m_nRecvCmdACK[recvMain] = TRUE;
}

BOOL CCNS_AgingChamberApp::tcp_sendRawDataGroup(int group, int nSize, char* pdata) {
	CString ipaddr = _T("");
	int ip_base = 0;

	ip_base = (group * MAX_MAIN) + 1;

#if 0
	int ret = 0, ma = 0, start = 0;
	int nAckCount = MAX_MAIN;

	start = (group * MAX_MAIN);

	for (ma = 0; ma < MAX_MAIN; ma++) {
		if (lpWorkInfo->m_nMainEthConnect[group][ma] == FALSE)
			continue;

		if (m_pListenSocket->SendToTCP(m_pClientSocket[ma + start], nSize, pdata) == FALSE)
			nAckCount--;
	}

	if (nAckCount == MAX_MAIN)	return TRUE;
	else						return FALSE;
#else
	int ret = 0, ma = 0;
	int nAckCount = MAX_MAIN;

	for (ma = 0; ma < MAX_MAIN; ma++) {
		if (lpWorkInfo->m_nMainEthConnect[group][ma] == FALSE)
			continue;

		ipaddr.Format(_T("192.168.10.%d"), (ip_base + ma));

		if (m_pUDPSocket->SendToUDP(ipaddr, nSize, pdata) == FALSE)
			nAckCount--;
	}

	if (nAckCount == MAX_MAIN)	return TRUE;
	else						return FALSE;
#endif
}

BOOL CCNS_AgingChamberApp::Gf_getBmpDoneCheck(int group) {

	ULONGLONG sTick = ::GetTickCount64();

	while (true) {
		int nAckCount = MAX_MAIN;

		for (int ma = 0; ma < MAX_MAIN; ma++) {
			if ((lpWorkInfo->m_nMainEthConnect[group][ma] != 0) && (lpWorkInfo->m_nBmpRawDoneCheck[ma] == FALSE)) {
				nAckCount--;
			}
		}

		// 모든 Main에서 ACK가 전송 되었으면 Return TRUE
		if (nAckCount == MAX_MAIN)
			break;

		// ACK Wait Time Check
		ULONGLONG eTick = ::GetTickCount64();
		if ((eTick - sTick) > 3000)
			return FALSE;

		ProcessMessage();
	}

	return TRUE;
}

//#####################################################################################################################
void CCNS_AgingChamberApp::Gf_initComPortOpen() {
	CString sdata;
	CString comPort;

	comPort.Format(_T("COM%d"), lpSystemInfo->m_nTempComtPort);
	if (Gf_setRs232PortOpen(comPort, 57600) == TRUE) {
		lpWorkInfo->m_bRs232Open = TRUE;
		Gf_writeMLog(_T("Comport"), _T("Open Ok"));
	} else {
		lpWorkInfo->m_bRs232Open = FALSE;
		Gf_writeMLog(_T("Comport"), _T("Open Fail"));
	}
}

BOOL CCNS_AgingChamberApp::Gf_setRs232PortOpen(CString portName, DWORD dwBaud) {
	m_pRs232Ctrl->rs232_ClosePort();
	delayMs(10);

	if (m_pRs232Ctrl->rs232_OpenPort(portName, dwBaud) == TRUE) {
		return TRUE;
	} else {
		return FALSE;
	}
}

BOOL CCNS_AgingChamberApp::Gf_sendRs232Data(unsigned char* sendmsg, unsigned long dwsize) {
	return m_pRs232Ctrl->rs232_WritePort(sendmsg, dwsize);
}

//#####################################################################################################################
// UDP 관련 함수
BOOL CCNS_AgingChamberApp::udp_sendPacketUDP(CString ip, int target, int nID, int nCommand, int nSize, char* pdata, int recvACK, ULONGLONG waitTime) {
	int datalen = 0;
	int packetlen = 0;
	BYTE nChkSum = 0;
	char szbuff[5] = { 0, };
	char sendPacket[PACKET_MAX_LEN] = { 0, };

	datalen = nSize;

	// data 앞까지 Packet 생성
	sprintf_s(sendPacket, "%cA1%02X%02X%02X%04X", PACKET_STX, target, nID, nCommand, datalen);

	/* test */
	//sprintf_s(sendPacket, "%cA1A200C100400012000400050001000700880110012001300140", PACKET_STX);
	//sprintf_s(sendPacket, "%cA1A200C100400005050000800060000800050120008000400035", PACKET_STX);

	// data를 포함하여 packet 생성. hex로 전송할 data가 있으므로 memcpy를 사용
	packetlen = (int)strlen(sendPacket);

	memcpy(&sendPacket[packetlen], pdata, datalen);

	// data 를 포함한 packet의 길이를 구한다.
	packetlen += datalen;

	// 생성된 Packet을 이용하여 CheckSum을 구한다.
	for (int j = 1; j < packetlen; j++)		// Check Sum
	{
		nChkSum += sendPacket[j];
	}
	sprintf_s(szbuff, "%02X%c", nChkSum, 0x03);

	// Checksum과 ETX 3byte를 붙여 다시 Packet을 만든다.
	memcpy(&sendPacket[packetlen], szbuff, 3);
	packetlen += 3;

	if (target == TARGET_CTRL) {
		if (packetlen % 2 != 0)//무조건 짝수 패킷으로만 보내야 한다.
		{
			packetlen++;
			sendPacket[packetlen] = 0x0A;
		}
	}

	// Packet의 마지막에 String의 끝을 알리기 위하여 NULL을 추가한다.
	sendPacket[packetlen] = 0x00;

	// Send Log를 기록
#if	(DEBUG_COMM_LOG==1)
	char szlog[1024 * 8] = { 0, };
	sprintf_s(szlog, "[%s] %s", wchar_To_char(ip.GetBuffer(0)), sendPacket);
	m_pApp->Gf_fucWriteMLog("<<UDP Send>>", szlog);
#endif

	// 생성된 Packet을 전송.
	UINT ret = TRUE;

	/*wchar_t text1[66560];
	mbstowcs(text1, sendPacket, strlen(sendPacket) + 1);
	OutputDebugString(_T("udp: "));
	OutputDebugString(text1);
	OutputDebugString(_T("\r\n"));*/

	m_pUDPSocket->SendToUDP(ip, packetlen, sendPacket);

	// ACK Receive
	m_nAckCmd = 0;
	if (recvACK == ACK) {
		if (procWaitRecvACK(nCommand, waitTime) == TRUE)
			ret = TRUE;
		else
			ret = FALSE;
	}

	return ret;
}

BOOL CCNS_AgingChamberApp::udp_sendPacketUDPGroup(int group, int target, int nID, int nCommand, int nSize, char* pdata, int recvACK, ULONGLONG waitTime) {
	BOOL bRet = FALSE;
	CString ipaddr = 0;
	int ip_base = 0;
	int ma = 0;
	int ret = 0;

	// Receive ACK Flag를 초기화한다.
	ZeroMemory(lpWorkInfo->m_nRecvCmdACK, sizeof(lpWorkInfo->m_nRecvCmdACK));
	ZeroMemory(lpWorkInfo->m_nCommonCmdACK, sizeof(lpWorkInfo->m_nCommonCmdACK));

	ip_base = (group * MAX_MAIN) + 1;

	for (ma = 0; ma < MAX_MAIN; ma++) {
		if (lpWorkInfo->m_nMainEthConnect[group][ma] == FALSE)
			continue;

		ipaddr.Format(_T("192.168.10.%d"), (ip_base + ma));
		udp_sendPacketUDP(ipaddr, target, nID, nCommand, nSize, pdata, NACK, waitTime);
	}

	if (recvACK != ACK) {
		return TRUE;
	}

	if (nCommand == CMD_SET_FUSINGSYSTEMINFO || nCommand == CMD_SET_AGINGSTARTSTOP) {
		delayMs(100);
	} else {
		delayMs(10);
	}

	const ULONGLONG sTick = ::GetTickCount64();

	while (true) {
		int nAckCount = MAX_MAIN;
		for (int ma = 0; ma < MAX_MAIN; ma++) {
			if ((lpWorkInfo->m_nMainEthConnect[group][ma] != 0) && (lpWorkInfo->m_nRecvCmdACK[ma] == FALSE)) {
				nAckCount--;
			}
		}

		// 모든 Main에서 ACK가 전송 되었으면 Return TRUE
		if (nAckCount == MAX_MAIN)
			return TRUE;

		// ACK Wait Time Check
		const ULONGLONG eTick = ::GetTickCount64();
		if ((eTick - sTick) > waitTime)
			return FALSE;

		ProcessMessage();
	}
}