
// CNS_AgingChamber.h : PROJECT_NAME 응용 프로그램에 대한 주 헤더 파일입니다.
//

#pragma once

#ifndef __AFXWIN_H__
#error "PCH에 대해 이 파일을 포함하기 전에 'stdafx.h'를 포함합니다."
#endif

#include "resource.h"		// 주 기호입니다.
#include "Pattern.h"
#include "Command.h"
#include "BMPDownload.h"
#include "Rs232Ctrl.h"
#include "UDPSocket.h"

// CCNS_AgingChamberApp:
// 이 클래스의 구현에 대해서는 CNS_AgingChamber.cpp을 참조하십시오.
//

class CCNS_AgingChamberApp : public CWinAppEx {
public:
	CCNS_AgingChamberApp();

	CUDPSocket* m_pUDPSocket;
	CCommand* m_pCommand;
	CPattern* m_pPattern;
	CBMPDownload* m_pBmpMod;
	CRs232Ctrl* m_pRs232Ctrl;

	LPMODELINFO			GetModelInfo();
	LPSYSTEMINFO		GetSystemInfo();
	LPWORKINFO			GetWorkInfo();
	LPCLIENTINFO		GetClientInfo();

	LPMODELINFO			lpModelInfo;
	LPSYSTEMINFO		lpSystemInfo;
	LPWORKINFO			lpWorkInfo;

	// 재정의입니다.
public:
	virtual BOOL InitInstance();

	// 구현입니다.

	DECLARE_MESSAGE_MAP()

public:
	virtual int ExitInstance();
	void	Gf_writeMLog(CString Event, CString Data);
	void	Gf_writeMLog(char Event[MLOG_LENGTH], char Data[MLOG_LENGTH]);
	void	Gf_writeData(char Event[MLOG_LENGTH], char Data[MLOG_LENGTH]);
	void	Gf_writePowerSensingLog(int group);
	void	Gf_writeAlarmLog(CString Event, CString Data);
	void	Gf_writeAlarmLog(char Event[MLOG_LENGTH], char Data[MLOG_LENGTH]);
	void	Gf_writeAlarmData(char Event[MLOG_LENGTH], char Data[MLOG_LENGTH]);
	void	Gf_writeWorkingRatio(int group, int startend);
	void	Gf_loadSystemInfo();
	BOOL	Gf_loadModelInfo(CString groupName, CString modelName);
	void	Gf_setGradientStatic01(CGradientStatic* pGStt, CFont* pFont, BOOL bSplit = FALSE);
	void	Gf_setGradientStatic02(CGradientStatic* pGStt, CFont* pFont, BOOL bSplit = FALSE);
	void	Gf_setServerOpen();
	BOOL	Gf_getBmpDoneCheck(int group);
	BOOL	Gf_setRs232PortOpen(CString portName, DWORD dwBaud);
	BOOL	Gf_sendRs232Data(unsigned char* sendmsg, unsigned long dwsize);
	void	Gf_initComPortOpen();

	BOOL	procWaitRecvACK(int cmd, ULONGLONG waitTime);
	void	Lf_procParseFusingSystem(int recvMain, CString packet);
	void	Lf_procParseFusingGroupControl(int recvMain, CString packet);
	void	Lf_procParseBmpRawDataDoneCheck(int recvMain, CString packet);
	void	Lf_procParseMeasurePower(int recvGr, int recvMain, CString packet);
	void	Lf_procParseAgingStatus(int recvGr, int recvMain, CString packet);
	void	Lf_procParseFWVersion(int recvMain, CString packet);
	void	Lf_procParseGotoBootDSection(CString packet);
	void	Lf_procParseBmpDownloadTarget(int recvMain, CString packet);
	void	Lf_procParseAreYouReady(int recvMain, CString packet);
	void	Gf_processPacket(CString strPacket);

	BOOL	tcp_sendRawDataGroup(int group, int nSize, char* pdata);

	int		m_nLogFlagAccessing;
	int		m_nAlarmLogFlagAccessing;
	int		m_actGroup;
	int		m_nSceIndex[MAX_GROUP];
	int		m_nAckCmd;
	int		m_nDownloadCountUp;
	int		m_nDownloadReadyAckCount;

	UINT	m_pClientSocket[66];
	UINT	m_pDioSocket;

	BOOL	m_bThreadStartGroup[MAX_GROUP];
	BOOL	m_bScenarioModeGroup[MAX_GROUP];
	BOOL	m_bThreadPtnRollingHold[MAX_GROUP];
	//	BOOL	m_bRs232Open;
	BOOL	m_bUserIdMaster;
	BOOL	m_bUserIdTs;

	CString m_softwareTitle;
	BOOL	m_bProcExit;



	BOOL udp_sendPacketUDPGroup(int group, int target, int nID, int nCommand, int nSize, char* pdata, int recvACK = ACK, ULONGLONG waitTime = ACK_WAIT_TIME);
	BOOL udp_sendPacketUDP(CString ip, int target, int nID, int nCommand, int nSize, char* pdata, int recvACK = ACK, ULONGLONG waitTime = ACK_WAIT_TIME);


	CString Load_AdminPassword();
	CString Read_AdminPassword();

	void Lf_initCreateUdpSocket();

protected:
	BOOL Lf_initLocalHostIPAddress();
	void Lf_initGlobalVariable();
	void Lf_initCreateFolder();
	void Lf_initProgramTitle();
	void Lf_initLoadModelInfo();

};

extern CCNS_AgingChamberApp theApp;
extern CCNS_AgingChamberApp* m_pApp;