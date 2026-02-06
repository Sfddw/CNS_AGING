#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


typedef struct _ST_MODELINFO_ {
	// Signal Setting
	int		m_nOddSignalType;
	int		m_nOddSignalBit;
	int		m_nOddSignalPixel;
	int		m_nOddBitSwap;
	int		m_nOddLvdsRsSel;
	int		m_nOddOddEvenSel;
	int		m_nMstDpModuleSet;

	int		m_nEvenSignalType;
	int		m_nEvenSignalBit;
	int		m_nEvenSignalPixel;
	int		m_nEvenBitSwap;
	int		m_nEvenLvdsRsSel;
	int		m_nEvenOddEvenSel;
	int		m_nSlvDpModuleSet;

	// Timing Setting
	float	m_fOddMainClock;
	int		m_nOddHorTotal;
	int		m_nOddHorActive;
	int		m_nOddHorWidth;
	int		m_nOddHorBackPorch;
	int		m_nOddHorFrontPorch;
	int		m_nOddVerTotal;
	int		m_nOddVerActive;
	int		m_nOddVerWidth;
	int		m_nOddVerBackPorch;
	int		m_nOddVerFrontPorch;

	float	m_fEvenMainClock;
	int		m_nEvenHorTotal;
	int		m_nEvenHorActive;
	int		m_nEvenHorWidth;
	int		m_nEvenHorBackPorch;
	int		m_nEvenHorFrontPorch;
	int		m_nEvenVerTotal;
	int		m_nEvenVerActive;
	int		m_nEvenVerWidth;
	int		m_nEvenVerBackPorch;
	int		m_nEvenVerFrontPorch;

	// Power Sequence SET
	int		m_nOddPwrOnSeqSel1;
	int		m_nOddPwrOnSeqSel2;
	int		m_nOddPwrOnSeqSel3;
	int		m_nOddPwrOnSeqSel4;
	int		m_nOddPwrOnSeqSel5;
	int		m_nOddPwrOnSeqSel6;
	int		m_nOddPwrOnSeqSel7;
	int		m_nOddPwrOnSeqSel8;
	int		m_nOddPwrOnSeqSel9;
	int		m_nOddPwrOnSeqSel10;
	int		m_nOddPwrOnSeqSel11;

	int		m_nOddPwrOnSeqDelay1;
	int		m_nOddPwrOnSeqDelay2;
	int		m_nOddPwrOnSeqDelay3;
	int		m_nOddPwrOnSeqDelay4;
	int		m_nOddPwrOnSeqDelay5;
	int		m_nOddPwrOnSeqDelay6;
	int		m_nOddPwrOnSeqDelay7;
	int		m_nOddPwrOnSeqDelay8;
	int		m_nOddPwrOnSeqDelay9;
	int		m_nOddPwrOnSeqDelay10;

	int		m_nOddPwrOffSeqSel1;
	int		m_nOddPwrOffSeqSel2;
	int		m_nOddPwrOffSeqSel3;
	int		m_nOddPwrOffSeqSel4;
	int		m_nOddPwrOffSeqSel5;
	int		m_nOddPwrOffSeqSel6;
	int		m_nOddPwrOffSeqSel7;
	int		m_nOddPwrOffSeqSel8;
	int		m_nOddPwrOffSeqSel9;
	int		m_nOddPwrOffSeqSel10;
	int		m_nOddPwrOffSeqSel11;

	int		m_nOddPwrOffSeqDelay1;
	int		m_nOddPwrOffSeqDelay2;
	int		m_nOddPwrOffSeqDelay3;
	int		m_nOddPwrOffSeqDelay4;
	int		m_nOddPwrOffSeqDelay5;
	int		m_nOddPwrOffSeqDelay6;
	int		m_nOddPwrOffSeqDelay7;
	int		m_nOddPwrOffSeqDelay8;
	int		m_nOddPwrOffSeqDelay9;
	int		m_nOddPwrOffSeqDelay10;

	int		m_nEvenPwrOnSeqSel1;
	int		m_nEvenPwrOnSeqSel2;
	int		m_nEvenPwrOnSeqSel3;
	int		m_nEvenPwrOnSeqSel4;
	int		m_nEvenPwrOnSeqSel5;
	int		m_nEvenPwrOnSeqSel6;
	int		m_nEvenPwrOnSeqSel7;
	int		m_nEvenPwrOnSeqSel8;
	int		m_nEvenPwrOnSeqSel9;
	int		m_nEvenPwrOnSeqSel10;
	int		m_nEvenPwrOnSeqSel11;

	int		m_nEvenPwrOnSeqDelay1;
	int		m_nEvenPwrOnSeqDelay2;
	int		m_nEvenPwrOnSeqDelay3;
	int		m_nEvenPwrOnSeqDelay4;
	int		m_nEvenPwrOnSeqDelay5;
	int		m_nEvenPwrOnSeqDelay6;
	int		m_nEvenPwrOnSeqDelay7;
	int		m_nEvenPwrOnSeqDelay8;
	int		m_nEvenPwrOnSeqDelay9;
	int		m_nEvenPwrOnSeqDelay10;

	int		m_nEvenPwrOffSeqSel1;
	int		m_nEvenPwrOffSeqSel2;
	int		m_nEvenPwrOffSeqSel3;
	int		m_nEvenPwrOffSeqSel4;
	int		m_nEvenPwrOffSeqSel5;
	int		m_nEvenPwrOffSeqSel6;
	int		m_nEvenPwrOffSeqSel7;
	int		m_nEvenPwrOffSeqSel8;
	int		m_nEvenPwrOffSeqSel9;
	int		m_nEvenPwrOffSeqSel10;
	int		m_nEvenPwrOffSeqSel11;

	int		m_nEvenPwrOffSeqDelay1;
	int		m_nEvenPwrOffSeqDelay2;
	int		m_nEvenPwrOffSeqDelay3;
	int		m_nEvenPwrOffSeqDelay4;
	int		m_nEvenPwrOffSeqDelay5;
	int		m_nEvenPwrOffSeqDelay6;
	int		m_nEvenPwrOffSeqDelay7;
	int		m_nEvenPwrOffSeqDelay8;
	int		m_nEvenPwrOffSeqDelay9;
	int		m_nEvenPwrOffSeqDelay10;

	// Power Voltage Setting
	float	m_fOddVoltVcc;
	float	m_fOddVoltVdd;
	float	m_fOddVoltVbl;
	float	m_fOddVoltVbr;
	float	m_fOddVoltVccOffset;
	float	m_fOddVoltVddOffset;
	float	m_fOddVoltVblOffset;
	float	m_fEvenVoltVcc;
	float	m_fEvenVoltVdd;
	float	m_fEvenVoltVbl;
	float	m_fEvenVoltVbr;
	float	m_fEvenVoltVccOffset;
	float	m_fEvenVoltVddOffset;
	float	m_fEvenVoltVblOffset;

	// Power Limit Setting
	float	m_fOddLimitVccLow;
	float	m_fOddLimitVccHigh;
	float	m_fOddLimitIccLow;
	float	m_fOddLimitIccHigh;
	float	m_fOddLimitVddLow;
	float	m_fOddLimitVddHigh;
	float	m_fOddLimitIddLow;
	float	m_fOddLimitIddHigh;
	float	m_fOddLimitVblLow;
	float	m_fOddLimitVblHigh;
	float	m_fOddLimitIblLow;
	float	m_fOddLimitIblHigh;
	float	m_fEvenLimitVccLow;
	float	m_fEvenLimitVccHigh;
	float	m_fEvenLimitIccLow;
	float	m_fEvenLimitIccHigh;
	float	m_fEvenLimitVddLow;
	float	m_fEvenLimitVddHigh;
	float	m_fEvenLimitIddLow;
	float	m_fEvenLimitIddHigh;
	float	m_fEvenLimitVblLow;
	float	m_fEvenLimitVblHigh;
	float	m_fEvenLimitIblLow;
	float	m_fEvenLimitIblHigh;

	int		m_nOddInvMode;
	int		m_nOddDimmingSelect;
	int		m_nOddStringCurrent;
	int		m_nOddStringCount;
	int		m_nOddPwmFreq;
	int		m_nOddPwmDuty;
	int		m_nOddUserCableCheck;

	int		m_nEvenInvMode;
	int		m_nEvenDimmingSelect;
	int		m_nEvenStringCurrent;
	int		m_nEvenStringCount;
	int		m_nEvenPwmFreq;
	int		m_nEvenPwmDuty;
	int		m_nEvenUserCableCheck;


	////////////////////////////////////
	int		m_nAgingTotalTime;
	int		m_nAgingOnOffSet;
	int		m_nAgingOnTimeSet;
	int		m_nAgingOffTimeSet;
	int		m_nPatternTotalCount;
	CString	m_sPatternName[MAX_PATTERN];

	///////////////////////////////////////////
	// Scenario Information   20-12-22 시나리오 추가 - [MAX_SCENARIO] 수만큼 늘림 name 추가
	CString	m_sSceName[MAX_SCENARIO];

	int		m_nSceStepEnable[MAX_SCENARIO][SCE_MAX_STEP];
	int		m_nSceAgingTime[MAX_SCENARIO][SCE_MAX_STEP];
	CString	m_sScePatternGroup[MAX_SCENARIO][SCE_MAX_STEP];

	float	m_fOddSceSetVcc[MAX_SCENARIO][SCE_MAX_STEP];
	float	m_fEvenSceSetVcc[MAX_SCENARIO][SCE_MAX_STEP];

	float	m_fOddSceSetVdd[MAX_SCENARIO][SCE_MAX_STEP];
	float	m_fEvenSceSetVdd[MAX_SCENARIO][SCE_MAX_STEP];

	float	m_fOddSceSetVbl[MAX_SCENARIO][SCE_MAX_STEP];
	float	m_fEvenSceSetVbl[MAX_SCENARIO][SCE_MAX_STEP];

	float	m_fOddSceSetDotClk[MAX_SCENARIO][SCE_MAX_STEP];
	float	m_fEvenSceSetDotClk[MAX_SCENARIO][SCE_MAX_STEP];

	int		m_nSceSetOnOff[MAX_SCENARIO][SCE_MAX_STEP];
	int		m_nSceSetDelay[MAX_SCENARIO][SCE_MAX_STEP];

	float	m_fTempHighLimit;
	float	m_fTempLowLimit;

	CString m_oddGPIO0Name;
	CString m_oddGPIO1Name;
	CString m_oddGPIO2Name;
	CString m_oddGPIO3Name;
	CString m_oddGPIO4Name;
	CString m_oddGPIO5Name;

	CString m_evenGPIO0Name;
	CString m_evenGPIO1Name;
	CString m_evenGPIO2Name;
	CString m_evenGPIO3Name;
	CString m_evenGPIO4Name;
	CString m_evenGPIO5Name;

	int		m_OddPwrOffDelay = 0;
	int		m_EvenPwrOffDelay = 0;

	///////////////////////////////////////////

	/*알람 설정 시간 변수 추가*/
	long		m_nAlarmTotalTime[MAX_ALARM] = { 0, };

}MODELINFO, * LPMODELINFO;


typedef struct _ST_WORKINFO_ {
	DWORD	m_nMeasureWriteTick;
	char	m_nFusingRetSys[MAX_MAIN];
	char	m_nFusingRetGrp[MAX_GROUP];
	char	m_nBmpRawDoneCheck[MAX_MAIN];
	char	m_nAreYouReady[MAX_MAIN];
	char	m_nRecvCmdACK[MAX_MAIN];
	char	m_nCommonCmdACK[MAX_MAIN];
	char	m_nRecvCmdACKCommon[MAX_MAIN];
	int		m_nAgingIDType[MAX_GROUP];
	CString m_sAgingIDInfo[MAX_GROUP][MAX_CHANNEL];
	BOOL	m_bAgingOpeChInfo[MAX_GROUP][MAX_CHANNEL];
	char	m_nSRunnerRetSys[MAX_MAIN];
	char	m_nCalibration[MAX_GROUP][MAX_MAIN];
	char	m_nBmpAckCheck[MAX_MAIN];

	int		m_nGroupStatus[MAX_GROUP];
	int		m_nGroupStatusOld[MAX_GROUP];
	int		m_nGroupElapsedTime[MAX_GROUP];
	DWORD	m_nAgingTotalTime[MAX_GROUP];
	DWORD	m_nAgingTimeOut[MAX_GROUP];
	DWORD	m_nAgingTimeSec[MAX_GROUP];
	int		m_nMainStatus[MAX_GROUP][MAX_MAIN];
	int		m_nChStatus[MAX_GROUP][MAX_CHANNEL];
	int		m_nChStatusOld[MAX_GROUP][MAX_CHANNEL];
	int		m_nChErrResult[MAX_GROUP][MAX_CHANNEL];
	int		m_nChErrName[MAX_GROUP][MAX_CHANNEL];
	int		m_nChErrValue[MAX_GROUP][MAX_CHANNEL];

	int		m_nMainSSAStatus[MAX_GROUP][MAX_MAIN];
	int		m_nMainEthConnect[MAX_GROUP][MAX_MAIN];
	int		m_nGrpEthConnect[MAX_GROUP];
	int		m_bRs232Open;
	int		m_nTLampConnect;
	int		m_nMeasVcc[MAX_GROUP][MAX_CHANNEL];
	int		m_nMeasIcc[MAX_GROUP][MAX_CHANNEL];
	int		m_nMeasVdd[MAX_GROUP][MAX_CHANNEL];
	int		m_nMeasIdd[MAX_GROUP][MAX_CHANNEL];
	int		m_nMeasVbl[MAX_GROUP][MAX_CHANNEL];
	int		m_nMeasIbl[MAX_GROUP][MAX_CHANNEL];

	float	m_fTempReadVal[TEMP_POINT * 2];
	CString m_sMainFWVersion[MAX_MAIN];
	CString m_sFpgaMstVersion[MAX_MAIN];
	CString m_sFpgaSlvVersion[MAX_MAIN];

	// Group Control Board 
	int		m_nGroupCtrlMeasErrResult[MAX_GROUP];
	int		m_nGroupCtrlMeasErrName[MAX_GROUP];
	int		m_nGroupCtrlMeasErrValue[MAX_GROUP];

	BYTE	m_nTowerStatus;
	BOOL	m_bAlarmOccur;
	CString	m_sAlarmName;

#if (DEBUG_RECV_COUNT==1)
	BYTE	nDebugAckRecv;
#endif
	int		m_runSceStep[MAX_GROUP];						// Scenario Step 번호
	CTime	m_runSceStartTime[MAX_GROUP];					// Scenario 시작 시간
	CTime	m_runSceNextTime[MAX_GROUP];					// Scenario 종료 시간
	int		m_runScePatternCount[MAX_GROUP];				// Scenario의 Pattern 개수
	CString	m_runScePatternName[MAX_GROUP][MAX_PATTERN];	// Scenario의 Pattern 목록
	int		m_runScePatternScan[MAX_GROUP];					// Scenario의 Pattern Scan(Interval) 시간.

	int		m_runSceStepEnable[MAX_GROUP][SCE_MAX_STEP];	// Scenario Step Enable/Disable
	int		m_runSceAgingTime[MAX_GROUP][SCE_MAX_STEP];		// Scenario 시간
	CString	m_runScePatternGroup[MAX_GROUP][SCE_MAX_STEP];	// Scenario의 Pattern Group 이름

	float	m_runSceSetVccMst[MAX_GROUP][SCE_MAX_STEP];		// Scenario의 Vcc 설정 값
	float	m_runSceSetVccSlv[MAX_GROUP][SCE_MAX_STEP];		// Scenario의 Vcc 설정 값

	float	m_runSceSetVddMst[MAX_GROUP][SCE_MAX_STEP];		// Scenario의 VDD 설정 값
	float	m_runSceSetVddSlv[MAX_GROUP][SCE_MAX_STEP];		// Scenario의 VDD 설정 값

	float	m_runSceSetVblMst[MAX_GROUP][SCE_MAX_STEP];		// Scenario의 Vbl 설정 값
	float	m_runSceSetVblSlv[MAX_GROUP][SCE_MAX_STEP];		// Scenario의 Vbl 설정 값

	float	m_runSceSetDotCLKMst[MAX_GROUP][SCE_MAX_STEP];		// Scenario의 Dot Clock 설정 값
	float	m_runSceSetDotCLKSlv[MAX_GROUP][SCE_MAX_STEP];	// Scenario의 Dot Clock 설정 값

	int		m_runSceSetOnOff[MAX_GROUP][SCE_MAX_STEP];		// Scenario의 Power On/Off 설정
	int		m_runSceSetDelay[MAX_GROUP][SCE_MAX_STEP];		// Secnario의 Power On/Off 시간

	CString	m_dummyVccMst;
	CString	m_dummyVccSlv;
	CString	m_dummyVddMst;
	CString	m_dummyVddSlv;
	CString m_dummyVblMst;
	CString m_dummyVblSlv;
	CString	m_dummyMClk_Odd;
	CString	m_dummyMClk_Even;

	int		m_nInterfaceConnect[MAX_GROUP][MAX_CHANNEL];
	int		m_nUserCableConnect0[MAX_GROUP][MAX_CHANNEL];
	int		m_nUserCableConnect1[MAX_GROUP][MAX_CHANNEL];
	int		m_nUserCableConnect2[MAX_GROUP][MAX_CHANNEL];
	int		m_nUserCableConnect3[MAX_GROUP][MAX_CHANNEL];
	int		m_nMergyBdConnect0[MAX_GROUP][MAX_CHANNEL];
	int		m_nMergyBdConnect1[MAX_GROUP][MAX_CHANNEL];
	int		m_nConnectCheckError[MAX_GROUP];

	int		m_nUserCableCheck[MAX_GROUP][2];
	int		m_nInterface[MAX_GROUP][2];

	BYTE	m_nSRunnerStatus;
	char	m_nSRunnerReadBuf[1024];

	BYTE	m_nDInStatus1;
	BYTE	m_nDInStatus2;
	BYTE	m_nDInStatus3;
	BYTE	m_nDOut;

	BOOL	m_bHostComuChk;
	CString m_sUserName;
	CString m_sUserID;
	CString m_sPanelID[MAX_GROUP][MAX_CHANNEL];
	char	m_nAgingMes[MAX_GROUP][MAX_CHANNEL];

	DWORD	m_nScenarioTimeOut[MAX_GROUP];
	int		m_nScenarioIndex[MAX_GROUP];
	int		m_nTempCheckTime;
	int		m_nPidCountGroup[MAX_GROUP];

	CString m_sPidInput;

	DWORD	m_nOnDelay[MAX_GROUP][2];
	DWORD	m_nOffDelay[MAX_GROUP][2];

	int		m_nTempLowStatus;
	int		m_nTempHighStatus;
	int		m_nTempAlarmHighStatus;
	int		m_nTempAlarmLowStatus;

	/* 알람 설정 경과 시간 변수 추가 */
	long	m_nAlarmTotalTime[MAX_GROUP][MAX_ALARM];
	long	m_nAlarmTimeOut[MAX_GROUP][MAX_ALARM] = { -1, };

	int		m_nChOnOffStatus[MAX_GROUP][MAX_CHANNEL];
}WORKINFO, * LPWORKINFO;



typedef struct _ST_SYSTEMINFO_ {
	CString		m_sLastModelGroup[MAX_GROUP];
	CString		m_sLastModelName[MAX_GROUP];
	CString		m_sLastPatternGroup[MAX_GROUP];
	CString		m_sLastPatternScan[MAX_GROUP];
	int			m_sLastTimeOut[MAX_GROUP];

	CString		m_sEqpName;
	int			m_nTempComtPort;
	int			m_nTempRecoPort;
	int			m_nControllerPort;
	float		m_fFixTempSet;

	int			m_nTempTimeSet;
	int			m_nTempReadTime;
	int			m_nTempRunHour;
	int			m_nTempRunMin;
	int			m_nAgingSystem;
	int			m_nLogInterval;
	int			m_nPatternRolling;
	float		m_fTempCheck;
	int			m_nTempCheckTime;
	int			m_nEthInitTime;
	int			m_nTurnOffAfterAging;

	float		m_fTempHighLimit;
	float		m_fTempLowLimit;

}SYSTEMINFO, * LPSYSTEMINFO;

typedef struct _ST_CLIENTINFO_ {
	BOOL AckRcv;
	BOOL m_bConnection[200];
	CString m_sClinetIP[200];
	UINT m_hClientSocket[200];

} CLIENTINFO, * LPCLIENTINFO;
