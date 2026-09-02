
// CNS_AgingChamberDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "CNS_AgingChamberDlg.h"
#include "ModelBase.h"
#include "PatternInfo.h"
#include "MessageError.h"
#include "MessageQuestion.h"
#include "AutoFirmware.h"
#include "BmpInfo.h"
#include "System.h"
#include "ErrorMassgeView.h"
#include "UserId.h"
#include "SensorView.h"
#include "CompleteMessageView.h"
#include "CAlarmMessageView.h"
#include "CAlarmMessageViewThread.h"
#include "CErrorHistoryView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
UINT ThreadPatternRollingGroupA(LPVOID pParam) {
	CCNS_AgingChamberDlg* pDRAUTODlg = (CCNS_AgingChamberDlg*)pParam;

	int group = GROUP_A;
	int ptn_index = 0;
	int ptn_count = 0;
	BOOL bPtnInfoLoad = TRUE;
	CString ptn_name, ptn_nameold, sdata;
	ULONGLONG ptn_stick = 0, ptn_etick = 0, onoff_delay = 0, onoff_stick = 0, onoff_etick = 0, ssa_seton_delay = 0, out_etick = 0;
	CTime sce_stime, sce_etime, tmpTime;
	int onoff_en = OFF, onoff_status = ON;
	int ssa_en = OFF, ssa_seton = FALSE, ssa_mode = FALSE;
	CAlarmMessageViewThread* alarmViewThread[MAX_ALARM];

	while (true) {
		if (m_pApp->m_bThreadStartGroup[group] == START) {
			// 현재 Scenario Index의 Pattern 정보를 Load한다.
			if (bPtnInfoLoad == TRUE) {
				if (m_pApp->m_bScenarioModeGroup[group] == TRUE) {	// Scenario Mode일 경우
					if (m_pApp->lpWorkInfo->m_runSceStepEnable[group][m_pApp->m_nSceIndex[group]] == TRUE) {
						bPtnInfoLoad = FALSE;
						ptn_index = 0;

						ptn_stick = ::GetTickCount64();

						// Scenario의 시작 시간과 종료 시간을 설정한다.
						if (pDRAUTODlg->m_bPreviousFlag[group] == TRUE) {
							pDRAUTODlg->m_bPreviousFlag[group] = FALSE;
							sce_stime = CTime::GetCurrentTime();
							sce_etime = sce_stime + CTimeSpan(0, 0, m_pApp->lpWorkInfo->m_nScenarioTimeOut[group], 0);
						} else {
							sce_stime = CTime::GetCurrentTime();
							sce_etime = sce_stime + CTimeSpan(0, 0, m_pApp->lpWorkInfo->m_runSceAgingTime[group][m_pApp->m_nSceIndex[group]], 0);
							m_pApp->lpWorkInfo->m_nScenarioTimeOut[group] = m_pApp->lpWorkInfo->m_runSceAgingTime[group][m_pApp->m_nSceIndex[group]];
						}

						// Scenario의 Pattern Group의 정보를 Load한다.
						CString ptnGroup;
						ptnGroup = m_pApp->lpWorkInfo->m_runScePatternGroup[group][m_pApp->m_nSceIndex[group]];
						pDRAUTODlg->Gf_loadScenarioPatternList(group, ptnGroup, &ssa_en, &ssa_seton, &ssa_mode);

						float vccMst = 0.0, vccSlv = 0.0, vddMst = 0.0, vddSlv = 0.0, vblMst = 0.0, vblSlv = 0.0, clk1 = 0.0, clk2 = 0.0, vsync = 0.0;

						vccMst = m_pApp->lpWorkInfo->m_runSceSetVccMst[group][m_pApp->m_nSceIndex[group]];
						vccSlv = m_pApp->lpWorkInfo->m_runSceSetVccSlv[group][m_pApp->m_nSceIndex[group]];

						vddMst = m_pApp->lpWorkInfo->m_runSceSetVddMst[group][m_pApp->m_nSceIndex[group]];
						vddSlv = m_pApp->lpWorkInfo->m_runSceSetVddSlv[group][m_pApp->m_nSceIndex[group]];

						vblMst = m_pApp->lpWorkInfo->m_runSceSetVblMst[group][m_pApp->m_nSceIndex[group]];
						vblSlv = m_pApp->lpWorkInfo->m_runSceSetVblSlv[group][m_pApp->m_nSceIndex[group]];

						clk1 = m_pApp->lpWorkInfo->m_runSceSetDotCLKMst[group][m_pApp->m_nSceIndex[group]];
						clk2 = m_pApp->lpWorkInfo->m_runSceSetDotCLKSlv[group][m_pApp->m_nSceIndex[group]];

						m_pApp->m_pCommand->Gf_setPower(group, vccMst, vddMst, vblMst, vccSlv, vddSlv, vblSlv);
						m_pApp->m_pCommand->Gf_setPGInfoDotClock(group, clk1, clk2);

						// Scenario의 ON/OFF 설정을 Load 한다.
						onoff_en = m_pApp->lpWorkInfo->m_runSceSetOnOff[group][m_pApp->m_nSceIndex[group]];
						onoff_delay = static_cast<ULONGLONG>(m_pApp->lpWorkInfo->m_runSceSetDelay[group][m_pApp->m_nSceIndex[group]] * 1000);
						onoff_stick = ::GetTickCount64();
					} else {
						m_pApp->m_nSceIndex[group]++;

						if (m_pApp->m_nSceIndex[group] >= SCE_MAX_STEP)
							m_pApp->m_nSceIndex[group] = 0;

						m_pApp->lpWorkInfo->m_nScenarioIndex[group] = m_pApp->m_nSceIndex[group];
					}
				} else {	// 특정 Pattern Group Rolling일 경우

					bPtnInfoLoad = FALSE;

					ptn_stick = ::GetTickCount64();

					// Pattern Group의 정보를 Load한다.
					CString ptnGroup, skey;
					skey.Format(_T("LAST_PATTERNGROUP_%c"), (group + 'A'));
					Read_SysIniFile(_T("SYSTEM"), skey, &ptnGroup);

					pDRAUTODlg->Gf_loadScenarioPatternList(group, ptnGroup, &ssa_en, &ssa_seton, &ssa_mode);
				}
			} else {
				if (ssa_en == TRUE) {
					if (ssa_seton == FALSE) {
						ssa_seton = TRUE;
						ssa_seton_delay = ::GetTickCount64();

						if (ssa_mode == pDRAUTODlg->SSA_MODE_10MS) {
							m_pApp->m_pCommand->Gf_setAgingSSAStartStopGroup_10ms(group, ON);
						}
						else if (ssa_mode == pDRAUTODlg->SSA_MODE_30MS) {
							m_pApp->m_pCommand->Gf_setAgingSSAStartStopGroup_30ms(group, ON);
						}
					}
				}
				else {
					if (ssa_seton == FALSE) {
						ssa_seton = TRUE;
						ssa_seton_delay = ::GetTickCount64();

						if (ssa_mode == pDRAUTODlg->SSA_MODE_10MS) {
							m_pApp->m_pCommand->Gf_setAgingSSAStartStopGroup_10ms(group, OFF);
						}
						else if (ssa_mode == pDRAUTODlg->SSA_MODE_30MS) {
							m_pApp->m_pCommand->Gf_setAgingSSAStartStopGroup_30ms(group, OFF);
						}
					}

					// Pattern Interval 시간을 계산하여 Pattern을 전환한다.
					if (m_pApp->m_bThreadPtnRollingHold[group] == FALSE) {
						ptn_etick = ::GetTickCount64();
						if ((ptn_etick - ptn_stick) > static_cast<ULONGLONG>(m_pApp->lpWorkInfo->m_runScePatternScan[group])) {
							ptn_stick = ::GetTickCount64();

							ptn_name = m_pApp->lpWorkInfo->m_runScePatternName[group][ptn_index++];
							m_pApp->m_pCommand->Gf_setPGInfoPatternName(group, ptn_name);

							if (ptn_index >= m_pApp->lpWorkInfo->m_runScePatternCount[group])
								ptn_index = 0;

							ptn_nameold = ptn_name;
						}
					}
				}

				// Scenario 모드일 경우 동작한다.
				if (m_pApp->m_bScenarioModeGroup[group] == TRUE) {
					// ON/OFF 기능을 동작 시킨다.
					if (onoff_en == ON) {
						onoff_etick = ::GetTickCount64();
						if ((onoff_etick - onoff_stick) > onoff_delay) {
							onoff_stick = onoff_etick;
							if (onoff_status == ON) {
								m_pApp->m_pCommand->Gf_setPowerSequence(group, OFF, LCM_ALL, NACK);
								onoff_status = OFF;
							} else {
								m_pApp->m_pCommand->Gf_setPowerSequence(group, ON, LCM_ALL, NACK);
								onoff_status = ON;
							}
						}
					} else {
						// OFF상태로 ON/OFF Scenario Time이 끝나면 Power를 ON 해준다.
						if (onoff_status == OFF) {
							m_pApp->m_pCommand->Gf_setPowerSequence(group, ON, LCM_ALL, NACK);
							onoff_status = ON;
						}
					}

					// Aging 진행 시간과 경과 시간을 비교하여 Scenario Step을 증가 시킨다.
					tmpTime = CTime::GetCurrentTime();
					if (tmpTime > sce_etime) {
						bPtnInfoLoad = TRUE;
						m_pApp->m_nSceIndex[group]++;
						if (m_pApp->m_nSceIndex[group] >= SCE_MAX_STEP)
							m_pApp->m_nSceIndex[group] = 0;

						m_pApp->lpWorkInfo->m_nScenarioIndex[group] = m_pApp->m_nSceIndex[group];
					}


				}
			}
			//////////////////////////////////////////////////////////////////////////////
			// 경과시간 계산.
			out_etick = ::GetTickCount64();
			if (((out_etick - pDRAUTODlg->out_stick[group]) > TIM_1MIN) && (m_pApp->lpWorkInfo->m_nAgingTimeOut[group] > 0)) {
				pDRAUTODlg->out_stick[group] = ::GetTickCount64();
				m_pApp->lpWorkInfo->m_nAgingTimeOut[group] -= 1;
				if (m_pApp->m_bScenarioModeGroup[group] == TRUE)	m_pApp->lpWorkInfo->m_nScenarioTimeOut[group] -= 1;

				/* 알람 설정 경과 시간 계산 Grp-A */
				for (int i = 0; i < MAX_ALARM; i++) {
					if (m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] > 0) {
						m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] -= 1;
					}
				}
			}

			/* 알람 처리 Grp-A */
			for (int i = 0; i < MAX_ALARM; i++) {
				if (m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] == 0) {
					m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] = -1;

					m_pApp->m_pCommand->Gf_setLampStatus(TOWER_COMPLETE);

					alarmViewThread[i] = new CAlarmMessageViewThread;
					alarmViewThread[i]->alarm_idx = i;
					alarmViewThread[i]->CreateThread();

					/* 시간 알람 로그 */
					int alarm_total_time = m_pApp->lpModelInfo->m_nAlarmTotalTime[i];
					int alarm_hh = alarm_total_time / 60;
					int alarm_mm = alarm_total_time % 60;

					CString alarmLog;
					alarmLog.Format(_T("Aging Time Alarm %d. Set Time : %dHH %dMM (%d Minutes)"), i + 1, alarm_hh, alarm_mm, alarm_total_time);
					m_pApp->Gf_writeMLog(_T("[Alarm Log]"), alarmLog);
					m_pApp->Gf_writeAlarmLog(_T("[Alarm Log]"), alarmLog);

					/*CTime sTime = CTime::GetCurrentTime();
					int sHH = sTime.GetHour();
					int sMM = sTime.GetMinute();
					int sSS = sTime.GetSecond();

					CString sStr;
					sStr.Format(_T("GRP-A ALARM_%d !!! %d:%d:%d\n"), i, sHH, sMM, sSS);
					OutputDebugString(sStr);*/
				}
			}

			if (m_pApp->lpWorkInfo->m_nAgingTimeOut[group] == 0)//시간이 다 됐으면 Complete해주고 아니면 러닝상태로 표시한다.
			{
				m_pApp->m_bThreadStartGroup[group] = STOP;
				m_pApp->lpWorkInfo->m_nGroupStatus[group] = AGING_COMPLETE;
				m_pApp->lpWorkInfo->m_nGroupStatusOld[group] = AGING_COMPLETE;
				m_pApp->Gf_writeMLog(_T("[Aging]"), _T("Group-A Complete."));

				if (m_pApp->lpSystemInfo->m_nTurnOffAfterAging == TRUE) {
					m_pApp->m_pCommand->Gf_setPGInfoPatternName(group, _T("RGB_Gradation_V"));
				}
			}
		} else {
			bPtnInfoLoad = TRUE;
			ptn_index = 0;
			ptn_nameold.Empty();
		}
		Sleep(10);
	}
	return (0);
}

//################################################################################################################################################################################################################################################################################
UINT ThreadPatternRollingGroupB(LPVOID pParam) {
	CCNS_AgingChamberDlg* pDRAUTODlg = (CCNS_AgingChamberDlg*)pParam;

	int group = GROUP_B;
	int ptn_index = 0;
	int ptn_count = 0;
	BOOL bPtnInfoLoad = TRUE;
	CString ptn_name, ptn_nameold, sdata;
	ULONGLONG ptn_stick = 0, ptn_etick = 0, onoff_delay = 0, onoff_stick = 0, onoff_etick = 0, ssa_seton_delay = 0, out_etick = 0;
	CTime sce_stime, sce_etime, tmpTime;
	int onoff_en = OFF, onoff_status = ON;
	int ssa_en = OFF, ssa_seton = FALSE, ssa_mode = FALSE;
	CAlarmMessageViewThread* alarmViewThread[MAX_ALARM];

	while (true) {
		if (m_pApp->m_bThreadStartGroup[group] == START) {
			// 현재 Scenario Index의 Pattern 정보를 Load한다.
			if (bPtnInfoLoad == TRUE) {
				if (m_pApp->m_bScenarioModeGroup[group] == TRUE) {	// Scenario Mode일 경우
					if (m_pApp->lpWorkInfo->m_runSceStepEnable[group][m_pApp->m_nSceIndex[group]] == TRUE) {
						bPtnInfoLoad = FALSE;
						ptn_index = 0;

						ptn_stick = ::GetTickCount64();

						// Scenario의 시작 시간과 종료 시간을 설정한다.
						if (pDRAUTODlg->m_bPreviousFlag[group] == TRUE) {
							pDRAUTODlg->m_bPreviousFlag[group] = FALSE;
							sce_stime = CTime::GetCurrentTime();
							sce_etime = sce_stime + CTimeSpan(0, 0, m_pApp->lpWorkInfo->m_nScenarioTimeOut[group], 0);
						} else {
							sce_stime = CTime::GetCurrentTime();
							sce_etime = sce_stime + CTimeSpan(0, 0, m_pApp->lpWorkInfo->m_runSceAgingTime[group][m_pApp->m_nSceIndex[group]], 0);
							m_pApp->lpWorkInfo->m_nScenarioTimeOut[group] = m_pApp->lpWorkInfo->m_runSceAgingTime[group][m_pApp->m_nSceIndex[group]];
						}

						// Scenario의 Pattern Group의 정보를 Load한다.
						CString ptnGroup;
						ptnGroup = m_pApp->lpWorkInfo->m_runScePatternGroup[group][m_pApp->m_nSceIndex[group]];
						pDRAUTODlg->Gf_loadScenarioPatternList(group, ptnGroup, &ssa_en, &ssa_seton, &ssa_mode);

						float vccMst = 0.0, vccSlv = 0.0, vddMst = 0.0, vddSlv = 0.0, vblMst = 0.0, vblSlv = 0.0, clk1 = 0.0, clk2 = 0.0, vsync = 0.0;

						vccMst = m_pApp->lpWorkInfo->m_runSceSetVccMst[group][m_pApp->m_nSceIndex[group]];
						vccSlv = m_pApp->lpWorkInfo->m_runSceSetVccSlv[group][m_pApp->m_nSceIndex[group]];

						vddMst = m_pApp->lpWorkInfo->m_runSceSetVddMst[group][m_pApp->m_nSceIndex[group]];
						vddSlv = m_pApp->lpWorkInfo->m_runSceSetVddSlv[group][m_pApp->m_nSceIndex[group]];

						vblMst = m_pApp->lpWorkInfo->m_runSceSetVblMst[group][m_pApp->m_nSceIndex[group]];
						vblSlv = m_pApp->lpWorkInfo->m_runSceSetVblSlv[group][m_pApp->m_nSceIndex[group]];

						clk1 = m_pApp->lpWorkInfo->m_runSceSetDotCLKMst[group][m_pApp->m_nSceIndex[group]];
						clk2 = m_pApp->lpWorkInfo->m_runSceSetDotCLKSlv[group][m_pApp->m_nSceIndex[group]];

						m_pApp->m_pCommand->Gf_setPower(group, vccMst, vddMst, vblMst, vccSlv, vddSlv, vblSlv);
						m_pApp->m_pCommand->Gf_setPGInfoDotClock(group, clk1, clk2);

						// Scenario의 ON/OFF 설정을 Load 한다.
						onoff_en = m_pApp->lpWorkInfo->m_runSceSetOnOff[group][m_pApp->m_nSceIndex[group]];
						onoff_delay = static_cast<ULONGLONG>(m_pApp->lpWorkInfo->m_runSceSetDelay[group][m_pApp->m_nSceIndex[group]] * 1000);
						onoff_stick = ::GetTickCount64();
					} else {
						m_pApp->m_nSceIndex[group]++;

						if (m_pApp->m_nSceIndex[group] >= SCE_MAX_STEP)
							m_pApp->m_nSceIndex[group] = 0;

						m_pApp->lpWorkInfo->m_nScenarioIndex[group] = m_pApp->m_nSceIndex[group];
					}
				} else {	// 특정 Pattern Group Rolling일 경우

					bPtnInfoLoad = FALSE;

					ptn_stick = ::GetTickCount64();

					// Pattern Group의 정보를 Load한다.
					CString ptnGroup, skey;
					skey.Format(_T("LAST_PATTERNGROUP_%c"), (group + 'A'));
					Read_SysIniFile(_T("SYSTEM"), skey, &ptnGroup);

					pDRAUTODlg->Gf_loadScenarioPatternList(group, ptnGroup, &ssa_en, &ssa_seton, &ssa_mode);
				}
			} else {
				if (ssa_en == TRUE) {
					if (ssa_seton == FALSE) {
						ssa_seton = TRUE;
						ssa_seton_delay = ::GetTickCount64();
						m_pApp->m_pCommand->Gf_setAgingSSAStartStopGroup(group, ON);
					}
				} else {
					if (ssa_seton == FALSE) {
						ssa_seton = TRUE;
						ssa_seton_delay = ::GetTickCount64();
						m_pApp->m_pCommand->Gf_setAgingSSAStartStopGroup(group, OFF);
					}

					// Pattern Interval 시간을 계산하여 Pattern을 전환한다.
					if (m_pApp->m_bThreadPtnRollingHold[group] == FALSE) {
						ptn_etick = ::GetTickCount64();
						if ((ptn_etick - ptn_stick) > static_cast<ULONGLONG>(m_pApp->lpWorkInfo->m_runScePatternScan[group])) {
							ptn_stick = ::GetTickCount64();

							ptn_name = m_pApp->lpWorkInfo->m_runScePatternName[group][ptn_index++];
							m_pApp->m_pCommand->Gf_setPGInfoPatternName(group, ptn_name);

							if (ptn_index >= m_pApp->lpWorkInfo->m_runScePatternCount[group])
								ptn_index = 0;

							ptn_nameold = ptn_name;
						}
					}
				}

				// Scenario 모드일 경우 동작한다.
				if (m_pApp->m_bScenarioModeGroup[group] == TRUE) {
					// ON/OFF 기능을 동작 시킨다.
					if (onoff_en == ON) {
						onoff_etick = ::GetTickCount64();
						if ((onoff_etick - onoff_stick) > onoff_delay) {
							onoff_stick = onoff_etick;
							if (onoff_status == ON) {
								m_pApp->m_pCommand->Gf_setPowerSequence(group, OFF, LCM_ALL, NACK);
								onoff_status = OFF;
							} else {
								m_pApp->m_pCommand->Gf_setPowerSequence(group, ON, LCM_ALL, NACK);
								onoff_status = ON;
							}
						}
					} else {
						// OFF상태로 ON/OFF Scenario Time이 끝나면 Power를 ON 해준다.
						if (onoff_status == OFF) {
							m_pApp->m_pCommand->Gf_setPowerSequence(group, ON, LCM_ALL, NACK);
							onoff_status = ON;
						}
					}

					// Aging 진행 시간과 경과 시간을 비교하여 Scenario Step을 증가 시킨다.
					tmpTime = CTime::GetCurrentTime();
					if (tmpTime > sce_etime) {
						bPtnInfoLoad = TRUE;
						m_pApp->m_nSceIndex[group]++;
						if (m_pApp->m_nSceIndex[group] >= SCE_MAX_STEP)
							m_pApp->m_nSceIndex[group] = 0;

						m_pApp->lpWorkInfo->m_nScenarioIndex[group] = m_pApp->m_nSceIndex[group];
					}


				}
			}
			//////////////////////////////////////////////////////////////////////////////
			// 경과시간 계산.
			out_etick = ::GetTickCount64();
			if (((out_etick - pDRAUTODlg->out_stick[group]) > TIM_1MIN) && (m_pApp->lpWorkInfo->m_nAgingTimeOut[group] > 0)) {
				pDRAUTODlg->out_stick[group] = ::GetTickCount64();
				m_pApp->lpWorkInfo->m_nAgingTimeOut[group] -= 1;
				if (m_pApp->m_bScenarioModeGroup[group] == TRUE)	m_pApp->lpWorkInfo->m_nScenarioTimeOut[group] -= 1;

				/* 알람 설정 경과 시간 계산 Grp-B */
				for (int i = 0; i < MAX_ALARM; i++) {
					if (m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] > 0) {
						m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] -= 1;
					}
				}
			}

			/* 알람 처리 Grp-B */
			for (int i = 0; i < MAX_ALARM; i++) {
				if (m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] == 0) {
					m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] = -1;

					m_pApp->m_pCommand->Gf_setLampStatus(TOWER_COMPLETE);

					alarmViewThread[i] = new CAlarmMessageViewThread;
					alarmViewThread[i]->alarm_idx = i;
					alarmViewThread[i]->CreateThread();

					/* 시간 알람 로그 */
					int alarm_total_time = m_pApp->lpModelInfo->m_nAlarmTotalTime[i];
					int alarm_hh = alarm_total_time / 60;
					int alarm_mm = alarm_total_time % 60;

					CString alarmLog;
					alarmLog.Format(_T("Aging Time Alarm %d. Set Time : %dHH %dMM (%d Minutes)"), i + 1, alarm_hh, alarm_mm, alarm_total_time);
					m_pApp->Gf_writeMLog(_T("[Alarm Log]"), alarmLog);
					m_pApp->Gf_writeAlarmLog(_T("[Alarm Log]"), alarmLog);

					/*CTime sTime = CTime::GetCurrentTime();
					int sHH = sTime.GetHour();
					int sMM = sTime.GetMinute();
					int sSS = sTime.GetSecond();

					CString sStr;
					sStr.Format(_T("GRP-B ALARM_%d !!! %d:%d:%d\n"), i, sHH, sMM, sSS);
					OutputDebugString(sStr);*/
				}
			}

			if (m_pApp->lpWorkInfo->m_nAgingTimeOut[group] == 0)//시간이 다 됐으면 Complete해주고 아니면 러닝상태로 표시한다.
			{
				m_pApp->m_bThreadStartGroup[group] = STOP;
				m_pApp->lpWorkInfo->m_nGroupStatus[group] = AGING_COMPLETE;
				m_pApp->lpWorkInfo->m_nGroupStatusOld[group] = AGING_COMPLETE;
				m_pApp->Gf_writeMLog(_T("[Aging]"), _T("Group-B Complete."));

				if (m_pApp->lpSystemInfo->m_nTurnOffAfterAging == TRUE) {
					m_pApp->m_pCommand->Gf_setPGInfoPatternName(group, _T("RGB_Gradation_V"));
				}
			}
		} else {
			bPtnInfoLoad = TRUE;
			ptn_index = 0;
			ptn_nameold.Empty();
		}
		Sleep(10);
	}
	return (0);
}

//################################################################################################################################################################################################################################################################################
UINT ThreadPatternRollingGroupC(LPVOID pParam) {
	CCNS_AgingChamberDlg* pDRAUTODlg = (CCNS_AgingChamberDlg*)pParam;

	int group = GROUP_C;
	int ptn_index = 0;
	int ptn_count = 0;
	BOOL bPtnInfoLoad = TRUE;
	CString ptn_name, ptn_nameold, sdata;
	ULONGLONG ptn_stick = 0, ptn_etick = 0, onoff_delay = 0, onoff_stick = 0, onoff_etick = 0, ssa_seton_delay = 0, out_etick = 0;
	CTime sce_stime, sce_etime, tmpTime;
	int onoff_en = OFF, onoff_status = ON;
	int ssa_en = OFF, ssa_seton = FALSE, ssa_mode = FALSE;
	CAlarmMessageViewThread* alarmViewThread[MAX_ALARM];

	while (true) {
		if (m_pApp->m_bThreadStartGroup[group] == START) {
			// 현재 Scenario Index의 Pattern 정보를 Load한다.
			if (bPtnInfoLoad == TRUE) {
				if (m_pApp->m_bScenarioModeGroup[group] == TRUE) {	// Scenario Mode일 경우
					if (m_pApp->lpWorkInfo->m_runSceStepEnable[group][m_pApp->m_nSceIndex[group]] == TRUE) {
						bPtnInfoLoad = FALSE;
						ptn_index = 0;

						ptn_stick = ::GetTickCount64();

						// Scenario의 시작 시간과 종료 시간을 설정한다.
						if (pDRAUTODlg->m_bPreviousFlag[group] == TRUE) {
							pDRAUTODlg->m_bPreviousFlag[group] = FALSE;
							sce_stime = CTime::GetCurrentTime();
							sce_etime = sce_stime + CTimeSpan(0, 0, m_pApp->lpWorkInfo->m_nScenarioTimeOut[group], 0);
						} else {
							sce_stime = CTime::GetCurrentTime();
							sce_etime = sce_stime + CTimeSpan(0, 0, m_pApp->lpWorkInfo->m_runSceAgingTime[group][m_pApp->m_nSceIndex[group]], 0);
							m_pApp->lpWorkInfo->m_nScenarioTimeOut[group] = m_pApp->lpWorkInfo->m_runSceAgingTime[group][m_pApp->m_nSceIndex[group]];
						}

						// Scenario의 Pattern Group의 정보를 Load한다.
						CString ptnGroup;
						ptnGroup = m_pApp->lpWorkInfo->m_runScePatternGroup[group][m_pApp->m_nSceIndex[group]];
						pDRAUTODlg->Gf_loadScenarioPatternList(group, ptnGroup, &ssa_en, &ssa_seton, &ssa_mode);

						float vccMst = 0.0, vccSlv = 0.0, vddMst = 0.0, vddSlv = 0.0, vblMst = 0.0, vblSlv = 0.0, clk1 = 0.0, clk2 = 0.0, vsync = 0.0;

						vccMst = m_pApp->lpWorkInfo->m_runSceSetVccMst[group][m_pApp->m_nSceIndex[group]];
						vccSlv = m_pApp->lpWorkInfo->m_runSceSetVccSlv[group][m_pApp->m_nSceIndex[group]];

						vddMst = m_pApp->lpWorkInfo->m_runSceSetVddMst[group][m_pApp->m_nSceIndex[group]];
						vddSlv = m_pApp->lpWorkInfo->m_runSceSetVddSlv[group][m_pApp->m_nSceIndex[group]];

						vblMst = m_pApp->lpWorkInfo->m_runSceSetVblMst[group][m_pApp->m_nSceIndex[group]];
						vblSlv = m_pApp->lpWorkInfo->m_runSceSetVblSlv[group][m_pApp->m_nSceIndex[group]];

						clk1 = m_pApp->lpWorkInfo->m_runSceSetDotCLKMst[group][m_pApp->m_nSceIndex[group]];
						clk2 = m_pApp->lpWorkInfo->m_runSceSetDotCLKSlv[group][m_pApp->m_nSceIndex[group]];

						m_pApp->m_pCommand->Gf_setPower(group, vccMst, vddMst, vblMst, vccSlv, vddSlv, vblSlv);
						m_pApp->m_pCommand->Gf_setPGInfoDotClock(group, clk1, clk2);

						// Scenario의 ON/OFF 설정을 Load 한다.
						onoff_en = m_pApp->lpWorkInfo->m_runSceSetOnOff[group][m_pApp->m_nSceIndex[group]];
						onoff_delay = static_cast<ULONGLONG>(m_pApp->lpWorkInfo->m_runSceSetDelay[group][m_pApp->m_nSceIndex[group]] * 1000);
						onoff_stick = ::GetTickCount64();
					} else {
						m_pApp->m_nSceIndex[group]++;

						if (m_pApp->m_nSceIndex[group] >= SCE_MAX_STEP)
							m_pApp->m_nSceIndex[group] = 0;

						m_pApp->lpWorkInfo->m_nScenarioIndex[group] = m_pApp->m_nSceIndex[group];
					}
				} else {	// 특정 Pattern Group Rolling일 경우

					bPtnInfoLoad = FALSE;

					ptn_stick = ::GetTickCount64();

					// Pattern Group의 정보를 Load한다.
					CString ptnGroup, skey;
					skey.Format(_T("LAST_PATTERNGROUP_%c"), (group + 'A'));
					Read_SysIniFile(_T("SYSTEM"), skey, &ptnGroup);

					pDRAUTODlg->Gf_loadScenarioPatternList(group, ptnGroup, &ssa_en, &ssa_seton, &ssa_mode);
				}
			} else {
				if (ssa_en == TRUE) {
					if (ssa_seton == FALSE) {
						ssa_seton = TRUE;
						ssa_seton_delay = ::GetTickCount64();
						m_pApp->m_pCommand->Gf_setAgingSSAStartStopGroup(group, ON);
					}
				} else {
					if (ssa_seton == FALSE) {
						ssa_seton = TRUE;
						ssa_seton_delay = ::GetTickCount64();
						m_pApp->m_pCommand->Gf_setAgingSSAStartStopGroup(group, OFF);
					}

					// Pattern Interval 시간을 계산하여 Pattern을 전환한다.
					if (m_pApp->m_bThreadPtnRollingHold[group] == FALSE) {
						ptn_etick = ::GetTickCount64();
						if ((ptn_etick - ptn_stick) > static_cast<ULONGLONG>(m_pApp->lpWorkInfo->m_runScePatternScan[group])) {
							ptn_stick = ::GetTickCount64();

							ptn_name = m_pApp->lpWorkInfo->m_runScePatternName[group][ptn_index++];
							m_pApp->m_pCommand->Gf_setPGInfoPatternName(group, ptn_name);

							if (ptn_index >= m_pApp->lpWorkInfo->m_runScePatternCount[group])
								ptn_index = 0;

							ptn_nameold = ptn_name;
						}
					}
				}

				// Scenario 모드일 경우 동작한다.
				//if (m_pApp->m_bScenarioModeGroup[group] == TRUE) {
				//	// ON/OFF 기능을 동작 시킨다.
				//	if (onoff_en == ON) {
				//		onoff_etick = ::GetTickCount64();
				//		if ((onoff_etick - onoff_stick) > onoff_delay) {
				//			onoff_stick = onoff_etick;
				//			if (onoff_status == ON) {
				//				m_pApp->m_pCommand->Gf_setPowerSequence(group, OFF, LCM_ALL, NACK);
				//				onoff_status = OFF;
				//			} else {
				//				m_pApp->m_pCommand->Gf_setPowerSequence(group, ON, LCM_ALL, NACK);
				//				onoff_status = ON;
				//			}
				//		}
				//	} else {
				//		// OFF상태로 ON/OFF Scenario Time이 끝나면 Power를 ON 해준다.
				//		if (onoff_status == OFF) {
				//			m_pApp->m_pCommand->Gf_setPowerSequence(group, ON, LCM_ALL, NACK);
				//			onoff_status = ON;
				//		}
				//	}

				//	// Aging 진행 시간과 경과 시간을 비교하여 Scenario Step을 증가 시킨다.
				//	tmpTime = CTime::GetCurrentTime();
				//	if (tmpTime > sce_etime) {
				//		bPtnInfoLoad = TRUE;
				//		m_pApp->m_nSceIndex[group]++;
				//		if (m_pApp->m_nSceIndex[group] >= SCE_MAX_STEP)
				//			m_pApp->m_nSceIndex[group] = 0;

				//		m_pApp->lpWorkInfo->m_nScenarioIndex[group] = m_pApp->m_nSceIndex[group];
				//	}


				//}
				if (m_pApp->m_bScenarioModeGroup[group] == TRUE) {

					if (onoff_en == ON) {

						// Step에서 읽어온 값 (초 → ms)
						ULONGLONG on_delay_ms = 1000;
						ULONGLONG off_delay_ms = 5000;

						onoff_etick = ::GetTickCount64();

						if (onoff_status == ON) {
							// ON 상태 유지 시간이 지났으면 OFF로
							if (on_delay_ms > 0 && (onoff_etick - onoff_stick) >= on_delay_ms) {
								onoff_stick = onoff_etick;
								m_pApp->m_pCommand->Gf_setPowerSequence(group, OFF, LCM_ALL, NACK);
								onoff_status = OFF;
							}
						}
						else { // OFF
							// OFF 상태 유지 시간이 지났으면 ON으로
							if (off_delay_ms > 0 && (onoff_etick - onoff_stick) >= off_delay_ms) {
								onoff_stick = onoff_etick;
								m_pApp->m_pCommand->Gf_setPowerSequence(group, ON, LCM_ALL, NACK);
								onoff_status = ON;
							}
						}

					}
					else {
						// onoff 기능을 사용하지 않으면 항상 ON 보장
						if (onoff_status == OFF) {
							m_pApp->m_pCommand->Gf_setPowerSequence(group, ON, LCM_ALL, NACK);
							onoff_status = ON;
						}
					}

					// Scenario Step 시간 만료 처리(기존 그대로)
					tmpTime = CTime::GetCurrentTime();
					if (tmpTime > sce_etime) {
						bPtnInfoLoad = TRUE;
						m_pApp->m_nSceIndex[group]++;
						if (m_pApp->m_nSceIndex[group] >= SCE_MAX_STEP)
							m_pApp->m_nSceIndex[group] = 0;

						m_pApp->lpWorkInfo->m_nScenarioIndex[group] = m_pApp->m_nSceIndex[group];
					}
				}
			}
			//////////////////////////////////////////////////////////////////////////////
			// 경과시간 계산.
			out_etick = ::GetTickCount64();
			if (((out_etick - pDRAUTODlg->out_stick[group]) > TIM_1MIN) && (m_pApp->lpWorkInfo->m_nAgingTimeOut[group] > 0)) {
				pDRAUTODlg->out_stick[group] = ::GetTickCount64();
				m_pApp->lpWorkInfo->m_nAgingTimeOut[group] -= 1;
				if (m_pApp->m_bScenarioModeGroup[group] == TRUE)	m_pApp->lpWorkInfo->m_nScenarioTimeOut[group] -= 1;

				/* 알람 설정 경과 시간 계산 Grp-C */
				for (int i = 0; i < MAX_ALARM; i++) {
					if (m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] > 0) {
						m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] -= 1;
					}
				}
			}

			/* 알람 처리 Grp-C */
			for (int i = 0; i < MAX_ALARM; i++) {
				if (m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] == 0) {
					m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] = -1;

					m_pApp->m_pCommand->Gf_setLampStatus(TOWER_COMPLETE);

					alarmViewThread[i] = new CAlarmMessageViewThread;
					alarmViewThread[i]->alarm_idx = i;
					alarmViewThread[i]->CreateThread();

					/* 시간 알람 로그 */
					int alarm_total_time = m_pApp->lpModelInfo->m_nAlarmTotalTime[i];
					int alarm_hh = alarm_total_time / 60;
					int alarm_mm = alarm_total_time % 60;

					CString alarmLog;
					alarmLog.Format(_T("Aging Time Alarm %d. Set Time : %dHH %dMM (%d Minutes)"), i + 1, alarm_hh, alarm_mm, alarm_total_time);
					m_pApp->Gf_writeMLog(_T("[Alarm Log]"), alarmLog);
					m_pApp->Gf_writeAlarmLog(_T("[Alarm Log]"), alarmLog);

					/*CTime sTime = CTime::GetCurrentTime();
					int sHH = sTime.GetHour();
					int sMM = sTime.GetMinute();
					int sSS = sTime.GetSecond();

					CString sStr;
					sStr.Format(_T("GRP-C ALARM_%d !!! %d:%d:%d\n"), i, sHH, sMM, sSS);
					OutputDebugString(sStr);*/
				}
			}

			if (m_pApp->lpWorkInfo->m_nAgingTimeOut[group] == 0)//시간이 다 됐으면 Complete해주고 아니면 러닝상태로 표시한다.
			{
				m_pApp->m_bThreadStartGroup[group] = STOP;
				m_pApp->lpWorkInfo->m_nGroupStatus[group] = AGING_COMPLETE;
				m_pApp->lpWorkInfo->m_nGroupStatusOld[group] = AGING_COMPLETE;
				m_pApp->Gf_writeMLog(_T("[Aging]"), _T("Group-C Complete."));

				if (m_pApp->lpSystemInfo->m_nTurnOffAfterAging == TRUE) {
					m_pApp->m_pCommand->Gf_setPGInfoPatternName(group, _T("RGB_Gradation_V"));
				}
			}
		} else {
			bPtnInfoLoad = TRUE;
			ptn_index = 0;
			ptn_nameold.Empty();
		}
		Sleep(10);
	}
	return (0);
}

//################################################################################################################################################################################################################################################################################
UINT ThreadPatternRollingGroupD(LPVOID pParam) {
	CCNS_AgingChamberDlg* pDRAUTODlg = (CCNS_AgingChamberDlg*)pParam;

	int group = GROUP_D;
	int ptn_index = 0;
	int ptn_count = 0;
	BOOL bPtnInfoLoad = TRUE;
	CString ptn_name, ptn_nameold, sdata;
	ULONGLONG ptn_stick = 0, ptn_etick = 0, onoff_delay = 0, onoff_stick = 0, onoff_etick = 0, ssa_seton_delay = 0, out_etick = 0;
	CTime sce_stime, sce_etime, tmpTime;
	int onoff_en = OFF, onoff_status = ON;
	int ssa_en = OFF, ssa_seton = FALSE, ssa_mode = FALSE;
	CAlarmMessageViewThread* alarmViewThread[MAX_ALARM];

	while (true) {
		if (m_pApp->m_bThreadStartGroup[group] == START) {
			// 현재 Scenario Index의 Pattern 정보를 Load한다.
			if (bPtnInfoLoad == TRUE) {
				if (m_pApp->m_bScenarioModeGroup[group] == TRUE) {	// Scenario Mode일 경우
					if (m_pApp->lpWorkInfo->m_runSceStepEnable[group][m_pApp->m_nSceIndex[group]] == TRUE) {
						bPtnInfoLoad = FALSE;
						ptn_index = 0;

						ptn_stick = ::GetTickCount64();

						// Scenario의 시작 시간과 종료 시간을 설정한다.
						if (pDRAUTODlg->m_bPreviousFlag[group] == TRUE) {
							pDRAUTODlg->m_bPreviousFlag[group] = FALSE;
							sce_stime = CTime::GetCurrentTime();
							sce_etime = sce_stime + CTimeSpan(0, 0, m_pApp->lpWorkInfo->m_nScenarioTimeOut[group], 0);
						} else {
							sce_stime = CTime::GetCurrentTime();
							sce_etime = sce_stime + CTimeSpan(0, 0, m_pApp->lpWorkInfo->m_runSceAgingTime[group][m_pApp->m_nSceIndex[group]], 0);
							m_pApp->lpWorkInfo->m_nScenarioTimeOut[group] = m_pApp->lpWorkInfo->m_runSceAgingTime[group][m_pApp->m_nSceIndex[group]];
						}

						// Scenario의 Pattern Group의 정보를 Load한다.
						CString ptnGroup;
						ptnGroup = m_pApp->lpWorkInfo->m_runScePatternGroup[group][m_pApp->m_nSceIndex[group]];
						pDRAUTODlg->Gf_loadScenarioPatternList(group, ptnGroup, &ssa_en, &ssa_seton, &ssa_mode);

						float vccMst = 0.0, vccSlv = 0.0, vddMst = 0.0, vddSlv = 0.0, vblMst = 0.0, vblSlv = 0.0, clk1 = 0.0, clk2 = 0.0, vsync = 0.0;

						vccMst = m_pApp->lpWorkInfo->m_runSceSetVccMst[group][m_pApp->m_nSceIndex[group]];
						vccSlv = m_pApp->lpWorkInfo->m_runSceSetVccSlv[group][m_pApp->m_nSceIndex[group]];

						vddMst = m_pApp->lpWorkInfo->m_runSceSetVddMst[group][m_pApp->m_nSceIndex[group]];
						vddSlv = m_pApp->lpWorkInfo->m_runSceSetVddSlv[group][m_pApp->m_nSceIndex[group]];

						vblMst = m_pApp->lpWorkInfo->m_runSceSetVblMst[group][m_pApp->m_nSceIndex[group]];
						vblSlv = m_pApp->lpWorkInfo->m_runSceSetVblSlv[group][m_pApp->m_nSceIndex[group]];

						clk1 = m_pApp->lpWorkInfo->m_runSceSetDotCLKMst[group][m_pApp->m_nSceIndex[group]];
						clk2 = m_pApp->lpWorkInfo->m_runSceSetDotCLKSlv[group][m_pApp->m_nSceIndex[group]];

						m_pApp->m_pCommand->Gf_setPower(group, vccMst, vddMst, vblMst, vccSlv, vddSlv, vblSlv);
						m_pApp->m_pCommand->Gf_setPGInfoDotClock(group, clk1, clk2);

						// Scenario의 ON/OFF 설정을 Load 한다.
						onoff_en = m_pApp->lpWorkInfo->m_runSceSetOnOff[group][m_pApp->m_nSceIndex[group]];
						onoff_delay = static_cast<ULONGLONG>(m_pApp->lpWorkInfo->m_runSceSetDelay[group][m_pApp->m_nSceIndex[group]] * 1000);
						onoff_stick = ::GetTickCount64();
					} else {
						m_pApp->m_nSceIndex[group]++;

						if (m_pApp->m_nSceIndex[group] >= SCE_MAX_STEP)
							m_pApp->m_nSceIndex[group] = 0;

						m_pApp->lpWorkInfo->m_nScenarioIndex[group] = m_pApp->m_nSceIndex[group];
					}
				} else {	// 특정 Pattern Group Rolling일 경우

					bPtnInfoLoad = FALSE;

					ptn_stick = ::GetTickCount64();

					// Pattern Group의 정보를 Load한다.
					CString ptnGroup, skey;
					skey.Format(_T("LAST_PATTERNGROUP_%c"), (group + 'A'));
					Read_SysIniFile(_T("SYSTEM"), skey, &ptnGroup);

					pDRAUTODlg->Gf_loadScenarioPatternList(group, ptnGroup, &ssa_en, &ssa_seton, &ssa_mode);
				}
			} else {
				if (ssa_en == TRUE) {
					if (ssa_seton == FALSE) {
						ssa_seton = TRUE;
						ssa_seton_delay = ::GetTickCount64();
						m_pApp->m_pCommand->Gf_setAgingSSAStartStopGroup(group, ON);
					}
				} else {
					if (ssa_seton == FALSE) {
						ssa_seton = TRUE;
						ssa_seton_delay = ::GetTickCount64();
						m_pApp->m_pCommand->Gf_setAgingSSAStartStopGroup(group, OFF);
					}

					// Pattern Interval 시간을 계산하여 Pattern을 전환한다.
					if (m_pApp->m_bThreadPtnRollingHold[group] == FALSE) {
						ptn_etick = ::GetTickCount64();
						if ((ptn_etick - ptn_stick) > static_cast<ULONGLONG>(m_pApp->lpWorkInfo->m_runScePatternScan[group])) {
							ptn_stick = ::GetTickCount64();

							ptn_name = m_pApp->lpWorkInfo->m_runScePatternName[group][ptn_index++];
							m_pApp->m_pCommand->Gf_setPGInfoPatternName(group, ptn_name);

							if (ptn_index >= m_pApp->lpWorkInfo->m_runScePatternCount[group])
								ptn_index = 0;

							ptn_nameold = ptn_name;
						}
					}
				}

				// Scenario 모드일 경우 동작한다.
				if (m_pApp->m_bScenarioModeGroup[group] == TRUE) {
					// ON/OFF 기능을 동작 시킨다.
					if (onoff_en == ON) {
						onoff_etick = ::GetTickCount64();
						if ((onoff_etick - onoff_stick) > onoff_delay) {
							onoff_stick = onoff_etick;
							if (onoff_status == ON) {
								m_pApp->m_pCommand->Gf_setPowerSequence(group, OFF, LCM_ALL, NACK);
								onoff_status = OFF;
							} else {
								m_pApp->m_pCommand->Gf_setPowerSequence(group, ON, LCM_ALL, NACK);
								onoff_status = ON;
							}
						}
					} else {
						// OFF상태로 ON/OFF Scenario Time이 끝나면 Power를 ON 해준다.
						if (onoff_status == OFF) {
							m_pApp->m_pCommand->Gf_setPowerSequence(group, ON, LCM_ALL, NACK);
							onoff_status = ON;
						}
					}

					// Aging 진행 시간과 경과 시간을 비교하여 Scenario Step을 증가 시킨다.
					tmpTime = CTime::GetCurrentTime();
					if (tmpTime > sce_etime) {
						bPtnInfoLoad = TRUE;
						m_pApp->m_nSceIndex[group]++;
						if (m_pApp->m_nSceIndex[group] >= SCE_MAX_STEP)
							m_pApp->m_nSceIndex[group] = 0;

						m_pApp->lpWorkInfo->m_nScenarioIndex[group] = m_pApp->m_nSceIndex[group];
					}


				}
			}
			//////////////////////////////////////////////////////////////////////////////
			// 경과시간 계산.
			out_etick = ::GetTickCount64();
			if (((out_etick - pDRAUTODlg->out_stick[group]) > TIM_1MIN) && (m_pApp->lpWorkInfo->m_nAgingTimeOut[group] > 0)) {
				pDRAUTODlg->out_stick[group] = ::GetTickCount64();
				m_pApp->lpWorkInfo->m_nAgingTimeOut[group] -= 1;
				if (m_pApp->m_bScenarioModeGroup[group] == TRUE)	m_pApp->lpWorkInfo->m_nScenarioTimeOut[group] -= 1;

				/* 알람 설정 경과 시간 계산 Grp-D */
				for (int i = 0; i < MAX_ALARM; i++) {
					if (m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] > 0) {
						m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] -= 1;
					}
				}
			}

			/* 알람 처리 Grp-D */
			for (int i = 0; i < MAX_ALARM; i++) {
				if (m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] == 0) {
					m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] = -1;

					m_pApp->m_pCommand->Gf_setLampStatus(TOWER_COMPLETE);

					alarmViewThread[i] = new CAlarmMessageViewThread;
					alarmViewThread[i]->alarm_idx = i;
					alarmViewThread[i]->CreateThread();

					/* 시간 알람 로그 */
					int alarm_total_time = m_pApp->lpModelInfo->m_nAlarmTotalTime[i];
					int alarm_hh = alarm_total_time / 60;
					int alarm_mm = alarm_total_time % 60;

					CString alarmLog;
					alarmLog.Format(_T("Aging Time Alarm %d. Set Time : %dHH %dMM (%d Minutes)"), i + 1, alarm_hh, alarm_mm, alarm_total_time);
					m_pApp->Gf_writeMLog(_T("[Alarm Log]"), alarmLog);
					m_pApp->Gf_writeAlarmLog(_T("[Alarm Log]"), alarmLog);

					/*CTime sTime = CTime::GetCurrentTime();
					int sHH = sTime.GetHour();
					int sMM = sTime.GetMinute();
					int sSS = sTime.GetSecond();

					CString sStr;
					sStr.Format(_T("GRP-D ALARM_%d !!! %d:%d:%d\n"), i, sHH, sMM, sSS);
					OutputDebugString(sStr);*/
				}
			}

			if (m_pApp->lpWorkInfo->m_nAgingTimeOut[group] == 0)//시간이 다 됐으면 Complete해주고 아니면 러닝상태로 표시한다.
			{
				m_pApp->m_bThreadStartGroup[group] = STOP;
				m_pApp->lpWorkInfo->m_nGroupStatus[group] = AGING_COMPLETE;
				m_pApp->lpWorkInfo->m_nGroupStatusOld[group] = AGING_COMPLETE;
				m_pApp->Gf_writeMLog(_T("[Aging]"), _T("Group-D Complete."));

				if (m_pApp->lpSystemInfo->m_nTurnOffAfterAging == TRUE) {
					m_pApp->m_pCommand->Gf_setPGInfoPatternName(group, _T("RGB_Gradation_V"));
				}
			}
		} else {
			bPtnInfoLoad = TRUE;
			ptn_index = 0;
			ptn_nameold.Empty();
		}
		Sleep(10);
	}
	return (0);
}

//################################################################################################################################################################################################################################################################################
UINT ThreadPatternRollingGroupE(LPVOID pParam) {
	CCNS_AgingChamberDlg* pDRAUTODlg = (CCNS_AgingChamberDlg*)pParam;

	int group = GROUP_E;
	int ptn_index = 0;
	int ptn_count = 0;
	BOOL bPtnInfoLoad = TRUE;
	CString ptn_name, ptn_nameold, sdata;
	ULONGLONG ptn_stick = 0, ptn_etick = 0, onoff_delay = 0, onoff_stick = 0, onoff_etick = 0, ssa_seton_delay = 0, out_etick = 0;
	CTime sce_stime, sce_etime, tmpTime;
	int onoff_en = OFF, onoff_status = ON;
	int ssa_en = OFF, ssa_seton = FALSE, ssa_mode = FALSE;
	CAlarmMessageViewThread* alarmViewThread[MAX_ALARM];

	while (true) {
		if (m_pApp->m_bThreadStartGroup[group] == START) {
			// 현재 Scenario Index의 Pattern 정보를 Load한다.
			if (bPtnInfoLoad == TRUE) {
				if (m_pApp->m_bScenarioModeGroup[group] == TRUE) {	// Scenario Mode일 경우
					if (m_pApp->lpWorkInfo->m_runSceStepEnable[group][m_pApp->m_nSceIndex[group]] == TRUE) {
						bPtnInfoLoad = FALSE;
						ptn_index = 0;

						ptn_stick = ::GetTickCount64();

						// Scenario의 시작 시간과 종료 시간을 설정한다.
						if (pDRAUTODlg->m_bPreviousFlag[group] == TRUE) {
							pDRAUTODlg->m_bPreviousFlag[group] = FALSE;
							sce_stime = CTime::GetCurrentTime();
							sce_etime = sce_stime + CTimeSpan(0, 0, m_pApp->lpWorkInfo->m_nScenarioTimeOut[group], 0);
						} else {
							sce_stime = CTime::GetCurrentTime();
							sce_etime = sce_stime + CTimeSpan(0, 0, m_pApp->lpWorkInfo->m_runSceAgingTime[group][m_pApp->m_nSceIndex[group]], 0);
							m_pApp->lpWorkInfo->m_nScenarioTimeOut[group] = m_pApp->lpWorkInfo->m_runSceAgingTime[group][m_pApp->m_nSceIndex[group]];
						}

						// Scenario의 Pattern Group의 정보를 Load한다.
						CString ptnGroup;
						ptnGroup = m_pApp->lpWorkInfo->m_runScePatternGroup[group][m_pApp->m_nSceIndex[group]];
						pDRAUTODlg->Gf_loadScenarioPatternList(group, ptnGroup, &ssa_en, &ssa_seton, &ssa_mode);

						float vccMst = 0.0, vccSlv = 0.0, vddMst = 0.0, vddSlv = 0.0, vblMst = 0.0, vblSlv = 0.0, clk1 = 0.0, clk2 = 0.0, vsync = 0.0;

						vccMst = m_pApp->lpWorkInfo->m_runSceSetVccMst[group][m_pApp->m_nSceIndex[group]];
						vccSlv = m_pApp->lpWorkInfo->m_runSceSetVccSlv[group][m_pApp->m_nSceIndex[group]];

						vddMst = m_pApp->lpWorkInfo->m_runSceSetVddMst[group][m_pApp->m_nSceIndex[group]];
						vddSlv = m_pApp->lpWorkInfo->m_runSceSetVddSlv[group][m_pApp->m_nSceIndex[group]];

						vblMst = m_pApp->lpWorkInfo->m_runSceSetVblMst[group][m_pApp->m_nSceIndex[group]];
						vblSlv = m_pApp->lpWorkInfo->m_runSceSetVblSlv[group][m_pApp->m_nSceIndex[group]];

						clk1 = m_pApp->lpWorkInfo->m_runSceSetDotCLKMst[group][m_pApp->m_nSceIndex[group]];
						clk2 = m_pApp->lpWorkInfo->m_runSceSetDotCLKSlv[group][m_pApp->m_nSceIndex[group]];

						m_pApp->m_pCommand->Gf_setPower(group, vccMst, vddMst, vblMst, vccSlv, vddSlv, vblSlv);
						m_pApp->m_pCommand->Gf_setPGInfoDotClock(group, clk1, clk2);

						// Scenario의 ON/OFF 설정을 Load 한다.
						onoff_en = m_pApp->lpWorkInfo->m_runSceSetOnOff[group][m_pApp->m_nSceIndex[group]];
						onoff_delay = static_cast<ULONGLONG>(m_pApp->lpWorkInfo->m_runSceSetDelay[group][m_pApp->m_nSceIndex[group]] * 1000);
						onoff_stick = ::GetTickCount64();
					} else {
						m_pApp->m_nSceIndex[group]++;

						if (m_pApp->m_nSceIndex[group] >= SCE_MAX_STEP)
							m_pApp->m_nSceIndex[group] = 0;

						m_pApp->lpWorkInfo->m_nScenarioIndex[group] = m_pApp->m_nSceIndex[group];
					}
				} else {	// 특정 Pattern Group Rolling일 경우

					bPtnInfoLoad = FALSE;

					ptn_stick = ::GetTickCount64();

					// Pattern Group의 정보를 Load한다.
					CString ptnGroup, skey;
					skey.Format(_T("LAST_PATTERNGROUP_%c"), (group + 'A'));
					Read_SysIniFile(_T("SYSTEM"), skey, &ptnGroup);

					pDRAUTODlg->Gf_loadScenarioPatternList(group, ptnGroup, &ssa_en, &ssa_seton, &ssa_mode);
				}
			} else {
				if (ssa_en == TRUE) {
					if (ssa_seton == FALSE) {
						ssa_seton = TRUE;
						ssa_seton_delay = ::GetTickCount64();
						m_pApp->m_pCommand->Gf_setAgingSSAStartStopGroup(group, ON);
					}
				} else {
					if (ssa_seton == FALSE) {
						ssa_seton = TRUE;
						ssa_seton_delay = ::GetTickCount64();
						m_pApp->m_pCommand->Gf_setAgingSSAStartStopGroup(group, OFF);
					}

					// Pattern Interval 시간을 계산하여 Pattern을 전환한다.
					if (m_pApp->m_bThreadPtnRollingHold[group] == FALSE) {
						ptn_etick = ::GetTickCount64();
						if ((ptn_etick - ptn_stick) > static_cast<ULONGLONG>(m_pApp->lpWorkInfo->m_runScePatternScan[group])) {
							ptn_stick = ::GetTickCount64();

							ptn_name = m_pApp->lpWorkInfo->m_runScePatternName[group][ptn_index++];
							m_pApp->m_pCommand->Gf_setPGInfoPatternName(group, ptn_name);

							if (ptn_index >= m_pApp->lpWorkInfo->m_runScePatternCount[group])
								ptn_index = 0;

							ptn_nameold = ptn_name;
						}
					}
				}

				// Scenario 모드일 경우 동작한다.
				if (m_pApp->m_bScenarioModeGroup[group] == TRUE) {
					// ON/OFF 기능을 동작 시킨다.
					if (onoff_en == ON) {
						onoff_etick = ::GetTickCount64();
						if ((onoff_etick - onoff_stick) > onoff_delay) {
							onoff_stick = onoff_etick;
							if (onoff_status == ON) {
								m_pApp->m_pCommand->Gf_setPowerSequence(group, OFF, LCM_ALL, NACK);
								onoff_status = OFF;
							} else {
								m_pApp->m_pCommand->Gf_setPowerSequence(group, ON, LCM_ALL, NACK);
								onoff_status = ON;
							}
						}
					} else {
						// OFF상태로 ON/OFF Scenario Time이 끝나면 Power를 ON 해준다.
						if (onoff_status == OFF) {
							m_pApp->m_pCommand->Gf_setPowerSequence(group, ON, LCM_ALL, NACK);
							onoff_status = ON;
						}
					}

					// Aging 진행 시간과 경과 시간을 비교하여 Scenario Step을 증가 시킨다.
					tmpTime = CTime::GetCurrentTime();
					if (tmpTime > sce_etime) {
						bPtnInfoLoad = TRUE;
						m_pApp->m_nSceIndex[group]++;
						if (m_pApp->m_nSceIndex[group] >= SCE_MAX_STEP)
							m_pApp->m_nSceIndex[group] = 0;

						m_pApp->lpWorkInfo->m_nScenarioIndex[group] = m_pApp->m_nSceIndex[group];
					}


				}
			}
			//////////////////////////////////////////////////////////////////////////////
			// 경과시간 계산.
			out_etick = ::GetTickCount64();
			if (((out_etick - pDRAUTODlg->out_stick[group]) > TIM_1MIN) && (m_pApp->lpWorkInfo->m_nAgingTimeOut[group] > 0)) {
				pDRAUTODlg->out_stick[group] = ::GetTickCount64();
				m_pApp->lpWorkInfo->m_nAgingTimeOut[group] -= 1;
				if (m_pApp->m_bScenarioModeGroup[group] == TRUE)	m_pApp->lpWorkInfo->m_nScenarioTimeOut[group] -= 1;

				/* 알람 설정 경과 시간 계산 Grp-E */
				for (int i = 0; i < MAX_ALARM; i++) {
					if (m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] > 0) {
						m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] -= 1;
					}
				}
			}

			/* 알람 처리 Grp-E */
			for (int i = 0; i < MAX_ALARM; i++) {
				if (m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] == 0) {
					m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] = -1;

					m_pApp->m_pCommand->Gf_setLampStatus(TOWER_COMPLETE);

					alarmViewThread[i] = new CAlarmMessageViewThread;
					alarmViewThread[i]->alarm_idx = i;
					alarmViewThread[i]->CreateThread();

					/* 시간 알람 로그 */
					int alarm_total_time = m_pApp->lpModelInfo->m_nAlarmTotalTime[i];
					int alarm_hh = alarm_total_time / 60;
					int alarm_mm = alarm_total_time % 60;

					CString alarmLog;
					alarmLog.Format(_T("Aging Time Alarm %d. Set Time : %dHH %dMM (%d Minutes)"), i + 1, alarm_hh, alarm_mm, alarm_total_time);
					m_pApp->Gf_writeMLog(_T("[Alarm Log]"), alarmLog);
					m_pApp->Gf_writeAlarmLog(_T("[Alarm Log]"), alarmLog);

					/*CTime sTime = CTime::GetCurrentTime();
					int sHH = sTime.GetHour();
					int sMM = sTime.GetMinute();
					int sSS = sTime.GetSecond();

					CString sStr;
					sStr.Format(_T("GRP-E ALARM_%d !!! %d:%d:%d\n"), i, sHH, sMM, sSS);
					OutputDebugString(sStr);*/
				}
			}

			if (m_pApp->lpWorkInfo->m_nAgingTimeOut[group] == 0)//시간이 다 됐으면 Complete해주고 아니면 러닝상태로 표시한다.
			{
				m_pApp->m_bThreadStartGroup[group] = STOP;
				m_pApp->lpWorkInfo->m_nGroupStatus[group] = AGING_COMPLETE;
				m_pApp->lpWorkInfo->m_nGroupStatusOld[group] = AGING_COMPLETE;
				m_pApp->Gf_writeMLog(_T("[Aging]"), _T("Group-E Complete."));

				if (m_pApp->lpSystemInfo->m_nTurnOffAfterAging == TRUE) {
					m_pApp->m_pCommand->Gf_setPGInfoPatternName(group, _T("RGB_Gradation_V"));
				}
			}
		} else {
			bPtnInfoLoad = TRUE;
			ptn_index = 0;
			ptn_nameold.Empty();
		}
		Sleep(10);
	}
	return (0);
}

//################################################################################################################################################################################################################################################################################
UINT ThreadPatternRollingGroupF(LPVOID pParam) {
	CCNS_AgingChamberDlg* pDRAUTODlg = (CCNS_AgingChamberDlg*)pParam;

	int group = GROUP_F;
	int ptn_index = 0;
	int ptn_count = 0;
	BOOL bPtnInfoLoad = TRUE;
	CString ptn_name, ptn_nameold, sdata;
	ULONGLONG ptn_stick = 0, ptn_etick = 0, onoff_delay = 0, onoff_stick = 0, onoff_etick = 0, ssa_seton_delay = 0, out_etick = 0;
	CTime sce_stime, sce_etime, tmpTime;
	int onoff_en = OFF, onoff_status = ON;
	int ssa_en = OFF, ssa_seton = FALSE, ssa_mode = FALSE;
	CAlarmMessageViewThread* alarmViewThread[MAX_ALARM];

	while (true) {
		if (m_pApp->m_bThreadStartGroup[group] == START) {
			// 현재 Scenario Index의 Pattern 정보를 Load한다.
			if (bPtnInfoLoad == TRUE) {
				if (m_pApp->m_bScenarioModeGroup[group] == TRUE) {	// Scenario Mode일 경우
					if (m_pApp->lpWorkInfo->m_runSceStepEnable[group][m_pApp->m_nSceIndex[group]] == TRUE) {
						bPtnInfoLoad = FALSE;
						ptn_index = 0;

						ptn_stick = ::GetTickCount64();

						// Scenario의 시작 시간과 종료 시간을 설정한다.
						if (pDRAUTODlg->m_bPreviousFlag[group] == TRUE) {
							pDRAUTODlg->m_bPreviousFlag[group] = FALSE;
							sce_stime = CTime::GetCurrentTime();
							sce_etime = sce_stime + CTimeSpan(0, 0, m_pApp->lpWorkInfo->m_nScenarioTimeOut[group], 0);
						} else {
							sce_stime = CTime::GetCurrentTime();
							sce_etime = sce_stime + CTimeSpan(0, 0, m_pApp->lpWorkInfo->m_runSceAgingTime[group][m_pApp->m_nSceIndex[group]], 0);
							m_pApp->lpWorkInfo->m_nScenarioTimeOut[group] = m_pApp->lpWorkInfo->m_runSceAgingTime[group][m_pApp->m_nSceIndex[group]];
						}

						// Scenario의 Pattern Group의 정보를 Load한다.
						CString ptnGroup;
						ptnGroup = m_pApp->lpWorkInfo->m_runScePatternGroup[group][m_pApp->m_nSceIndex[group]];
						pDRAUTODlg->Gf_loadScenarioPatternList(group, ptnGroup, &ssa_en, &ssa_seton, &ssa_mode);

						float vccMst = 0.0, vccSlv = 0.0, vddMst = 0.0, vddSlv = 0.0, vblMst = 0.0, vblSlv = 0.0, clk1 = 0.0, clk2 = 0.0, vsync = 0.0;

						vccMst = m_pApp->lpWorkInfo->m_runSceSetVccMst[group][m_pApp->m_nSceIndex[group]];
						vccSlv = m_pApp->lpWorkInfo->m_runSceSetVccSlv[group][m_pApp->m_nSceIndex[group]];

						vddMst = m_pApp->lpWorkInfo->m_runSceSetVddMst[group][m_pApp->m_nSceIndex[group]];
						vddSlv = m_pApp->lpWorkInfo->m_runSceSetVddSlv[group][m_pApp->m_nSceIndex[group]];

						vblMst = m_pApp->lpWorkInfo->m_runSceSetVblMst[group][m_pApp->m_nSceIndex[group]];
						vblSlv = m_pApp->lpWorkInfo->m_runSceSetVblSlv[group][m_pApp->m_nSceIndex[group]];

						clk1 = m_pApp->lpWorkInfo->m_runSceSetDotCLKMst[group][m_pApp->m_nSceIndex[group]];
						clk2 = m_pApp->lpWorkInfo->m_runSceSetDotCLKSlv[group][m_pApp->m_nSceIndex[group]];

						m_pApp->m_pCommand->Gf_setPower(group, vccMst, vddMst, vblMst, vccSlv, vddSlv, vblSlv);
						m_pApp->m_pCommand->Gf_setPGInfoDotClock(group, clk1, clk2);

						// Scenario의 ON/OFF 설정을 Load 한다.
						onoff_en = m_pApp->lpWorkInfo->m_runSceSetOnOff[group][m_pApp->m_nSceIndex[group]];
						onoff_delay = static_cast<ULONGLONG>(m_pApp->lpWorkInfo->m_runSceSetDelay[group][m_pApp->m_nSceIndex[group]] * 1000);
						onoff_stick = ::GetTickCount64();
					} else {
						m_pApp->m_nSceIndex[group]++;

						if (m_pApp->m_nSceIndex[group] >= SCE_MAX_STEP)
							m_pApp->m_nSceIndex[group] = 0;

						m_pApp->lpWorkInfo->m_nScenarioIndex[group] = m_pApp->m_nSceIndex[group];
					}
				} else {	// 특정 Pattern Group Rolling일 경우

					bPtnInfoLoad = FALSE;

					ptn_stick = ::GetTickCount64();

					// Pattern Group의 정보를 Load한다.
					CString ptnGroup, skey;
					skey.Format(_T("LAST_PATTERNGROUP_%c"), (group + 'A'));
					Read_SysIniFile(_T("SYSTEM"), skey, &ptnGroup);

					pDRAUTODlg->Gf_loadScenarioPatternList(group, ptnGroup, &ssa_en, &ssa_seton, &ssa_mode);
				}
			} else {
				if (ssa_en == TRUE) {
					if (ssa_seton == FALSE) {
						ssa_seton = TRUE;
						ssa_seton_delay = ::GetTickCount64();
						m_pApp->m_pCommand->Gf_setAgingSSAStartStopGroup(group, ON);
					}
				} else {
					if (ssa_seton == FALSE) {
						ssa_seton = TRUE;
						ssa_seton_delay = ::GetTickCount64();
						m_pApp->m_pCommand->Gf_setAgingSSAStartStopGroup(group, OFF);
					}

					// Pattern Interval 시간을 계산하여 Pattern을 전환한다.
					if (m_pApp->m_bThreadPtnRollingHold[group] == FALSE) {
						ptn_etick = ::GetTickCount64();
						if ((ptn_etick - ptn_stick) > static_cast<ULONGLONG>(m_pApp->lpWorkInfo->m_runScePatternScan[group])) {
							ptn_stick = ::GetTickCount64();

							ptn_name = m_pApp->lpWorkInfo->m_runScePatternName[group][ptn_index++];
							m_pApp->m_pCommand->Gf_setPGInfoPatternName(group, ptn_name);

							if (ptn_index >= m_pApp->lpWorkInfo->m_runScePatternCount[group])
								ptn_index = 0;

							ptn_nameold = ptn_name;
						}
					}
				}

				// Scenario 모드일 경우 동작한다.
				if (m_pApp->m_bScenarioModeGroup[group] == TRUE) {
					// ON/OFF 기능을 동작 시킨다.
					if (onoff_en == ON) {
						onoff_etick = ::GetTickCount64();
						if ((onoff_etick - onoff_stick) > onoff_delay) {
							onoff_stick = onoff_etick;
							if (onoff_status == ON) {
								m_pApp->m_pCommand->Gf_setPowerSequence(group, OFF, LCM_ALL, NACK);
								onoff_status = OFF;
							} else {
								m_pApp->m_pCommand->Gf_setPowerSequence(group, ON, LCM_ALL, NACK);
								onoff_status = ON;
							}
						}
					} else {
						// OFF상태로 ON/OFF Scenario Time이 끝나면 Power를 ON 해준다.
						if (onoff_status == OFF) {
							m_pApp->m_pCommand->Gf_setPowerSequence(group, ON, LCM_ALL, NACK);
							onoff_status = ON;
						}
					}

					// Aging 진행 시간과 경과 시간을 비교하여 Scenario Step을 증가 시킨다.
					tmpTime = CTime::GetCurrentTime();
					if (tmpTime > sce_etime) {
						bPtnInfoLoad = TRUE;
						m_pApp->m_nSceIndex[group]++;
						if (m_pApp->m_nSceIndex[group] >= SCE_MAX_STEP)
							m_pApp->m_nSceIndex[group] = 0;

						m_pApp->lpWorkInfo->m_nScenarioIndex[group] = m_pApp->m_nSceIndex[group];
					}


				}
			}
			//////////////////////////////////////////////////////////////////////////////
			// 경과시간 계산.
			out_etick = ::GetTickCount64();
			if (((out_etick - pDRAUTODlg->out_stick[group]) > TIM_1MIN) && (m_pApp->lpWorkInfo->m_nAgingTimeOut[group] > 0)) {
				pDRAUTODlg->out_stick[group] = ::GetTickCount64();
				m_pApp->lpWorkInfo->m_nAgingTimeOut[group] -= 1;
				if (m_pApp->m_bScenarioModeGroup[group] == TRUE)	m_pApp->lpWorkInfo->m_nScenarioTimeOut[group] -= 1;

				/* 알람 설정 경과 시간 계산 Grp-F */
				for (int i = 0; i < MAX_ALARM; i++) {
					if (m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] > 0) {
						m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] -= 1;
					}
				}
			}

			/* 알람 처리 Grp-F */
			for (int i = 0; i < MAX_ALARM; i++) {
				if (m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] == 0) {
					m_pApp->lpWorkInfo->m_nAlarmTimeOut[group][i] = -1;

					m_pApp->m_pCommand->Gf_setLampStatus(TOWER_COMPLETE);

					alarmViewThread[i] = new CAlarmMessageViewThread;
					alarmViewThread[i]->alarm_idx = i;
					alarmViewThread[i]->CreateThread();

					/* 시간 알람 로그 */
					int alarm_total_time = m_pApp->lpModelInfo->m_nAlarmTotalTime[i];
					int alarm_hh = alarm_total_time / 60;
					int alarm_mm = alarm_total_time % 60;

					CString alarmLog;
					alarmLog.Format(_T("Aging Time Alarm %d. Set Time : %dHH %dMM (%d Minutes)"), i + 1, alarm_hh, alarm_mm, alarm_total_time);
					m_pApp->Gf_writeMLog(_T("[Alarm Log]"), alarmLog);
					m_pApp->Gf_writeAlarmLog(_T("[Alarm Log]"), alarmLog);

					/*CTime sTime = CTime::GetCurrentTime();
					int sHH = sTime.GetHour();
					int sMM = sTime.GetMinute();
					int sSS = sTime.GetSecond();

					CString sStr;
					sStr.Format(_T("GRP-F ALARM_%d !!! %d:%d:%d\n"), i, sHH, sMM, sSS);
					OutputDebugString(sStr);*/
				}
			}

			if (m_pApp->lpWorkInfo->m_nAgingTimeOut[group] == 0)//시간이 다 됐으면 Complete해주고 아니면 러닝상태로 표시한다.
			{
				m_pApp->m_bThreadStartGroup[group] = STOP;
				m_pApp->lpWorkInfo->m_nGroupStatus[group] = AGING_COMPLETE;
				m_pApp->lpWorkInfo->m_nGroupStatusOld[group] = AGING_COMPLETE;
				m_pApp->Gf_writeMLog(_T("[Aging]"), _T("Group-F Complete."));

				if (m_pApp->lpSystemInfo->m_nTurnOffAfterAging == TRUE) {
					m_pApp->m_pCommand->Gf_setPGInfoPatternName(group, _T("RGB_Gradation_V"));
				}
			}
		} else {
			bPtnInfoLoad = TRUE;
			ptn_index = 0;
			ptn_nameold.Empty();
		}
		Sleep(10);
	}
	return (0);
}

// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialog {
public:
	CAboutDlg();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_ABOUTBOX };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD) {}

void CAboutDlg::DoDataExchange(CDataExchange* pDX) {
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
END_MESSAGE_MAP()


// CCNS_AgingChamberDlg 대화 상자




CCNS_AgingChamberDlg::CCNS_AgingChamberDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCNS_AgingChamberDlg::IDD, pParent) {
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CCNS_AgingChamberDlg::DoDataExchange(CDataExchange* pDX) {
  CDialog::DoDataExchange(pDX);

  DDX_Control(pDX, IDC_PROG_RUNTIME, m_progRuntime);
  DDX_Control(pDX, IDC_CBO_ACTGROUP_MODELGROUP_LIST, m_cboActGrModelGroupList);
  DDX_Control(pDX, IDC_CBO_ACTGROUP_MODEL_SELECT, m_cboActGrModelSelList);
  DDX_Control(pDX, IDC_CBO_ACTGROUP_PTN_GROUP_LIST, m_cboActGrPtnGroupSelList);
  DDX_Control(pDX, IDC_BTN_USER_ID, m_btnUserId);
  DDX_Control(pDX, IDC_STT_ACTIVEGROUP_STATUS, m_sttActGrAgingStatus);
  DDX_Control(pDX, IDC_BTN_FUSING, m_btnActGrFusing);
  DDX_Control(pDX, IDC_EDT_ACTGROUP_INTERVAL, m_edtActGrPtnScan);
  DDX_Control(pDX, IDC_BTN_MODEL_INFO, m_btnModelinfo);
  DDX_Control(pDX, IDC_BTN_PATTERN_INFO, m_btnPtnInfo);
  DDX_Control(pDX, IDC_BTN_BMP_INFO, m_btnBmpInfo);
  DDX_Control(pDX, IDC_BTN_AUTO_FW, m_btnAutoFw);
  DDX_Control(pDX, IDC_BTN_SYSTEM, m_btnSystemInfo);
  DDX_Control(pDX, IDC_BTN_EXIT, m_btnExit);
  DDX_Control(pDX, IDC_STT_SET_AGING_TIME_VALUE, m_sttActGrAgingSetTimeVal);
  DDX_Control(pDX, IDC_STT_ACTIVEGROUP_MODEL_NAME, m_sttActGrModelName);
  DDX_Control(pDX, IDC_BTN_START, m_btnActGrAgingStart);
  DDX_Control(pDX, IDC_BTN_HOLD, m_btnActGrAgingHold);
  DDX_Control(pDX, IDC_BTN_STOP, m_btnActGrAgingEnd);
  DDX_Control(pDX, IDC_STT_ACTIVEGROUP_CHANNEL, m_sttActGrAgingGroupDisp);
  DDX_Control(pDX, IDC_STT_ELAPSEDTIME_VALUE, m_sttActGrAgingElapsTimeVal);
  DDX_Control(pDX, IDC_STT_REMAINING_TIME_VALUE,
              m_sttActGrAgingRemainingTimeVal);

  DDX_Control(pDX, IDC_BTN_VIEW_ERROR_MSG, m_btnErrorView);
  DDX_Control(pDX, IDC_BTN_ALARM_OFF, m_btnAlarmOff);
}

BEGIN_MESSAGE_MAP(CCNS_AgingChamberDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_WM_CTLCOLOR()
	ON_WM_TIMER()
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BTN_USER_ID, &CCNS_AgingChamberDlg::OnBnClickedBtnUserId)
	ON_BN_CLICKED(IDC_BTN_MODEL_INFO, &CCNS_AgingChamberDlg::OnBnClickedBtnModelInfo)
	ON_BN_CLICKED(IDC_BTN_PATTERN_INFO, &CCNS_AgingChamberDlg::OnBnClickedBtnPatternInfo)
	ON_BN_CLICKED(IDC_BTN_BMP_INFO, &CCNS_AgingChamberDlg::OnBnClickedBtnBmpInfo)
	ON_BN_CLICKED(IDC_BTN_AUTO_FW, &CCNS_AgingChamberDlg::OnBnClickedBtnAutoFw)
	ON_BN_CLICKED(IDC_BTN_SYSTEM, &CCNS_AgingChamberDlg::OnBnClickedBtnSystem)
	ON_CBN_SELCHANGE(IDC_CBO_ACTGROUP_MODELGROUP_LIST, &CCNS_AgingChamberDlg::OnCbnSelchangeCboActgroupModelgroupList)
	ON_BN_CLICKED(IDC_BTN_GROUP_A, &CCNS_AgingChamberDlg::OnBnClickedBtnGroupA)
	ON_BN_CLICKED(IDC_BTN_GROUP_B, &CCNS_AgingChamberDlg::OnBnClickedBtnGroupB)
	ON_BN_CLICKED(IDC_BTN_GROUP_C, &CCNS_AgingChamberDlg::OnBnClickedBtnGroupC)
	ON_BN_CLICKED(IDC_BTN_GROUP_D, &CCNS_AgingChamberDlg::OnBnClickedBtnGroupD)
	ON_BN_CLICKED(IDC_BTN_GROUP_E, &CCNS_AgingChamberDlg::OnBnClickedBtnGroupE)
	ON_BN_CLICKED(IDC_BTN_GROUP_F, &CCNS_AgingChamberDlg::OnBnClickedBtnGroupF)
	ON_BN_CLICKED(IDC_BTN_MEASURE_VCC, &CCNS_AgingChamberDlg::OnBnClickedBtnMeasureVcc)
	ON_BN_CLICKED(IDC_BTN_MEASURE_VDD, &CCNS_AgingChamberDlg::OnBnClickedBtnMeasureVdd)
	ON_BN_CLICKED(IDC_BTN_MEASURE_VBL, &CCNS_AgingChamberDlg::OnBnClickedBtnMeasureVbl)
	ON_BN_CLICKED(IDC_BTN_ALL_ON, &CCNS_AgingChamberDlg::OnBnClickedBtnAllOn)
	ON_BN_CLICKED(IDC_BTN_ALL_OFF, &CCNS_AgingChamberDlg::OnBnClickedBtnAllOff)
	ON_BN_CLICKED(IDC_BTN_OP_CH_SAVE, &CCNS_AgingChamberDlg::OnBnClickedBtnOpChSave)
	//	ON_MESSAGE(WM_ETH_TCP_RECEIVE, OnTcpReceive)
	ON_MESSAGE(WM_ETH_UDP_RECEIVE, OnUdpReceive)
	ON_MESSAGE(WM_RS232_RECEIVED, OnRs232Receive)
	ON_BN_CLICKED(IDC_BTN_FUSING, &CCNS_AgingChamberDlg::OnBnClickedBtnFusing)
	ON_BN_CLICKED(IDC_BTN_START, &CCNS_AgingChamberDlg::OnBnClickedBtnStart)
	ON_BN_CLICKED(IDC_BTN_HOLD, &CCNS_AgingChamberDlg::OnBnClickedBtnHold)
	ON_BN_CLICKED(IDC_BTN_STOP, &CCNS_AgingChamberDlg::OnBnClickedBtnStop)
	ON_BN_CLICKED(IDC_BTN_OP_CH01, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh01)
	ON_BN_CLICKED(IDC_BTN_OP_CH02, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh02)
	ON_BN_CLICKED(IDC_BTN_OP_CH03, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh03)
	ON_BN_CLICKED(IDC_BTN_OP_CH04, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh04)
	ON_BN_CLICKED(IDC_BTN_OP_CH05, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh05)
	ON_BN_CLICKED(IDC_BTN_OP_CH06, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh06)
	ON_BN_CLICKED(IDC_BTN_OP_CH07, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh07)
	ON_BN_CLICKED(IDC_BTN_OP_CH08, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh08)
	ON_BN_CLICKED(IDC_BTN_OP_CH09, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh09)
	ON_BN_CLICKED(IDC_BTN_OP_CH10, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh10)
	ON_BN_CLICKED(IDC_BTN_OP_CH11, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh11)
	ON_BN_CLICKED(IDC_BTN_OP_CH12, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh12)
	ON_BN_CLICKED(IDC_BTN_OP_CH13, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh13)
	ON_BN_CLICKED(IDC_BTN_OP_CH14, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh14)
	ON_BN_CLICKED(IDC_BTN_OP_CH15, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh15)
	ON_BN_CLICKED(IDC_BTN_OP_CH16, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh16)
	ON_BN_CLICKED(IDC_BTN_OP_CH17, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh17)
	ON_BN_CLICKED(IDC_BTN_OP_CH18, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh18)
	ON_BN_CLICKED(IDC_BTN_OP_CH19, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh19)
	ON_BN_CLICKED(IDC_BTN_OP_CH20, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh20)
	ON_BN_CLICKED(IDC_BTN_OP_CH21, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh21)
	ON_BN_CLICKED(IDC_BTN_OP_CH22, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh22)
	ON_BN_CLICKED(IDC_BTN_OP_CH23, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh23)
	ON_BN_CLICKED(IDC_BTN_OP_CH24, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh24)
	ON_BN_CLICKED(IDC_BTN_OP_CH25, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh25)
	ON_BN_CLICKED(IDC_BTN_OP_CH26, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh26)
	ON_BN_CLICKED(IDC_BTN_OP_CH27, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh27)
	ON_BN_CLICKED(IDC_BTN_OP_CH28, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh28)
	ON_BN_CLICKED(IDC_BTN_OP_CH29, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh29)
	ON_BN_CLICKED(IDC_BTN_OP_CH30, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh30)
	ON_BN_CLICKED(IDC_BTN_OP_CH31, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh31)
	ON_BN_CLICKED(IDC_BTN_OP_CH32, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh32)
	ON_BN_CLICKED(IDC_BTN_OP_CH33, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh33)
	ON_BN_CLICKED(IDC_BTN_OP_CH34, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh34)
	ON_BN_CLICKED(IDC_BTN_OP_CH35, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh35)
	ON_BN_CLICKED(IDC_BTN_OP_CH36, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh36)
	ON_BN_CLICKED(IDC_BTN_OP_CH37, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh37)
	ON_BN_CLICKED(IDC_BTN_OP_CH38, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh38)
	ON_BN_CLICKED(IDC_BTN_OP_CH39, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh39)
	ON_BN_CLICKED(IDC_BTN_OP_CH40, &CCNS_AgingChamberDlg::OnBnClickedBtnOpCh40)


	ON_BN_CLICKED(IDC_BTN_VIEW_ERROR_MSG, &CCNS_AgingChamberDlg::OnBnClickedBtnViewErrorMsg)
	ON_BN_CLICKED(IDC_BTN_EXIT, &CCNS_AgingChamberDlg::OnBnClickedBtnExit)

	ON_BN_CLICKED(IDC_BTN_ALARM_OFF, &CCNS_AgingChamberDlg::OnBnClickedBtnAlarmOff)
	ON_BN_CLICKED(IDC_BTN_SENSOR_VIEW, &CCNS_AgingChamberDlg::OnBnClickedBtnSensorView)
	ON_BN_CLICKED(IDC_BTN_MAIN_ON_01, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOn01)
	ON_BN_CLICKED(IDC_BTN_MAIN_ON_02, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOn02)
	ON_BN_CLICKED(IDC_BTN_MAIN_ON_03, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOn03)
	ON_BN_CLICKED(IDC_BTN_MAIN_ON_04, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOn04)
	ON_BN_CLICKED(IDC_BTN_MAIN_ON_05, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOn05)
	ON_BN_CLICKED(IDC_BTN_MAIN_ON_06, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOn06)
	ON_BN_CLICKED(IDC_BTN_MAIN_ON_07, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOn07)
	ON_BN_CLICKED(IDC_BTN_MAIN_ON_08, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOn08)
	ON_BN_CLICKED(IDC_BTN_MAIN_ON_09, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOn09)
	ON_BN_CLICKED(IDC_BTN_MAIN_ON_10, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOn10)
	ON_BN_CLICKED(IDC_BTN_MAIN_OFF_01, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOff01)
	ON_BN_CLICKED(IDC_BTN_MAIN_OFF_02, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOff02)
	ON_BN_CLICKED(IDC_BTN_MAIN_OFF_03, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOff03)
	ON_BN_CLICKED(IDC_BTN_MAIN_OFF_04, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOff04)
	ON_BN_CLICKED(IDC_BTN_MAIN_OFF_05, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOff05)
	ON_BN_CLICKED(IDC_BTN_MAIN_OFF_06, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOff06)
	ON_BN_CLICKED(IDC_BTN_MAIN_OFF_07, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOff07)
	ON_BN_CLICKED(IDC_BTN_MAIN_OFF_08, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOff08)
	ON_BN_CLICKED(IDC_BTN_MAIN_OFF_09, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOff09)
	ON_BN_CLICKED(IDC_BTN_MAIN_OFF_10, &CCNS_AgingChamberDlg::OnBnClickedBtnMainOff10)
	ON_CBN_SELCHANGE(IDC_CBO_ACTGROUP_MODEL_SELECT, &CCNS_AgingChamberDlg::OnCbnSelchangeCboActgroupModelSelect)
	//		ON_STN_DBLCLK(IDC_STT_TEMP_DIS, &CCNS_AgingChamberDlg::OnStnDblclickSttTempDis)
	ON_WM_ERASEBKGND()
	ON_WM_MOUSEHOVER()
	//ON_WM_DRAWITEM()
	ON_BN_CLICKED(IDC_BUTTON_TEST, &CCNS_AgingChamberDlg::OnBnClickedButtonTest)
END_MESSAGE_MAP()


// CCNS_AgingChamberDlg 메시지 처리기
/*
LRESULT CCNS_AgingChamberDlg::OnTcpReceive(WPARAM wParam, LPARAM lParam)
{
	CString strPacket;

	m_pApp->Gf_writeMLog("<<TCP Recv>>", (char*)wParam);


	strPacket.Format(_T("%s"), char_To_wchar((char*)wParam));
	m_pApp->Gf_processPacket(strPacket);

	return 0;
}
*/

// CVH_AutoChamberDlg 메시지 처리기
LRESULT CCNS_AgingChamberDlg::OnUdpReceive(WPARAM wParam, LPARAM lParam) {
	CString strPacket;
	CString recvPacket;
	CString recvIP;
	//	int recvGr;
	//	int recvCh;
	int recvCMD = 0;
	int ntoken = 0;


#if (DEBUG_COMM_LOG==1)
	m_pApp->Gf_writeMLog("<<UDP Recv>>", (char*)wParam);
#endif

	strPacket.Format(_T("%s"), char_To_wchar((char*)wParam));
	//m_pApp->udp_processPacket(strPacket);
	m_pApp->Gf_processPacket(strPacket);

	return 0;
}

LRESULT CCNS_AgingChamberDlg::OnRs232Receive(WPARAM wParam, LPARAM lParam) {
	Lf_updateTempeInfo((char*)wParam);

	return (0);
}

BOOL CCNS_AgingChamberDlg::OnInitDialog() {
	CDialog::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL) {
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty()) {
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.	

	CMenu* p_menu = this->GetSystemMenu(FALSE);
	p_menu->EnableMenuItem(SC_CLOSE, MF_BYCOMMAND | MF_GRAYED);

	lpSystemInfo = m_pApp->GetSystemInfo();
	lpModelInfo = m_pApp->GetModelInfo();
	lpWorkInfo = m_pApp->GetWorkInfo();

	//	m_pApp->Gf_setServerOpen();
	Lf_initValue();
	Lf_initControlItems();
	Lf_initFonts();
	Lf_initColorBrush();
	Lf_initButtonIcon();

	Lf_updateGroupInfo(m_pApp->m_actGroup);

	AfxBeginThread(ThreadPatternRollingGroupA, this);
	AfxBeginThread(ThreadPatternRollingGroupB, this);
	AfxBeginThread(ThreadPatternRollingGroupC, this);
	AfxBeginThread(ThreadPatternRollingGroupD, this);
	AfxBeginThread(ThreadPatternRollingGroupE, this);
	AfxBeginThread(ThreadPatternRollingGroupF, this);

	SetTimer(1, TIM1_INTERVAL, NULL);
	SetTimer(9, 2000, NULL);
	SetTimer(10, WORK_RATIO_INTERVAL, NULL);

	ShowWindow(SW_MAXIMIZE);

	this->SetWindowText(m_pApp->m_softwareTitle);

	Lf_initDesing();

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CCNS_AgingChamberDlg::OnDestroy() {
	CDialog::OnDestroy();


	for (int i = 0; i < COLOR_IDX_MAX; i++)		mBrush[i].DeleteObject();
	for (int i = 0; i < FONT_IDX_MAX; i++)		mFont[i].DeleteObject();
}


BOOL CCNS_AgingChamberDlg::PreTranslateMessage(MSG* pMsg) {
	if (pMsg->message == WM_KEYDOWN) {
		switch (pMsg->wParam) {
		case 'A':
		case 'a':
		{
			/*CMessageQuestion qdlg;
			qdlg.DoModal();*/
			return TRUE;
		}

		case VK_SPACE:
			return 1;
		case VK_ESCAPE:
			return 1;
		case VK_RETURN:
			return 1;
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CCNS_AgingChamberDlg::Lf_getTemperature() {
	char sendPacket[100] = { 0, };
	DWORD dwsize;

	// Chamber Temp Read. 마지막에 CR코드가 들어간다.
	sprintf_s(sendPacket, "%c01DRS,%02d,0016%c%c", _STX_, TEMP_POINT, 0x0D, 0x0A);
	dwsize = strlen(sendPacket);
	m_pApp->Gf_sendRs232Data((BYTE*)sendPacket, dwsize);

	// 1분에 1회씩 Temperature Log를 기록한다.
	CTime time = CTime::GetCurrentTime();
	if (m_nTempLogWriteMin != time.GetMinute()) {
		m_nTempLogWriteMin = time.GetMinute();
		Lf_writeTempLog();
	}
}

void CCNS_AgingChamberDlg::Lf_updateTempeInfo(char* szpacket) {
	CString sdata;
	char szCmd[5] = { 0, };
	char szRet[5] = { 0, };
	int high, low;
	if (szpacket[0] == _STX_) {
		memcpy(szCmd, &szpacket[3], 3);
		memcpy(szRet, &szpacket[7], 2);

		if (!strcmp(szRet, "OK")) {
			if (!strcmp(szCmd, "DRS")) {
				for (int tp = 0; tp < (TEMP_CNT); tp++) {
					int nVal;
					sscanf_s(&szpacket[(tp * 10) + 10], "%04X", &high);
					sscanf_s(&szpacket[(tp * 10) + 15], "%04X", &low);
					nVal = (high << 16) | (low & 0x0000FFFF);
					memcpy(&lpWorkInfo->m_fTempReadVal[tp], &nVal, 4);

					if (lpWorkInfo->m_fTempReadVal[tp] > 150.0)	lpWorkInfo->m_fTempReadVal[tp] = 0.0;

					sdata.Format(_T("%.1f"), lpWorkInfo->m_fTempReadVal[tp]);
					m_pSttTemperValue[tp]->SetWindowText(sdata);
				}
			}
		}
	}
}

void CCNS_AgingChamberDlg::Lf_writeTempLog() {
	FILE* fp;

	char filepath[128] = { 0 };
	char buff[256] = { 0 };
	char dataline[1024] = { 0 };

	SYSTEMTIME sysTime;
	::GetSystemTime(&sysTime);
	CTime time = CTime::GetCurrentTime();

	sprintf_s(filepath, ".\\Logs\\TemperatureLog\\TempLog_%04d%02d%02d.csv", time.GetYear(), time.GetMonth(), time.GetDay());
	fopen_s(&fp, filepath, "r+");
	if (fp == NULL) {
		if ((_access(".\\Logs\\TemperatureLog", 0)) == -1)
			_mkdir(".\\Logs\\TemperatureLog");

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

		sprintf_s(buff, "Hour,Minute,CH1,CH2,CH3,CH4,CH5,CH6,CH7,CH8,CH9,CH10,CH11,CH12\n");
		fprintf(fp, "%s", buff);
	}

	fseek(fp, 0L, SEEK_END);

	sprintf_s(buff, "%02d,%02d,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f",
		time.GetHour(),
		time.GetMinute(),
		(lpWorkInfo->m_fTempReadVal[0]),
		(lpWorkInfo->m_fTempReadVal[1]),
		(lpWorkInfo->m_fTempReadVal[2]),
		(lpWorkInfo->m_fTempReadVal[3]),
		(lpWorkInfo->m_fTempReadVal[4]),
		(lpWorkInfo->m_fTempReadVal[5]),
		(lpWorkInfo->m_fTempReadVal[6]),
		(lpWorkInfo->m_fTempReadVal[7]),
		(lpWorkInfo->m_fTempReadVal[8]),
		(lpWorkInfo->m_fTempReadVal[9]),
		(lpWorkInfo->m_fTempReadVal[10]),
		(lpWorkInfo->m_fTempReadVal[11]));

	char* pos = dataline;

	sprintf_s(dataline, "%s\n", buff);
	fprintf(fp, "%s", pos);

	fclose(fp);
}

void CCNS_AgingChamberDlg::Lf_initControlItems() {
	int i = 0;

	i = 0;
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH01);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH02);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH03);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH04);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH05);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH06);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH07);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH08);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH09);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH10);

	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH11);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH12);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH13);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH14);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH15);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH16);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH17);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH18);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH19);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH20);

	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH21);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH22);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH23);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH24);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH25);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH26);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH27);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH28);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH29);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH30);

	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH31);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH32);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH33);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH34);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH35);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH36);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH37);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH38);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH39);
	m_pBtnOpChSet[i++] = (CButton*)GetDlgItem(IDC_BTN_OP_CH40);

	i = 0;
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH01);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH02);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH03);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH04);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH05);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH06);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH07);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH08);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH09);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH10);

	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH11);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH12);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH13);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH14);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH15);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH16);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH17);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH18);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH19);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH20);

	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH21);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH22);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH23);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH24);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH25);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH26);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH27);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH28);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH29);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH30);

	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH31);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH32);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH33);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH34);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH35);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH36);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH37);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH38);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH39);
	m_pSttMeasInfoVolts[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_VOLT_CH40);

	i = 0;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH01;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH02;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH03;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH04;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH05;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH06;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH07;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH08;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH09;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH10;

	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH11;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH12;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH13;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH14;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH15;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH16;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH17;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH18;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH19;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH20;

	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH21;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH22;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH23;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH24;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH25;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH26;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH27;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH28;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH29;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH30;

	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH31;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH32;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH33;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH34;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH35;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH36;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH37;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH38;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH39;
	m_nSttDlgCtrlVoltID[i++] = IDC_STT_MEASURE_VOLT_CH40;

	i = 0;
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH01);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH02);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH03);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH04);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH05);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH06);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH07);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH08);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH09);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH10);

	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH11);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH12);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH13);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH14);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH15);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH16);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH17);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH18);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH19);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH20);

	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH21);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH22);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH23);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH24);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH25);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH26);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH27);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH28);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH29);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH30);

	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH31);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH32);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH33);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH34);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH35);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH36);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH37);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH38);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH39);
	m_pSttMeasInfoAmp[i++] = (CStatic*)GetDlgItem(IDC_STT_MEASURE_AMP_CH40);

	i = 0;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH01;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH02;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH03;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH04;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH05;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH06;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH07;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH08;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH09;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH10;

	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH11;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH12;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH13;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH14;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH15;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH16;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH17;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH18;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH19;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH20;

	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH21;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH22;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH23;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH24;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH25;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH26;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH27;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH28;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH29;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH30;

	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH31;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH32;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH33;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH34;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH35;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH36;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH37;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH38;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH39;
	m_nSttDlgCtrlAmpereID[i++] = IDC_STT_MEASURE_AMP_CH40;

	i = 0;
	m_pSttGroupSta[i++] = (CStatic*)GetDlgItem(IDC_STT_STATUS_GROUP_A);
	m_pSttGroupSta[i++] = (CStatic*)GetDlgItem(IDC_STT_STATUS_GROUP_B);
	m_pSttGroupSta[i++] = (CStatic*)GetDlgItem(IDC_STT_STATUS_GROUP_C);
	m_pSttGroupSta[i++] = (CStatic*)GetDlgItem(IDC_STT_STATUS_GROUP_D);
	m_pSttGroupSta[i++] = (CStatic*)GetDlgItem(IDC_STT_STATUS_GROUP_E);
	m_pSttGroupSta[i++] = (CStatic*)GetDlgItem(IDC_STT_STATUS_GROUP_F);

	i = 0;
	m_pBtnGroupSel[i++] = (CButton*)GetDlgItem(IDC_BTN_GROUP_A);
	m_pBtnGroupSel[i++] = (CButton*)GetDlgItem(IDC_BTN_GROUP_B);
	m_pBtnGroupSel[i++] = (CButton*)GetDlgItem(IDC_BTN_GROUP_C);
	m_pBtnGroupSel[i++] = (CButton*)GetDlgItem(IDC_BTN_GROUP_D);
	m_pBtnGroupSel[i++] = (CButton*)GetDlgItem(IDC_BTN_GROUP_E);
	m_pBtnGroupSel[i++] = (CButton*)GetDlgItem(IDC_BTN_GROUP_F);

	i = 0;
	m_pSttTemperCh[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_TIT_CH1);
	m_pSttTemperCh[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_TIT_CH2);
	m_pSttTemperCh[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_TIT_CH3);
	m_pSttTemperCh[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_TIT_CH4);
	m_pSttTemperCh[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_TIT_CH5);
	m_pSttTemperCh[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_TIT_CH6);
	m_pSttTemperCh[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_TIT_CH7);
	m_pSttTemperCh[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_TIT_CH8);
	m_pSttTemperCh[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_TIT_CH9);
	m_pSttTemperCh[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_TIT_CH10);
	m_pSttTemperCh[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_TIT_CH11);
	m_pSttTemperCh[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_TIT_CH12);

	i = 0;
	m_pSttTemperValue[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_CH1);
	m_pSttTemperValue[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_CH2);
	m_pSttTemperValue[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_CH3);
	m_pSttTemperValue[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_CH4);
	m_pSttTemperValue[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_CH5);
	m_pSttTemperValue[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_CH6);
	m_pSttTemperValue[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_CH7);
	m_pSttTemperValue[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_CH8);
	m_pSttTemperValue[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_CH9);
	m_pSttTemperValue[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_CH10);
	m_pSttTemperValue[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_CH11);
	m_pSttTemperValue[i++] = (CStatic*)GetDlgItem(IDC_STT_DISPLAY_TEMP_CH12);
}

void CCNS_AgingChamberDlg::OnSysCommand(UINT nID, LPARAM lParam) {
	if ((nID & 0xFFF0) == IDM_ABOUTBOX) {
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	} else {
		CDialog::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CCNS_AgingChamberDlg::OnPaint() {
	if (IsIconic()) {
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	} else {
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트
		CRect rect, rect_ori;
		int i = 0;
		BYTE color = 0;

		GetClientRect(&rect);
		rect_ori = rect;

		/**************************************************************************************/
		/* logo space */
		rect.right = 260;
		rect.bottom = 150;
		//dc.FillSolidRect(rect, RGB(255,203,205)); //Pink
		//dc.FillSolidRect(rect, RGB(96, 125, 139));
		//dc.FillSolidRect(rect, ::GetSysColor(COLOR_3DFACE));
		dc.FillSolidRect(rect, COLOR_WHITE);
		//add border
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, COLOR_GRAY224);
		dc.SelectObject(&pen);
		dc.Rectangle(rect);


		/* groups tab space */
		rect.left = rect.right;
		rect.right = rect_ori.right;
		//dc.FillSolidRect(rect, RGB(190,190,190)); // dark gray
		//dc.FillSolidRect(rect, RGB(96, 125, 139));
		dc.FillSolidRect(rect, COLOR_BG);

		/**************************************************************************************/
#if 0
		rect.top = rect.bottom;
		rect.left = rect_ori.left;
		rect.right = 260;
		rect.bottom = rect_ori.bottom;
		dc.FillSolidRect(rect, RGB(255, 255, 255));//0,200,184	255,255,255

		rect.left = rect.right;
		rect.right = rect_ori.right;
		for (i = 0; i <= 20; i++) {
			if (i % 2 == 0) {
				rect.top = i + 150;
				rect.bottom = i + 1 + 150;
				dc.FillSolidRect(rect, RGB(250 - (i * 3), 250 - (i * 3), 250 - (i * 3)));
			} else {
				rect.top = i + 150;
				rect.bottom = i + 1 + 150;
				dc.FillSolidRect(rect, RGB(190, 190, 190));
			}
		}


		rect.top = rect.bottom;
		rect.bottom = rect_ori.bottom;
		dc.FillSolidRect(rect, RGB(190, 190, 190));//
#else
		/* side menus space */
		rect.top = rect.bottom;
		rect.left = rect_ori.left;
		rect.right = 260;
		rect.bottom = rect_ori.bottom;
		//dc.FillSolidRect(rect, RGB(255,255,255));//0,200,184	255,255,255
		//dc.FillSolidRect(rect, ::GetSysColor(COLOR_3DFACE));//0,200,184	255,255,255
		dc.FillSolidRect(rect, COLOR_PRIMARY_DARK);

		rect.left = rect.right;
		rect.right = rect_ori.right;

		rect.top = rect.bottom;
		rect.bottom = rect_ori.bottom;
		//dc.FillSolidRect(rect, RGB(255,255,255));//190,190,190
		//dc.FillSolidRect(rect, ::GetSysColor(COLOR_3DFACE));//190,190,190
		dc.FillSolidRect(rect, COLOR_PRIMARY_DARK);

#endif
		CDialog::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CCNS_AgingChamberDlg::OnQueryDragIcon() {
	return static_cast<HCURSOR>(m_hIcon);
}

void CCNS_AgingChamberDlg::Lf_initFonts() {
	mFont[0].CreateFont(150, 70, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("Arial"));
	GetDlgItem(IDC_STT_ACTIVEGROUP_CHANNEL)->SetFont(&mFont[0]);

	mFont[1].CreateFont(60, 26, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("Arial"));
	GetDlgItem(IDC_STT_ACTIVEGROUP_MODEL_NAME)->SetFont(&mFont[1]);

	mFont[2].CreateFont(40, 16, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("Arial"));
	GetDlgItem(IDC_STT_ACTIVEGROUP_STATUS)->SetFont(&mFont[2]);


	mFont[3].CreateFont(30, 12, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("Arial"));
	GetDlgItem(IDC_BTN_GROUP_A)->SetFont(&mFont[3]);
	GetDlgItem(IDC_BTN_GROUP_B)->SetFont(&mFont[3]);
	GetDlgItem(IDC_BTN_GROUP_C)->SetFont(&mFont[3]);
	GetDlgItem(IDC_BTN_GROUP_D)->SetFont(&mFont[3]);
	GetDlgItem(IDC_BTN_GROUP_E)->SetFont(&mFont[3]);
	GetDlgItem(IDC_BTN_GROUP_F)->SetFont(&mFont[3]);
	GetDlgItem(IDC_STT_WORKING_RATE_TIT)->SetFont(&mFont[3]);
	GetDlgItem(IDC_STT_MA_WORKRATIO_VAL)->SetFont(&mFont[3]);
	GetDlgItem(IDC_STT_OPERATION_TIT)->SetFont(&mFont[3]);

	mFont[4].CreateFont(26, 11, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("Arial"));
	GetDlgItem(IDC_STT_STATUS_GROUP_A)->SetFont(&mFont[4]);
	GetDlgItem(IDC_STT_STATUS_GROUP_B)->SetFont(&mFont[4]);
	GetDlgItem(IDC_STT_STATUS_GROUP_C)->SetFont(&mFont[4]);
	GetDlgItem(IDC_STT_STATUS_GROUP_D)->SetFont(&mFont[4]);
	GetDlgItem(IDC_STT_STATUS_GROUP_E)->SetFont(&mFont[4]);
	GetDlgItem(IDC_STT_STATUS_GROUP_F)->SetFont(&mFont[4]);


	mFont[5].CreateFont(26, 11, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("Arial"));
	GetDlgItem(IDC_BTN_START)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_HOLD)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_STOP)->SetFont(&mFont[5]);
	GetDlgItem(IDC_BTN_FUSING)->SetFont(&mFont[5]);

	mFont[6].CreateFont(24, 9, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("Arial"));
	GetDlgItem(IDC_STT_ACTIVEGROUP_MODELGROUP)->SetFont(&mFont[6]);
	GetDlgItem(IDC_STT_ACTIVEGROUP_MODELNAME)->SetFont(&mFont[6]);
	GetDlgItem(IDC_STT_ACTIVEGROUP_PTNGROUP)->SetFont(&mFont[6]);
	GetDlgItem(IDC_STT_ACTIVEGROUP_INTERVAL)->SetFont(&mFont[6]);
	GetDlgItem(IDC_CBO_ACTGROUP_MODELGROUP_LIST)->SetFont(&mFont[6]);
	GetDlgItem(IDC_CBO_ACTGROUP_MODEL_SELECT)->SetFont(&mFont[6]);
	GetDlgItem(IDC_CBO_ACTGROUP_PTN_GROUP_LIST)->SetFont(&mFont[6]);
	GetDlgItem(IDC_EDT_ACTGROUP_INTERVAL)->SetFont(&mFont[6]);
	GetDlgItem(IDC_STT_SENSING_DIS_TIT)->SetFont(&mFont[6]);
	GetDlgItem(IDC_STT_CHANNEL_SET_TIT)->SetFont(&mFont[6]);
	GetDlgItem(IDC_STT_TEMP_DIS)->SetFont(&mFont[6]);
	GetDlgItem(IDC_STT_GROUP_CTRL_BD_TIT)->SetFont(&mFont[6]);
	GetDlgItem(IDC_STT_TOWERLAMP_TIT)->SetFont(&mFont[6]);

	mFont[7].CreateFont(21, 8, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("Arial"));
	GetDlgItem(IDC_STT_SET_AGING_TIME)->SetFont(&mFont[7]);
	GetDlgItem(IDC_STT_SET_AGING_TIME_VALUE)->SetFont(&mFont[7]);
	GetDlgItem(IDC_STT_REMAINING_TIME)->SetFont(&mFont[7]);
	GetDlgItem(IDC_STT_REMAINING_TIME_VALUE)->SetFont(&mFont[7]);
	GetDlgItem(IDC_STT_ELAPSEDTIME)->SetFont(&mFont[7]);
	GetDlgItem(IDC_STT_ELAPSEDTIME_VALUE)->SetFont(&mFont[7]);
	GetDlgItem(IDC_STT_TEMPER_SENSOR_TIT)->SetFont(&mFont[7]);
	GetDlgItem(IDC_STT_TEMPER_SENSOR_STATUS)->SetFont(&mFont[7]);
	GetDlgItem(IDC_STT_GRPBD_STATUS_TIT)->SetFont(&mFont[7]);
	GetDlgItem(IDC_STT_GROUP_CTRL_BD_STATUS)->SetFont(&mFont[7]);
	GetDlgItem(IDC_STT_TOWERLAMP_STATUS_TIT)->SetFont(&mFont[7]);
	GetDlgItem(IDC_STT_TOWERLAMP_STATUS)->SetFont(&mFont[7]);
	GetDlgItem(IDC_BTN_SENSOR_VIEW)->SetFont(&mFont[7]);

	mFont[8].CreateFont(19, 7, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("Arial"));
	for (int i = 0; i < 12; i++) {
		m_pSttTemperCh[i]->SetFont(&mFont[8]);
		m_pSttTemperValue[i]->SetFont(&mFont[8]);
	}

	mFont[9].CreateFont(24, 8, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("Arial"));
	m_btnUserId.SetFont(&mFont[9]);
	m_btnModelinfo.SetFont(&mFont[9]);
	m_btnPtnInfo.SetFont(&mFont[9]);
	m_btnBmpInfo.SetFont(&mFont[9]);
	m_btnAutoFw.SetFont(&mFont[9]);
	m_btnSystemInfo.SetFont(&mFont[9]);
	GetDlgItem(IDC_STT_DISPLAY_TEMP_ERROR)->SetFont(&mFont[9]);

	mFont[10].CreateFont(17, 6, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("Arial"));
	for (int i = 0; i < MAX_CHANNEL; i++) {
		m_pSttMeasInfoVolts[i]->SetFont(&mFont[10]);
		m_pSttMeasInfoAmp[i]->SetFont(&mFont[10]);
	}
	GetDlgItem(IDC_BTN_MEASURE_VCC)->SetFont(&mFont[10]);
	GetDlgItem(IDC_BTN_MEASURE_VDD)->SetFont(&mFont[10]);
	GetDlgItem(IDC_BTN_MEASURE_VBL)->SetFont(&mFont[10]);
	GetDlgItem(IDC_BTN_ALL_ON)->SetFont(&mFont[10]);
	GetDlgItem(IDC_BTN_ALL_OFF)->SetFont(&mFont[10]);
	GetDlgItem(IDC_BTN_OP_CH_SAVE)->SetFont(&mFont[10]);

	GetDlgItem(IDC_STT_M_CH_01)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_M_CH_02)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_M_CH_03)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_M_CH_04)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_M_CH_05)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_M_CH_06)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_M_CH_07)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_M_CH_08)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_M_CH_09)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_M_CH_10)->SetFont(&mFont[10]);

	GetDlgItem(IDC_STT_SENSING_CH_01)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_02)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_03)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_04)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_05)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_06)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_07)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_08)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_09)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_10)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_11)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_12)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_13)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_14)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_15)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_16)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_17)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_18)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_19)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_20)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_21)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_22)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_23)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_24)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_25)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_26)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_27)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_28)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_29)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_30)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_31)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_32)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_33)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_34)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_35)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_36)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_37)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_38)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_39)->SetFont(&mFont[10]);
	GetDlgItem(IDC_STT_SENSING_CH_40)->SetFont(&mFont[10]);
}

void CCNS_AgingChamberDlg::Lf_initColorBrush() {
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
	mBrush[COLOR_IDX_PASTEL_PINK].CreateSolidBrush(COLOR_PASTEL_PINK);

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

void CCNS_AgingChamberDlg::Lf_initValue() {
	int i = 0;

	m_bSendFUSING = FALSE;
	m_bSendSTART = FALSE;
	m_bSendTEST = FALSE;
	m_bSendHOLD = FALSE;
	m_bSendEND = FALSE;
	m_bTempLowStartFlag = FALSE;
	m_nMeasureCnt = 0xFF;
	m_nTempCnt = 0xFF;
	m_nGrpBdCnt = 0xFF;
	m_selectDispMode = DISPLAY_VCC;
	m_nSTickSensingLog = ::GetTickCount64();
	m_nETickSensingLog = ::GetTickCount64();

	for (i = 0; i < MAX_GROUP; i++) {
		m_pSttGroupSta[i] = NULL;
		m_pBtnGroupSel[i] = NULL;
		m_bOnOffFlag[i] = FALSE;
		m_bPreviousFlag[i] = FALSE;
	}

	for (i = 0; i < MAX_CHANNEL; i++) {
		m_pSttMeasInfoAmp[i] = NULL;
		m_pSttMeasInfoAmp[i] = NULL;
	}
}

void CCNS_AgingChamberDlg::Lf_initButtonIcon() {
	int ch = 0;
	CBitmap m_Bit;

	m_btnUserId.LoadBitmaps(IDB_BIT_BTN_USERID_N, IDB_BIT_BTN_USERID_F, IDB_BIT_BTN_USERID_N, IDB_BIT_BTN_USERID_F);
	m_btnUserId.SizeToContent();

	m_btnModelinfo.LoadBitmaps(IDB_BIT_BTN_MODEL_N, IDB_BIT_BTN_MODEL_F, IDB_BIT_BTN_MODEL_N, IDB_BIT_BTN_MODEL_F);
	m_btnModelinfo.SizeToContent();

	m_btnPtnInfo.LoadBitmaps(IDB_BIT_BTN_PTN_N, IDB_BIT_BTN_PTN_F, IDB_BIT_BTN_PTN_N, IDB_BIT_BTN_PTN_F);
	m_btnPtnInfo.SizeToContent();

	m_btnBmpInfo.LoadBitmaps(IDB_BIT_BTN_BMP_N, IDB_BIT_BTN_BMP_F, IDB_BIT_BTN_BMP_N, IDB_BIT_BTN_BMP_F);
	m_btnBmpInfo.SizeToContent();

	m_btnAutoFw.LoadBitmaps(IDB_BIT_BTN_FIRMWARE_N, IDB_BIT_BTN_FIRMWARE_F, IDB_BIT_BTN_FIRMWARE_N, IDB_BIT_BTN_FIRMWARE_F);
	m_btnAutoFw.SizeToContent();

	m_btnSystemInfo.LoadBitmaps(IDB_BIT_BTN_SYSTEM_N, IDB_BIT_BTN_SYSTEM_F, IDB_BIT_BTN_SYSTEM_N, IDB_BIT_BTN_SYSTEM_F);
	m_btnSystemInfo.SizeToContent();

	m_btnErrorView.LoadBitmaps(IDB_BIT_BTN_ERROR_VIEW_N, IDB_BIT_BTN_ERROR_VIEW_F, IDB_BIT_BTN_ERROR_VIEW_N, IDB_BIT_BTN_ERROR_VIEW_F);
	m_btnErrorView.SizeToContent();

	m_btnExit.LoadBitmaps(IDB_BIT_BTN_EXIT_N, IDB_BIT_BTN_EXIT_F, IDB_BIT_BTN_EXIT_N, IDB_BIT_BTN_EXIT_F);
	m_btnExit.SizeToContent();

	m_btnAlarmOff.LoadBitmaps(IDB_BIT_BTN_ALARM_OFF_N, IDB_BIT_BTN_ALARM_OFF_F, IDB_BIT_BTN_ALARM_OFF_N, IDB_BIT_BTN_ALARM_OFF_F);
	m_btnAlarmOff.SizeToContent();

	for (ch = 0; ch < MAX_CHANNEL; ch++) {
		m_pBtnOpChSet[ch]->SetIcon(AfxGetApp()->LoadIcon(IDI_ICON_ENABLE));
	}
}

void CCNS_AgingChamberDlg::Lf_setOpeChannelOnOff(int ch) {
	CString stitle, skey;
	int grp = m_pApp->m_actGroup;

	if (lpWorkInfo->m_bAgingOpeChInfo[grp][ch] == CH_ENABLE) {
		lpWorkInfo->m_bAgingOpeChInfo[grp][ch] = CH_DISABLE;
		m_pBtnOpChSet[ch]->SetIcon(AfxGetApp()->LoadIcon(IDI_ICON_DISABLE));
		m_pApp->m_pCommand->Gf_setChannelEnableDisable(grp, ch, CH_DISABLE);//프로토콜상 1이면 disable 0이면 enable이다.
//		m_pApp->m_pCommand->Gf_setPowerSequenceChannel(grp, ch, FALSE, NACK);
	} else {
		lpWorkInfo->m_bAgingOpeChInfo[grp][ch] = CH_ENABLE;
		m_pBtnOpChSet[ch]->SetIcon(AfxGetApp()->LoadIcon(IDI_ICON_ENABLE));
		m_pApp->m_pCommand->Gf_setChannelEnableDisable(grp, ch, CH_ENABLE);//프로토콜상 1이면 disable 0이면 enable이다.
//		m_pApp->m_pCommand->Gf_setPowerSequenceChannel(grp, ch, TRUE, NACK);
	}

	stitle.Format(_T("OPE_CH_INFO (GROUP-%c)"), 'A' + grp);
	skey.Format(_T("CH%d"), ch + 1);
	Write_SysIniFile(stitle, skey, lpWorkInfo->m_bAgingOpeChInfo[grp][ch]);
}

void CCNS_AgingChamberDlg::Lf_setOperationChannelOnOff(int ch, BOOL onoff) {
	CString stitle, skey;
	int grp = m_pApp->m_actGroup;

	if (onoff == ON) {
		lpWorkInfo->m_bAgingOpeChInfo[grp][ch] = CH_ENABLE;
		m_pBtnOpChSet[ch]->SetIcon(AfxGetApp()->LoadIcon(IDI_ICON_ENABLE));
		m_pApp->m_pCommand->Gf_setChannelEnableDisable(grp, ch, CH_ENABLE);
	} else {
		lpWorkInfo->m_bAgingOpeChInfo[m_pApp->m_actGroup][ch] = CH_DISABLE;
		m_pBtnOpChSet[ch]->SetIcon(AfxGetApp()->LoadIcon(IDI_ICON_DISABLE));
		m_pApp->m_pCommand->Gf_setChannelEnableDisable(grp, ch, CH_DISABLE);
	}

	stitle.Format(_T("OPE_CH_INFO (GROUP-%c)"), 'A' + grp);
	skey.Format(_T("CH%d"), ch + 1);
	Write_SysIniFile(stitle, skey, lpWorkInfo->m_bAgingOpeChInfo[grp][ch]);
}

void CCNS_AgingChamberDlg::Lf_loadModelGroupList(int group, CString selModelGroup) {
	CString szPath = _T("");
	CString files;
	CString groupName;
	CString selGroup;

	m_cboActGrModelGroupList.GetWindowText(selGroup);
	m_cboActGrModelGroupList.ResetContent();

	files.Format(_T(".\\Model\\*.*"));
	CFileFind ffinder;
	BOOL bWorking = ffinder.FindFile(files);
	while (bWorking) {
		bWorking = ffinder.FindNextFile();
		if (ffinder.IsDirectory()) {
			if (ffinder.GetFileName() == _T(".") || ffinder.GetFileName() == _T("..")) continue;

			groupName.Format(_T("%s"), ffinder.GetFileName());
			groupName.MakeUpper();
			m_cboActGrModelGroupList.AddString(groupName);
		}
	}

	for (int i = 0; i < m_cboActGrModelGroupList.GetCount(); i++) {
		m_cboActGrModelGroupList.GetLBText(i, groupName);
		if (groupName == lpSystemInfo->m_sLastModelGroup[m_pApp->m_actGroup]) {
			m_cboActGrModelGroupList.SetCurSel(i);
			break;
		}
	}
}

void CCNS_AgingChamberDlg::Lf_loadCmbPtnGroupList(int group, CString selPatternGroup) {
	CString compStr;
	CString strfilename;
	CString strfilepath;
	WIN32_FIND_DATA wfd;
	HANDLE hSearch;

	strfilepath.Format(_T("%s\\*.ptg"), PATH_PATTERN_GROUP);
	hSearch = FindFirstFile(strfilepath, &wfd);

	m_cboActGrPtnGroupSelList.ResetContent();

	// 20-12-22 시나리오 추가 MAX_SCENARIO 수만큼 목록 생성
	for (int i = 0; i < MAX_SCENARIO; i++) {
		/*CString sceNm;
		sceNm.Format(_T("SCENARIO_MODE_%d"), i + 1);*/

		m_cboActGrPtnGroupSelList.AddString(lpModelInfo->m_sSceName[i]);
	}

	m_cboActGrPtnGroupSelList.AddString(_T("SSA(10MS)"));
	m_cboActGrPtnGroupSelList.AddString(_T("SSA(30MS)"));
	if (hSearch != INVALID_HANDLE_VALUE) {
		if (wfd.dwFileAttributes != FILE_ATTRIBUTE_DIRECTORY) {
			strfilename.Format(_T("%s"), wfd.cFileName);
			strfilename = strfilename.Mid(0, strfilename.GetLength() - 4);
			compStr = strfilename;
			compStr.MakeUpper();
			if (compStr != _T("SSA")) {
				m_cboActGrPtnGroupSelList.AddString(strfilename);
			}
		}
		while (FindNextFile(hSearch, &wfd)) {
			if (wfd.dwFileAttributes != FILE_ATTRIBUTE_DIRECTORY) {
				strfilename.Format(_T("%s"), wfd.cFileName);
				strfilename = strfilename.Mid(0, strfilename.GetLength() - 4);
				compStr = strfilename;
				compStr.MakeUpper();
				if (compStr != _T("SSA")) {
					m_cboActGrPtnGroupSelList.AddString(strfilename);
				}
			}
		}
		FindClose(hSearch);
	}

	for (int i = 0; i < m_cboActGrPtnGroupSelList.GetCount(); i++) {
		m_cboActGrPtnGroupSelList.GetLBText(i, strfilename);
		if (strfilename == selPatternGroup) {
			m_cboActGrPtnGroupSelList.SetCurSel(i);
			break;
		}
	}

	// 패턴 리스트 선택된 것이 없으면 첫번째 항목 선택
	if (m_cboActGrPtnGroupSelList.GetCount() > 0 && m_cboActGrPtnGroupSelList.GetCurSel() == -1) {
		m_cboActGrPtnGroupSelList.SetCurSel(0);
	}
}

void CCNS_AgingChamberDlg::Lf_loadCmbModelList(int group, CString selModelGroup, CString selModelName) {
	CString strfilename;
	CString strfilepath;
	WIN32_FIND_DATA wfd;
	HANDLE hSearch;

	strfilepath.Format(_T(".\\Model\\%s\\*.mod"), selModelGroup);
	hSearch = FindFirstFile(strfilepath, &wfd);

	m_cboActGrModelSelList.ResetContent();
	if (hSearch != INVALID_HANDLE_VALUE) {
		if (wfd.dwFileAttributes != FILE_ATTRIBUTE_DIRECTORY) {
			strfilename.Format(_T("%s"), wfd.cFileName);
			strfilename = strfilename.Mid(0, strfilename.GetLength() - 4);
			strfilename.MakeUpper();
			m_cboActGrModelSelList.AddString(strfilename);
		}
		while (FindNextFile(hSearch, &wfd)) {
			if (wfd.dwFileAttributes != FILE_ATTRIBUTE_DIRECTORY) {
				strfilename.Format(_T("%s"), wfd.cFileName);
				strfilename = strfilename.Mid(0, strfilename.GetLength() - 4);
				strfilename.MakeUpper();
				m_cboActGrModelSelList.AddString(strfilename);
			}
		}
		FindClose(hSearch);
	}

	m_cboActGrModelSelList.SetCurSel(0);
	for (int i = 0; i < m_cboActGrModelSelList.GetCount(); i++) {
		m_cboActGrModelSelList.GetLBText(i, strfilename);
		//TRACE("file: %S, model: %S \r\n", strfilename, selModelName);
		if (strfilename == selModelName) {
			m_cboActGrModelSelList.SetCurSel(i);
			break;
		}
	}
}

void CCNS_AgingChamberDlg::Lf_updateGroupInfo(int group) {
	Lf_setActiveModelInfoLoad(group);
	//imsi	Lf_setActiveGroupButton(group);
	Lf_setActiveStaticInfo(group);

	Lf_updateEthConnectInfo();
	Lf_updatePowerValue();

	// Model Group 정보를 Load한다.
	Lf_loadModelGroupList(group, lpSystemInfo->m_sLastModelGroup[group]);

	// Model List 정보를 Load한다.
	Lf_loadCmbModelList(group, lpSystemInfo->m_sLastModelGroup[group], lpSystemInfo->m_sLastModelName[group]);

	// Pattern Group List 정보를 Load한다.
	Lf_loadCmbPtnGroupList(group, lpSystemInfo->m_sLastPatternGroup[group]);

	Lf_loadOpeChannelSet(group);
	Lf_updateOpeChInfo(group);

	// Pattern Scan(Interval) 시간을 Update한다.
	CString skey, sdata;
	skey.Format(_T("LAST_PATTERNSCAN_%c"), (group + 'A'));
	Read_SysIniFile(_T("SYSTEM"), skey, &sdata);
	if (sdata.GetLength() == 0)	lpSystemInfo->m_sLastPatternScan[group] = _T("1");
	else						lpSystemInfo->m_sLastPatternScan[group] = sdata;
	m_edtActGrPtnScan.SetWindowText(lpSystemInfo->m_sLastPatternScan[group]);
}

HBRUSH CCNS_AgingChamberDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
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
	case CTLCOLOR_STATIC:
		if (pWnd->GetDlgCtrlID() == IDC_STT_GROUP_CTRL_BD_STATUS) {
			if (lpWorkInfo->m_nGrpEthConnect[m_pApp->m_actGroup] != FALSE) {
				pDC->SetBkColor(COLOR_WHITE);
				pDC->SetTextColor(COLOR_BLACK);
				return mBrush[COLOR_IDX_WHITE];
			} else {
				pDC->SetBkColor(COLOR_DANGER);
				pDC->SetTextColor(COLOR_WHITE);
				return mBrush[COLOR_IDX_DANGER];
			}
		}

		if ((pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_01) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_02)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_03) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_04)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_05) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_06)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_07) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_08)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_09) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_10)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_11) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_12)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_13) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_14)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_15) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_16)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_17) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_18)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_19) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_20)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_21) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_22)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_23) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_24)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_25) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_26)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_27) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_28)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_29) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_30)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_31) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_32)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_33) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_34)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_35) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_36)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_37) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_38)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_39) || (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_CH_40)) {
			pDC->SetBkColor(COLOR_GRAY192);//COLOR_PASTEL_PINK
			pDC->SetTextColor(COLOR_BLACK);
			return mBrush[COLOR_IDX_GRAY192];//COLOR_IDX_PASTEL_PINK
		}

		if ((pWnd->GetDlgCtrlID() == IDC_STT_M_CH_01) || (pWnd->GetDlgCtrlID() == IDC_STT_M_CH_02)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_M_CH_03) || (pWnd->GetDlgCtrlID() == IDC_STT_M_CH_04)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_M_CH_05) || (pWnd->GetDlgCtrlID() == IDC_STT_M_CH_06)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_M_CH_07) || (pWnd->GetDlgCtrlID() == IDC_STT_M_CH_08)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_M_CH_09) || (pWnd->GetDlgCtrlID() == IDC_STT_M_CH_10)) {
			pDC->SetBkColor(COLOR_WHITE);
			pDC->SetTextColor(COLOR_BLACK);
			return mBrush[COLOR_IDX_WHITE];
		}

		if (pWnd->GetDlgCtrlID() == IDC_STT_TEMPER_SENSOR_STATUS) {
			if (lpWorkInfo->m_bRs232Open == TRUE) {
				pDC->SetBkColor(COLOR_WHITE);
				pDC->SetTextColor(COLOR_BLACK);
				return mBrush[COLOR_IDX_WHITE];
			} else {
				pDC->SetBkColor(COLOR_DANGER);
				pDC->SetTextColor(COLOR_WHITE);
				return mBrush[COLOR_IDX_DANGER];
			}
		}

		if (pWnd->GetDlgCtrlID() == IDC_STT_TOWERLAMP_STATUS) {
			if (lpWorkInfo->m_nTLampConnect == TRUE) {
				pDC->SetBkColor(COLOR_WHITE);
				pDC->SetTextColor(COLOR_BLACK);
				return mBrush[COLOR_IDX_WHITE];
			} else {
				pDC->SetBkColor(COLOR_DANGER);
				pDC->SetTextColor(COLOR_WHITE);
				return mBrush[COLOR_IDX_DANGER];
			}
		}

		if ((pWnd->GetDlgCtrlID() == IDC_STT_SET_AGING_TIME) || (pWnd->GetDlgCtrlID() == IDC_STT_REMAINING_TIME) || (pWnd->GetDlgCtrlID() == IDC_STT_ELAPSEDTIME)) {
			pDC->SetBkColor(COLOR_PRIMARY_LIGHT);
			pDC->SetTextColor(COLOR_WHITE);
			return mBrush[COLOR_IDX_PRIMARY_LIGHT];
		}

		if ((pWnd->GetDlgCtrlID() == IDC_STT_TEMPER_SENSOR_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_TIT_CH1) || (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_TIT_CH2) || (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_TIT_CH3)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_TIT_CH4) || (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_TIT_CH5) || (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_TIT_CH6)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_TIT_CH7) || (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_TIT_CH8) || (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_TIT_CH9)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_TIT_CH10) || (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_TIT_CH11) || (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_TIT_CH12)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_GRPBD_STATUS_TIT) || (pWnd->GetDlgCtrlID() == IDC_STT_TOWERLAMP_STATUS_TIT)) {
			pDC->SetBkColor(COLOR_GRAY224);
			pDC->SetTextColor(COLOR_BLACK);
			return mBrush[COLOR_IDX_GRAY224];
		}

		if ((pWnd->GetDlgCtrlID() == IDC_STT_SET_AGING_TIME_VALUE) || (pWnd->GetDlgCtrlID() == IDC_STT_REMAINING_TIME_VALUE) || (pWnd->GetDlgCtrlID() == IDC_STT_ELAPSEDTIME_VALUE)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_CH1) || (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_CH2) || (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_CH3)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_CH4) || (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_CH5) || (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_CH6)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_CH7) || (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_CH8) || (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_CH9)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_CH10) || (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_CH11) || (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_CH12)
			|| (pWnd->GetDlgCtrlID() == IDC_PIC_TITLE_SYSTEM_INFO)) {
			pDC->SetBkColor(COLOR_WHITE);
			pDC->SetTextColor(COLOR_BLACK);
			return mBrush[COLOR_IDX_WHITE];
		}

		if (pWnd->GetDlgCtrlID() == IDC_STT_DISPLAY_TEMP_ERROR) {
			if ((lpWorkInfo->m_nTempAlarmHighStatus == TRUE) || (lpWorkInfo->m_nTempAlarmLowStatus == TRUE))//error상태
			{
				pDC->SetBkColor(COLOR_DANGER);
				pDC->SetTextColor(COLOR_WHITE);
				return mBrush[COLOR_IDX_DANGER];
			} else {
				pDC->SetBkColor(COLOR_WHITE);
				pDC->SetTextColor(COLOR_BLACK);
				return mBrush[COLOR_IDX_WHITE];
			}
		}

		if ((pWnd->GetDlgCtrlID() == IDC_STT_STATUS_GROUP_A)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_STATUS_GROUP_B)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_STATUS_GROUP_C)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_STATUS_GROUP_D)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_STATUS_GROUP_E)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_STATUS_GROUP_F)
			) {
			pDC->SetBkColor(COLOR_PRIMARY_LIGHT);
			pDC->SetTextColor(COLOR_BLACK);
			return mBrush[COLOR_IDX_PRIMARY_LIGHT];
		}

		if ((pWnd->GetDlgCtrlID() == IDC_STT_ACTIVEGROUP_MODELGROUP)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_ACTIVEGROUP_MODELNAME)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_ACTIVEGROUP_PTNGROUP)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_ACTIVEGROUP_INTERVAL)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_SENSING_DIS_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_CHANNEL_SET_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_TEMP_DIS)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_GROUP_CTRL_BD_TIT)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_TOWERLAMP_TIT)) {
			pDC->SetBkColor(COLOR_INFO);
			pDC->SetTextColor(COLOR_WHITE);
			return mBrush[COLOR_IDX_INFO];
		}

		if ((pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH01)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH02)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH03)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH04)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH05)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH06)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH07)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH08)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH09)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH10)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH11)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH12)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH13)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH14)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH15)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH16)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH17)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH18)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH19)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH20)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH21)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH22)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH23)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH24)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH25)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH26)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH27)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH28)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH29)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH30)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH31)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH32)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH33)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH34)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH35)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH36)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH37)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH38)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH39)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_VOLT_CH40)) {
			for (int id = 0; id < MAX_CHANNEL; id++) {
				if (pWnd->GetDlgCtrlID() == m_nSttDlgCtrlVoltID[id]) {
					if (GetDlgItem(m_nSttDlgCtrlVoltID[id])->IsWindowEnabled() == FALSE)	break;

					if (lpWorkInfo->m_nChErrResult[m_pApp->m_actGroup][id] != LIMIT_NONE) {
						pDC->SetBkColor(COLOR_DANGER);
						pDC->SetTextColor(COLOR_WHITE);
						return mBrush[COLOR_IDX_DANGER];
					}
					/*todo:cable open display color*/
					/*else if(lpWorkInfo->m_nChErrResult[m_pApp->m_actGroup][id] != CABLE_OPEN)
					{
						pDC->SetBkColor(COLOR_PRIMARY);
						pDC->SetTextColor(COLOR_WHITE);
						return mBrush[COLOR_IDX_PRIMARY];
					}*/
					break;
				}
			}

			pDC->SetBkColor(COLOR_BLACK);
			pDC->SetTextColor(COLOR_INFO);
			return mBrush[COLOR_IDX_BLACK];
		}

		if ((pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH01)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH02)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH03)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH04)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH05)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH06)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH07)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH08)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH09)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH10)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH11)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH12)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH13)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH14)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH15)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH16)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH17)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH18)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH19)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH20)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH21)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH22)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH23)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH24)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH25)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH26)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH27)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH28)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH29)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH30)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH31)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH32)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH33)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH34)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH35)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH36)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH37)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH38)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH39)
			|| (pWnd->GetDlgCtrlID() == IDC_STT_MEASURE_AMP_CH40)) {
			for (int id = 0; id < MAX_CHANNEL; id++) {
				if (pWnd->GetDlgCtrlID() == m_nSttDlgCtrlAmpereID[id]) {
					if (GetDlgItem(m_nSttDlgCtrlAmpereID[id])->IsWindowEnabled() == FALSE)	break;

					if (lpWorkInfo->m_nChErrResult[m_pApp->m_actGroup][id] != LIMIT_NONE) {
						pDC->SetBkColor(COLOR_DANGER);
						pDC->SetTextColor(COLOR_WHITE);
						return mBrush[COLOR_IDX_DANGER];
					}
					/*todo:cable open display color*/
					/*else if(lpWorkInfo->m_nChErrResult[m_pApp->m_actGroup][id] != CABLE_OPEN)
					{
						pDC->SetBkColor(COLOR_PRIMARY);
						pDC->SetTextColor(COLOR_WHITE);
						return mBrush[COLOR_IDX_PRIMARY];
					}*/
					break;
				}
			}
			pDC->SetBkColor(COLOR_BLACK);
			pDC->SetTextColor(COLOR_WARNING);//COLOR_N_BLUE
			return mBrush[COLOR_IDX_BLACK];
		}

		if (pWnd->GetDlgCtrlID() == IDC_STT_ACTIVEGROUP_CHANNEL) {
			pDC->SetBkColor(COLOR_BLACK);
			pDC->SetTextColor(COLOR_WHITE);
			return mBrush[COLOR_IDX_BLACK];
		}
		if ((pWnd->GetDlgCtrlID() == IDC_STT_ACTIVEGROUP_STATUS) || (pWnd->GetDlgCtrlID() == IDC_STT_WORKING_RATE_TIT) || (pWnd->GetDlgCtrlID() == IDC_STT_OPERATION_TIT)) {
			pDC->SetBkColor(COLOR_GRAY128);
			pDC->SetTextColor(COLOR_WARNING);
			return mBrush[COLOR_IDX_GRAY128];
		}

		if ((pWnd->GetDlgCtrlID() == IDC_STT_ACTIVEGROUP_MODEL_NAME) || (pWnd->GetDlgCtrlID() == IDC_STT_MA_WORKRATIO_VAL)) {
			/*pDC->SetBkColor(COLOR_PRIMARY_LIGHT);
			pDC->SetTextColor(COLOR_WHITE);
			return mBrush[COLOR_IDX_PRIMARY_LIGHT];*/

			pDC->SetBkColor(COLOR_BG);
			pDC->SetTextColor(COLOR_BLACK);
			return mBrush[COLOR_IDX_BG];
		}
		break;
	}
	return hbr;
}

void CCNS_AgingChamberDlg::OnBnClickedBtnUserId() {

	if (m_pApp->m_bUserIdMaster == FALSE) {
		AfxMessageBox(_T("Can not open System Menu. Please log in with the Master ID."), MB_ICONERROR);
		return;
	}

	CUserId userDlg;
	userDlg.DoModal();
}

void CCNS_AgingChamberDlg::OnBnClickedBtnModelInfo() {

	// 	CPassword pass_dlg;
	// 	if(pass_dlg.DoModal()==IDOK)
	// 	if((m_pApp->m_bUserIdMaster == FALSE)&&(m_pApp->m_bUserIdTs == FALSE))
	// 	{
	// 		AfxMessageBox(_T("Can not open Model Information. Please log in with the Master ID."), MB_ICONERROR);
	// 		return;
	// 	}

	{
		CModelBase modelDlg;
		modelDlg.DoModal();

		CString groupName, modelName;

		groupName = lpSystemInfo->m_sLastModelGroup[m_pApp->m_actGroup];
		modelName = lpSystemInfo->m_sLastModelName[m_pApp->m_actGroup];

		// Model Information 정보를 다시 Load한다.
		m_pApp->Gf_loadModelInfo(groupName, modelName);

		// Model정보에 설정된 Aging Time 정보를 Update한다.
		Lf_setModelAgingTimeText();

		/*// 현재 선택된 모델Group을 가져온다.
		if(m_cboActGrModelGroupList.GetCount() != 0)
		{
			m_cboActGrModelGroupList.GetLBText(m_cboActGrModelGroupList.GetCurSel(), groupName);
		}*/
		// Model Group 정보를 다시 Load한다.
		Lf_loadModelGroupList(m_pApp->m_actGroup, groupName);

		/*// 현재 선택된 모델이름을 가져온다.
		if(m_cboActGrModelSelList.GetCount() != 0)
		{
			m_cboActGrModelSelList.GetLBText(m_cboActGrModelSelList.GetCurSel(), modelName);
		}*/
		// Model List 정보를 다시 Load한다.
		Lf_loadCmbModelList(m_pApp->m_actGroup, groupName, modelName);
		// Pattern List 정보 다시 Load
		OnCbnSelchangeCboActgroupModelSelect();
	}
}

void CCNS_AgingChamberDlg::OnBnClickedBtnPatternInfo() {

	if (m_pApp->m_bUserIdMaster == FALSE) {
		AfxMessageBox(_T("Can not open System Menu. Please log in with the Master ID."), MB_ICONERROR);
		return;
	}

	KillTimer(1);
	CPatternInfo ptnDlg;
	ptnDlg.DoModal();

	// 현재 선택된 모델이름을 가져온다.
	CString sPtnGroup;
	m_cboActGrPtnGroupSelList.GetLBText(m_cboActGrPtnGroupSelList.GetCurSel(), sPtnGroup);
	Lf_loadCmbPtnGroupList(m_pApp->m_actGroup, sPtnGroup);

	SetTimer(1, TIM1_INTERVAL, NULL);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnBmpInfo() {

	if (m_pApp->m_bUserIdMaster == FALSE) {
		AfxMessageBox(_T("Can not open System Menu. Please log in with the Master ID."), MB_ICONERROR);
		return;
	}

	for (int group = 0; group < MAX_GROUP; group++) {
		if ((lpWorkInfo->m_nGroupStatus[group] != AGING_READY) && (lpWorkInfo->m_nGroupStatus[group] != AGING_STOP)) {
			CMessageError err_dlg;
			err_dlg.m_strEMessage.Format(_T("'GROUP-%c' is not IDLE mode. Please stop Aging !!"), group + 'A');
			err_dlg.DoModal();
			return;
		}
	}

	KillTimer(1);

	CBmpInfo bmpDlg;
	bmpDlg.DoModal();

	SetTimer(1, TIM1_INTERVAL, NULL);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnAutoFw() {

	if ((m_pApp->m_bUserIdMaster == FALSE) && (m_pApp->m_bUserIdTs == FALSE)) {
		AfxMessageBox(_T("Can not open Firmware Menu. Please log in with the Master ID."), MB_ICONERROR);
		return;
	}

	if (m_pApp->m_bUserIdTs == TRUE) {
		m_pApp->Gf_writeMLog(_T("Firmware Dialog Open"), _T("Admin"));
	} else {
		for (int group = 0; group < MAX_GROUP; group++) {
			if ((lpWorkInfo->m_nGroupStatus[group] != AGING_READY) && (lpWorkInfo->m_nGroupStatus[group] != AGING_STOP)) {
				CMessageError err_dlg;
				err_dlg.m_strEMessage.Format(_T("'GROUP-%c' is not IDLE mode. Please stop Aging !!"), group + 'A');
				err_dlg.DoModal();
				return;
			}
		}
	}


	KillTimer(1);

	CAutoFirmware autoFw;
	autoFw.DoModal();

	SetTimer(1, TIM1_INTERVAL, NULL);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnSystem() {

	// 	if(m_pApp->m_bUserIdMaster == FALSE)	
	// 	{
	// 		AfxMessageBox(_T("Can not open System Menu. Please log in with the Master ID."), MB_ICONERROR);
	// 		return;
	// 	}

	CSystem sysDlg;
	sysDlg.DoModal();
}

void CCNS_AgingChamberDlg::OnBnClickedBtnExit() {
	m_pApp->Gf_writeMLog(_T("[Exit Program]"), _T("Button Click"));

	CMessageQuestion msg_dlg;
	msg_dlg.m_strQMessage = _T("Do you want Program Exit ?");
	msg_dlg.m_strLButton = _T("YES");
	msg_dlg.m_strRButton = _T("NO");

	if (msg_dlg.DoModal() == IDOK) {
		KillTimer(1);
		KillTimer(9);
		KillTimer(10);

		m_pApp->m_bProcExit = TRUE;
		m_pApp->Gf_writeMLog(_T("[Exit Program]"), _T("Aging Stop - ALL Channel"));
		m_pApp->Gf_writeMLog(_T("[Exit Program]"), _T("Power Off - ALL Channel"));
		lpModelInfo->m_OddPwrOffDelay = 0;
		for (int grp = GROUP_A; grp < MAX_GROUP; grp++) {
			m_pApp->m_pCommand->Gf_setAgingSTOP(grp);
			m_pApp->m_pCommand->Gf_setPowerSequence(grp, OFF, LCM_ALL);
			m_pApp->Gf_writeWorkingRatio(grp, WORK_RATIO_END);
		}

		m_pApp->m_pUDPSocket->CloseSocket(); //이거 잘놔두자 

		CDialog::OnOK();
	}
}

void CCNS_AgingChamberDlg::Lf_setActiveModelInfoLoad(int group) {
	CString groupName, modelName;

	groupName = lpSystemInfo->m_sLastModelGroup[group];
	modelName = lpSystemInfo->m_sLastModelName[group];
	m_pApp->Gf_loadModelInfo(groupName, modelName);
}

void CCNS_AgingChamberDlg::OnTimer(UINT_PTR nIDEvent) {
	if (nIDEvent == 1) {
		KillTimer(1);

		if (m_bSendSTART == TRUE) {
			m_bSendSTART = FALSE;
			Lf_sendPacketSTART();
		}
		if (m_bSendHOLD == TRUE) {
			m_bSendHOLD = FALSE;
			Lf_sendPacketHOLD();
		}
		if (m_bSendEND == TRUE) {
			m_bSendEND = FALSE;
			Lf_sendPacketEND();
		}
		if (m_bSendFUSING == TRUE) {
			m_bSendFUSING = FALSE;
			Lf_sendPacketFUSING();
		}
		if (m_bSendEMERGENCY == TRUE) {
			m_bSendEMERGENCY = FALSE;
			// Emergency 상황에서는 모든 Group의 Power를 OFF한다.
			for (int grp = GROUP_A; grp < MAX_GROUP; grp++) {
				Lf_sendPacketEND();
			}
		}

		Lf_updateRemainingTime();

		// Power Measure와 Aging Status를 Read한다.
		if (m_nMeasureCnt++ >= 10) {
			// 1초마다 Power Measure와 Status를 Check한다.
			m_nMeasureCnt = 0;

			Lf_updateSocketConnectionInfo();
			Lf_getAgingStatus();
			Lf_getMeasurePowerActiveGroup();
			Lf_updateAgingStatus();
			Lf_updateEthConnectInfo();
			Lf_updateLimitAlarm();
			Lf_updateChannelOnOffInfo();
		}

		if (m_nTempCnt++ >= 10) {
			m_nTempCnt = 0;
			if ((m_bSendSTART == FALSE) && (m_bSendEND == FALSE) && (m_bSendFUSING == FALSE)) {
				if (lpWorkInfo->m_bRs232Open == TRUE) {
					Lf_getTemperature();
					Lf_checkOverTemp();
					Lf_checkLowTemp();
				} else {
					for (int t = 0; t < 12; t++) {
						m_pSttTemperValue[t]->SetWindowText(_T("Ready"));
					}
				}
			}
		}

		// Active Group을 제외한 나머지 Group의 정보를 Read한다.
		if (lpSystemInfo->m_nLogInterval != OFF) {
			m_nETickSensingLog = ::GetTickCount64();

			if ((m_nETickSensingLog - m_nSTickSensingLog) >= static_cast<ULONGLONG>((PWRLOG_INTERVAL * (lpSystemInfo->m_nLogInterval * 5)))) {
				// 5초마다 순차적으로 다른 Group의 정보를 Read한다.
				m_nSTickSensingLog = m_nETickSensingLog;

				Lf_writePowerSensingLog();
			}
		}

		SetTimer(1, TIM1_INTERVAL, NULL);
	}

	if (nIDEvent == 9) {
		// Tower Lamp Status Timer
		KillTimer(9);

		int towerStatus = TOWER_READY;

		for (int gp = 0; gp < MAX_GROUP; gp++) {
			if (lpWorkInfo->m_nGroupStatus[gp] == AGING_ERROR)			towerStatus |= TOWER_ERROR;
			if (lpWorkInfo->m_nGroupStatus[gp] == AGING_RUNNING)		towerStatus |= TOWER_RUNNING;
			if (lpWorkInfo->m_nGroupStatus[gp] == AGING_COMPLETE) {
				towerStatus |= TOWER_COMPLETE;
			}
			if (lpWorkInfo->m_nGroupStatus[gp] == AGING_STOP)			towerStatus |= TOWER_READY;
			if (lpWorkInfo->m_nGroupStatus[gp] == AGING_READY)			towerStatus |= TOWER_READY;
		}

		if (towerStatus != lpWorkInfo->m_nTowerStatus) {
			lpWorkInfo->m_nTowerStatus = towerStatus;

			if (towerStatus & TOWER_ERROR) {
				m_pApp->m_pCommand->Gf_setLampStatus(TOWER_ERROR);
			} else if (towerStatus & TOWER_RUNNING) {
				m_pApp->m_pCommand->Gf_setLampStatus(TOWER_RUNNING);
			} else if (towerStatus & TOWER_COMPLETE) {
				m_pApp->m_pCommand->Gf_setLampStatus(TOWER_COMPLETE);
			} else {
				m_pApp->m_pCommand->Gf_setLampStatus(TOWER_READY);
			}
			delayMs(20);
		}

		SetTimer(9, TLAMP_INTERVAL, NULL);
	}

	if (nIDEvent == 10) {
		for (int gp = 0; gp < MAX_GROUP; gp++) {
			if (lpWorkInfo->m_nGroupStatus[gp] == AGING_RUNNING) {
				m_pApp->Gf_writeWorkingRatio(gp, WORK_RATIO_ING);
			}
			if (lpWorkInfo->m_nGroupStatus[gp] == AGING_COMPLETE) {
				m_pApp->Gf_writeWorkingRatio(gp, WORK_RATIO_END);
			}
		}

		Lf_updateWorkingRatio(m_pApp->m_actGroup);

		//imsi		Lf_updateAgingTimeInfo(m_pApp->m_actGroup);
	}
	CDialog::OnTimer(nIDEvent);
}

void CCNS_AgingChamberDlg::Lf_updateWorkingRatio(int group) {
	__int64 t64_work = 0, t64_st = 0, t64_ed = 0;
	int		workIndex = 0;
	CString filePath, fileName, strKey, strStart, strEnd;

	CTime time = CTime::GetCurrentTime();
	fileName.Format(_T("WorkingRatio_Group%c_%04d%02d%02d.ini"), group + 'A', time.GetYear(), time.GetMonth(), time.GetDay());
	filePath.Format(_T(".\\Logs\\WorkingRatio\\%04d\\%02d\\%s"), time.GetYear(), time.GetMonth(), fileName);

	while (true) {
		strKey.Format(_T("WORK_STA_%03d"), workIndex);
		Read_WorkingRatioFile(filePath, _T("WORKING_RATIO"), strKey, &strStart);
		if (strStart.GetLength() == 0)	break;

		strKey.Format(_T("WORK_END_%03d"), workIndex);
		Read_WorkingRatioFile(filePath, _T("WORKING_RATIO"), strKey, &strEnd);
		if (strEnd.GetLength() == 0)	break;

		t64_st = _ttoi64(strStart);
		t64_ed = _ttoi64(strEnd);

		t64_work = t64_work + t64_ed - t64_st;

		workIndex++;
	}

	CString sdata;
	sdata.Format(_T("%.1f %%"), (float)((t64_work / 86400.0) * 100));	// 86400은 1Day를 초단위로 바꾼것이다. 24시간*60분*60초

	GetDlgItem(IDC_STT_MA_WORKRATIO_VAL)->SetWindowText(sdata);
}

void CCNS_AgingChamberDlg::OnCbnSelchangeCboActgroupModelgroupList() {

	CString groupName;

	GetDlgItem(IDC_CBO_ACTGROUP_MODELGROUP_LIST)->GetWindowText(groupName);

	if (groupName.IsEmpty() == FALSE) {
		// Model List 정보를 Load한다.
		Lf_loadCmbModelList(m_pApp->m_actGroup, groupName, lpSystemInfo->m_sLastModelName[m_pApp->m_actGroup]);

		OnCbnSelchangeCboActgroupModelSelect();
	}
}

void CCNS_AgingChamberDlg::OnBnClickedBtnGroupA() {

	m_pApp->m_actGroup = GROUP_A;

	m_pApp->Gf_writeMLog("[Group Select]", "GROUP-A Select");
	Lf_updateGroupInfo(m_pApp->m_actGroup);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnGroupB() {

	m_pApp->m_actGroup = GROUP_B;

	m_pApp->Gf_writeMLog("[Group Select]", "GROUP-B Select");
	Lf_updateGroupInfo(m_pApp->m_actGroup);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnGroupC() {

	m_pApp->m_actGroup = GROUP_C;

	m_pApp->Gf_writeMLog("[Group Select]", "GROUP-C Select");
	Lf_updateGroupInfo(m_pApp->m_actGroup);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnGroupD() {

	m_pApp->m_actGroup = GROUP_D;

	m_pApp->Gf_writeMLog("[Group Select]", "GROUP-D Select");
	Lf_updateGroupInfo(m_pApp->m_actGroup);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnGroupE() {

	m_pApp->m_actGroup = GROUP_E;

	m_pApp->Gf_writeMLog("[Group Select]", "GROUP-E Select");
	Lf_updateGroupInfo(m_pApp->m_actGroup);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnGroupF() {

	m_pApp->m_actGroup = GROUP_F;

	m_pApp->Gf_writeMLog("[Group Select]", "GROUP-F Select");
	Lf_updateGroupInfo(m_pApp->m_actGroup);
}

void CCNS_AgingChamberDlg::Lf_updateRemainingTime() {
	CString sdata = _T("");
	int group = m_pApp->m_actGroup;

	// 경과시간 update
	if (lpWorkInfo->m_nGroupStatus[group] == AGING_COMPLETE) {
#if 0
		sdata.Format(_T("%02d:%02d"), (int)(lpModelInfo->m_nAgingTotalTime / 60), (int)(lpModelInfo->m_nAgingTotalTime % 60));
		m_sttActGrAgingElapsTimeVal.SetWindowText(sdata);

		sdata.Format(_T("%02d:%02d"), (int)(lpWorkInfo->m_nAgingTimeOut[group] / 60), (int)(lpWorkInfo->m_nAgingTimeOut[group] % 60));
		m_sttActGrAgingRemainingTimeVal.SetWindowText(sdata);
#else
		sdata.Format(_T("%02d:%02d"), (int)(lpModelInfo->m_nAgingTotalTime / 60), (int)(lpModelInfo->m_nAgingTotalTime % 60));
		m_sttActGrAgingElapsTimeVal.SetWindowText(sdata);

		sdata.Format(_T("%02d:%02d"), (int)(lpWorkInfo->m_nAgingTimeOut[group] / 60), (int)(lpWorkInfo->m_nAgingTimeOut[group] % 60));
		m_sttActGrAgingRemainingTimeVal.SetWindowText(sdata);
#endif
	} else {
#if 0
		sdata.Format(_T("%02d:%02d:%02d"), (int)(lpWorkInfo->m_nAgingTimeOut[group] / 60), (int)(lpWorkInfo->m_nAgingTimeOut[group] % 60), m_nSec[group]);
		m_sttActGrAgingRemainingTimeVal.SetWindowText(sdata);

		sdata.Format(_T("%02d:%02d"), (int)((lpWorkInfo->m_nAgingTotalTime[group] - lpWorkInfo->m_nAgingTimeOut[group]) / 60), (int)((lpWorkInfo->m_nAgingTotalTime[group] - lpWorkInfo->m_nAgingTimeOut[group]) % 60));
		m_sttActGrAgingElapsTimeVal.SetWindowText(sdata);


		min = m_pApp->lpWorkInfo->m_nAgingTimeSec[group] / 60;
		hour = min / 60;
		sec = m_pApp->lpWorkInfo->m_nAgingTimeSec[group] % 60;
		min = min % 60;
#else
		sdata.Format(_T("%02d:%02d"), (int)(lpWorkInfo->m_nAgingTimeOut[group] / 60), (int)(lpWorkInfo->m_nAgingTimeOut[group] % 60));
		m_sttActGrAgingRemainingTimeVal.SetWindowText(sdata);

		sdata.Format(_T("%02d:%02d"), (int)((lpWorkInfo->m_nAgingTotalTime[group] - lpWorkInfo->m_nAgingTimeOut[group]) / 60), (int)((lpWorkInfo->m_nAgingTotalTime[group] - lpWorkInfo->m_nAgingTimeOut[group]) % 60));
		m_sttActGrAgingElapsTimeVal.SetWindowText(sdata);
#endif
	}
}

void CCNS_AgingChamberDlg::Lf_writePowerSensingLog() {
	for (int grp = GROUP_A; grp < MAX_GROUP; grp++) {
		Lf_getMeasurePower(grp);
		m_pApp->Gf_writePowerSensingLog(grp);
	}
}

void CCNS_AgingChamberDlg::Lf_getAgingStatus() {
	m_pApp->m_pCommand->Gf_getAgingStatus();
	delayMs(50);	// 모든 PG에서 ACK를 받도록 잠시 대기한다.
}

void CCNS_AgingChamberDlg::Lf_updateAgingStatus() {
	int group;
	CString sevent, sdata, skey;
	CompleteMessageView* completeView;

	////////////////////////////////////////////////////////////////////////////////
	group = m_pApp->m_actGroup;

	// Pattern상태, 경과시간 Update.
	if (lpWorkInfo->m_nGroupStatus[group] == AGING_RUNNING) {
		m_btnActGrAgingStart.EnableWindow(FALSE);
		m_btnActGrFusing.EnableWindow(FALSE);

		m_cboActGrModelGroupList.EnableWindow(FALSE);
		m_cboActGrModelSelList.EnableWindow(FALSE);
		m_cboActGrPtnGroupSelList.EnableWindow(FALSE);
		m_edtActGrPtnScan.EnableWindow(FALSE);

		m_sttActGrAgingStatus.SetWindowText(_T("Aging RUNNING"));
		m_pApp->m_bThreadStartGroup[group] = TRUE;//Complete되고 난 후에 다시 Start하면 Thread가 종료된다. 아래 Complete조건문에서 FALSE때문에.. 그러니 Running중이면 계속 TRUE 상태로 만들자.
	} else if (lpWorkInfo->m_nGroupStatus[group] == AGING_COMPLETE) {
		m_btnActGrAgingStart.EnableWindow(TRUE);
		m_btnActGrFusing.EnableWindow(TRUE);

		m_cboActGrModelGroupList.EnableWindow(TRUE);
		m_cboActGrModelSelList.EnableWindow(TRUE);
		m_cboActGrPtnGroupSelList.EnableWindow(TRUE);
		m_edtActGrPtnScan.EnableWindow(TRUE);
		m_sttActGrAgingStatus.SetWindowText(_T("Aging COMPLETE"));

		// Aging이 완료되면 해당 Group의 Thread를 종료 시킨다.
		m_pApp->m_bThreadStartGroup[group] = STOP;
	} else if (lpWorkInfo->m_nGroupStatus[group] == AGING_ERROR) {
		m_btnActGrFusing.EnableWindow(TRUE);

		m_cboActGrModelGroupList.EnableWindow(FALSE);
		m_cboActGrModelSelList.EnableWindow(FALSE);
		m_cboActGrPtnGroupSelList.EnableWindow(FALSE);
		m_edtActGrPtnScan.EnableWindow(FALSE);
		m_sttActGrAgingStatus.SetWindowText(_T("Aging ERROR"));
	} else {
		if ((m_bSendSTART == FALSE) && (m_bSendTEST == FALSE) && (m_bSendFUSING == FALSE) && (m_bSendEND == FALSE)) {
			m_btnActGrAgingStart.EnableWindow(TRUE);
			m_btnActGrFusing.EnableWindow(TRUE);

			m_cboActGrModelGroupList.EnableWindow(TRUE);
			m_cboActGrModelSelList.EnableWindow(TRUE);
			m_cboActGrPtnGroupSelList.EnableWindow(TRUE);
			m_edtActGrPtnScan.EnableWindow(TRUE);
		}
		m_sttActGrAgingStatus.SetWindowText(_T("Aging IDLE"));
	}

	// 경과시간 progress update
	if ((lpWorkInfo->m_nAgingTimeOut[group] == 0) && (lpWorkInfo->m_nGroupStatus[group] != AGING_COMPLETE)) {
		m_progRuntime.SetPos(0);
	} else {
		int elap = 0;
		elap = lpModelInfo->m_nAgingTotalTime - lpWorkInfo->m_nAgingTimeOut[group];
		m_progRuntime.SetPos((elap * 100) / lpModelInfo->m_nAgingTotalTime);
	}

	// Group 전체 Status Update
	for (int grp = 0; grp < MAX_GROUP; grp++) {
		if (m_pSttGroupSta[grp] == NULL)	continue;

		///////////////////////////////////////////////////////////////
		// 원래는 상태체크를 펌웨어에서 받아왔으나 PC가 운용하는게 낫다. 
		// 그래서 상태체크중 에러만 펌웨어에서 받아서 처리하고 나머지 러닝/ 컴플리트는 PC에서 처리하는 것으로 바꾼다.
		if (Lf_mainAgingStatusInfo(grp) == AGING_ERROR) {

		}

		if (lpWorkInfo->m_nGroupStatus[grp] == AGING_RUNNING) {
			m_pSttGroupSta[grp]->SetWindowText(_T("RUNNING"));

			skey.Format(_T("LAST_TIMEOUT_%c"), (grp + 'A'));
			Write_SysIniFile(_T("SYSTEM"), skey, (int)lpWorkInfo->m_nAgingTimeOut[grp]);

			for (size_t i = 0; i < MAX_ALARM; i++) {
				skey.Format(_T("LAST_ALARM_TIMEOUT_%c_%d"), (grp + 'A'), i);
				Write_SysIniFile(_T("SYSTEM"), skey, (int)lpWorkInfo->m_nAlarmTimeOut[grp][i]);
			}

			if (m_pApp->m_bScenarioModeGroup[grp] == TRUE) {
				skey.Format(_T("LAST_SCENARIO_TIMEOUT_%c"), (grp + 'A'));
				Write_SysIniFile(_T("SYSTEM"), skey, (int)lpWorkInfo->m_nScenarioTimeOut[grp]);

				skey.Format(_T("LAST_SCENARIO_INDEX_%c"), (grp + 'A'));
				Write_SysIniFile(_T("SYSTEM"), skey, (int)lpWorkInfo->m_nScenarioIndex[grp]);
			}

			//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			// 한채널 이라도 구동중이면서 모든 온도 센서가 한번이라도 하한치를 넘어섰으면 그때부터 Low Limit체크를 한다.
			if ((lpWorkInfo->m_fTempReadVal[0] > lpSystemInfo->m_fTempLowLimit) && (lpWorkInfo->m_fTempReadVal[1] > lpSystemInfo->m_fTempLowLimit)
				&& (lpWorkInfo->m_fTempReadVal[2] > lpSystemInfo->m_fTempLowLimit) && (lpWorkInfo->m_fTempReadVal[3] > lpSystemInfo->m_fTempLowLimit)
				&& (lpWorkInfo->m_fTempReadVal[4] > lpSystemInfo->m_fTempLowLimit) && (lpWorkInfo->m_fTempReadVal[5] > lpSystemInfo->m_fTempLowLimit)
				&& (lpWorkInfo->m_fTempReadVal[6] > lpSystemInfo->m_fTempLowLimit) && (lpWorkInfo->m_fTempReadVal[7] > lpSystemInfo->m_fTempLowLimit)
				&& (lpWorkInfo->m_fTempReadVal[8] > lpSystemInfo->m_fTempLowLimit) && (lpWorkInfo->m_fTempReadVal[9] > lpSystemInfo->m_fTempLowLimit)
				&& (lpWorkInfo->m_fTempReadVal[10] > lpSystemInfo->m_fTempLowLimit) && (lpWorkInfo->m_fTempReadVal[11] > lpSystemInfo->m_fTempLowLimit)) {
				m_bTempLowStartFlag = TRUE;
			}
		} else if (lpWorkInfo->m_nGroupStatus[grp] == AGING_COMPLETE) {
			m_pSttGroupSta[grp]->SetWindowText(_T("COMPLETE"));

			skey.Format(_T("LAST_TIMEOUT_%c"), (grp + 'A'));
			Write_SysIniFile(_T("SYSTEM"), skey, 0);

			skey.Format(_T("LAST_ALARM_TIMEOUT_%c"), (grp + 'A'));
			Write_SysIniFile(_T("SYSTEM"), skey, 0);

			if (m_bOnOffFlag[grp] == FALSE) {
				if (m_pApp->lpSystemInfo->m_nTurnOffAfterAging == FALSE) {
					m_bOnOffFlag[grp] = TRUE;
					m_pApp->m_pCommand->Gf_setPowerSequence(grp, OFF, LCM_ALL, NACK);
				} else {
					m_pApp->m_pCommand->Gf_setPGInfoPatternName(grp, _T("RGB_Gradation_V"));
				}

				/* AGING COMPLETE 210602 */
				completeView = new CompleteMessageView;
				completeView->n_agingStatus[grp] = AGING_COMPLETE;
				completeView->Create(IDD_COMPLETE_MSG_VIEW);
				completeView->ShowWindow(SW_SHOW);
			}
		} else if (lpWorkInfo->m_nGroupStatus[grp] == AGING_ERROR) {
			m_pSttGroupSta[grp]->SetWindowText(_T("ERROR"));
		} else {
			m_pSttGroupSta[grp]->SetWindowText(_T("STOP"));
		}

		if (((lpWorkInfo->m_nGroupStatus[GROUP_A] == AGING_READY) || (lpWorkInfo->m_nGroupStatus[GROUP_A] == AGING_STOP) || (lpWorkInfo->m_nGroupStatus[GROUP_A] == AGING_COMPLETE))
			&& ((lpWorkInfo->m_nGroupStatus[GROUP_B] == AGING_READY) || (lpWorkInfo->m_nGroupStatus[GROUP_B] == AGING_STOP) || (lpWorkInfo->m_nGroupStatus[GROUP_B] == AGING_COMPLETE))
			&& ((lpWorkInfo->m_nGroupStatus[GROUP_C] == AGING_READY) || (lpWorkInfo->m_nGroupStatus[GROUP_C] == AGING_STOP) || (lpWorkInfo->m_nGroupStatus[GROUP_C] == AGING_COMPLETE))
			&& ((lpWorkInfo->m_nGroupStatus[GROUP_D] == AGING_READY) || (lpWorkInfo->m_nGroupStatus[GROUP_D] == AGING_STOP) || (lpWorkInfo->m_nGroupStatus[GROUP_D] == AGING_COMPLETE))
			) {
			m_bTempLowStartFlag = FALSE;
			if (lpWorkInfo->m_nTempAlarmLowStatus == TRUE) {
				lpWorkInfo->m_nTempAlarmLowStatus = FALSE;
				lpWorkInfo->m_nTempLowStatus = 0;
				if (lpWorkInfo->m_nTempAlarmHighStatus == FALSE)
					GetDlgItem(IDC_STT_DISPLAY_TEMP_ERROR)->SetWindowText(_T(""));
			}

		}
	}

	if (lpWorkInfo->m_bRs232Open == TRUE)
		GetDlgItem(IDC_STT_TEMPER_SENSOR_STATUS)->SetWindowText(_T("Connected"));
	else
		GetDlgItem(IDC_STT_TEMPER_SENSOR_STATUS)->SetWindowText(_T("Unconnected"));
}

void CCNS_AgingChamberDlg::Lf_updatePowerValue() {
	CString sVolt, sAmpere;
	int group = m_pApp->m_actGroup;

	for (int ch = 0; ch < MAX_CHANNEL; ch++) {
		if (m_selectDispMode == DISPLAY_VCC) {
			sVolt.Format(_T("%.2fV"), static_cast<float>(lpWorkInfo->m_nMeasVcc[group][ch] / 1000.0));
			sAmpere.Format(_T("%.2fA"), static_cast<float>(lpWorkInfo->m_nMeasIcc[group][ch] / 1000.0));
		} else if (m_selectDispMode == DISPLAY_VDD) {
			sVolt.Format(_T("%.2fV"), static_cast<float>(lpWorkInfo->m_nMeasVdd[group][ch] / 1000.0));
			sAmpere.Format(_T("%.2fA"), static_cast<float>(lpWorkInfo->m_nMeasIdd[group][ch] / 1000.0));
		} else if (m_selectDispMode == DISPLAY_VBL) {
			sVolt.Format(_T("%.2fV"), static_cast<float>(lpWorkInfo->m_nMeasVbl[group][ch] / 1000.0));
			sAmpere.Format(_T("%.2fA"), static_cast<float>(lpWorkInfo->m_nMeasIbl[group][ch] / 1000.0));
		}

		if (m_pSttMeasInfoVolts[ch]->IsWindowEnabled() == TRUE)	m_pSttMeasInfoVolts[ch]->SetWindowText(sVolt);
		else													m_pSttMeasInfoVolts[ch]->SetWindowText(_T("0.00"));

		if (m_pSttMeasInfoAmp[ch]->IsWindowEnabled() == TRUE)		m_pSttMeasInfoAmp[ch]->SetWindowText(sAmpere);
		else													m_pSttMeasInfoAmp[ch]->SetWindowText(_T("0.00"));
	}
}

void CCNS_AgingChamberDlg::Lf_getMeasurePowerActiveGroup() {
	for (int ma = 0; ma < MAX_MAIN; ma++) {
		if (lpWorkInfo->m_nMainEthConnect[m_pApp->m_actGroup][ma] != 0)
			lpWorkInfo->m_nMainEthConnect[m_pApp->m_actGroup][ma]--;
	}

	m_pApp->m_pCommand->Gf_getAllPowerMeasure(m_pApp->m_actGroup);
	delayMs(100);

	Lf_updatePowerValue();
}

void CCNS_AgingChamberDlg::Lf_getMeasurePower(int group) {
	m_pApp->m_pCommand->Gf_getAllPowerMeasure(group);
	delayMs(100);	// 모든 PG에서 ACK를 받도록 잠시 대기한다.
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMeasureVcc() {
	m_selectDispMode = DISPLAY_VCC;
	Lf_updatePowerValue();
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMeasureVdd() {

	m_selectDispMode = DISPLAY_VDD;
	Lf_updatePowerValue();
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMeasureVbl() {

	m_selectDispMode = DISPLAY_VBL;
	Lf_updatePowerValue();
}

void CCNS_AgingChamberDlg::Lf_setOpeChannelOnOff(int ch, BOOL onoff) {
	CString stitle, skey;
	int grp = m_pApp->m_actGroup;

	if (onoff == ON) {
		lpWorkInfo->m_bAgingOpeChInfo[m_pApp->m_actGroup][ch] = CH_ENABLE;
		m_pBtnOpChSet[ch]->SetIcon(AfxGetApp()->LoadIcon(IDI_ICON_ENABLE));
		m_pApp->m_pCommand->Gf_setChannelEnableDisable(grp, ch, CH_ENABLE);
	} else {
		lpWorkInfo->m_bAgingOpeChInfo[m_pApp->m_actGroup][ch] = CH_DISABLE;
		m_pBtnOpChSet[ch]->SetIcon(AfxGetApp()->LoadIcon(IDI_ICON_DISABLE));
		m_pApp->m_pCommand->Gf_setChannelEnableDisable(grp, ch, CH_DISABLE);
	}

	stitle.Format(_T("OPE_CH_INFO (GROUP-%c)"), 'A' + grp);
	skey.Format(_T("CH%d"), ch + 1);
	Write_SysIniFile(stitle, skey, lpWorkInfo->m_bAgingOpeChInfo[grp][ch]);
}

void CCNS_AgingChamberDlg::Lf_updateOpeChInfo(int group) {
	Lf_setOpeChannelEnable();

	Lf_loadOpeChannelSet(group);

	for (int ch = 0; ch < MAX_CHANNEL; ch++) {
		if (lpWorkInfo->m_bAgingOpeChInfo[group][ch] == FALSE)
			m_pBtnOpChSet[ch]->SetIcon(AfxGetApp()->LoadIcon(IDI_ICON_ENABLE));
		else
			m_pBtnOpChSet[ch]->SetIcon(AfxGetApp()->LoadIcon(IDI_ICON_DISABLE));
	}
}

void CCNS_AgingChamberDlg::Lf_setOpeChannelEnable() {
	for (int ch = 0; ch < MAX_CHANNEL; ch++) {
		m_pBtnOpChSet[ch]->EnableWindow(TRUE);
	}
}

void CCNS_AgingChamberDlg::OnBnClickedBtnAllOn() {

	for (int ch = 0; ch < MAX_CHANNEL; ch++) {
		Lf_setOpeChannelOnOff(ch, ON);
	}
}

void CCNS_AgingChamberDlg::OnBnClickedBtnAllOff() {

	for (int ch = 0; ch < MAX_CHANNEL; ch++) {
		Lf_setOpeChannelOnOff(ch, OFF);
	}
}

void CCNS_AgingChamberDlg::Lf_saveOpeChannelSet(int group) {
	CString stitle, skey;

	stitle.Format(_T("OPE_CH_INFO (GROUP-%c)"), 'A' + group);
	for (int ch = 0; ch < MAX_CHANNEL; ch++) {
		skey.Format(_T("CH%d"), ch + 1);
		Write_SysIniFile(stitle, skey, lpWorkInfo->m_bAgingOpeChInfo[group][ch]);
	}
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpChSave() {

	Lf_saveOpeChannelSet(m_pApp->m_actGroup);
}

void CCNS_AgingChamberDlg::Lf_loadOpeChannelSet(int group) {
	CString stitle, skey, sdata;

	stitle.Format(_T("OPE_CH_INFO (GROUP-%c)"), 'A' + group);

	for (int ch = 0; ch < MAX_CHANNEL; ch++) {
		skey.Format(_T("CH%d"), ch + 1);
		Read_SysIniFile(stitle, skey, &sdata);
		if (sdata.IsEmpty() == TRUE)	lpWorkInfo->m_bAgingOpeChInfo[group][ch] = TRUE;
		else						lpWorkInfo->m_bAgingOpeChInfo[group][ch] = _ttoi(sdata);
	}
}

void CCNS_AgingChamberDlg::Lf_updateEthConnectInfo() {
	int group = m_pApp->m_actGroup;
	int ma = 0;

	for (ma = 0; ma < MAX_MAIN; ma++) {
		if (lpWorkInfo->m_nMainEthConnect[group][ma] == FALSE) {
			lpWorkInfo->m_nMainStatus[group][ma] = AGING_READY;

			m_pSttMeasInfoVolts[ma * 4 + 0]->EnableWindow(FALSE);
			m_pSttMeasInfoVolts[ma * 4 + 1]->EnableWindow(FALSE);
			m_pSttMeasInfoVolts[ma * 4 + 2]->EnableWindow(FALSE);
			m_pSttMeasInfoVolts[ma * 4 + 3]->EnableWindow(FALSE);

			m_pSttMeasInfoAmp[ma * 4 + 0]->EnableWindow(FALSE);
			m_pSttMeasInfoAmp[ma * 4 + 1]->EnableWindow(FALSE);
			m_pSttMeasInfoAmp[ma * 4 + 2]->EnableWindow(FALSE);
			m_pSttMeasInfoAmp[ma * 4 + 3]->EnableWindow(FALSE);
		} else {
			if (lpWorkInfo->m_bAgingOpeChInfo[group][ma * 4 + 0] == FALSE) {
				m_pSttMeasInfoVolts[ma * 4 + 0]->EnableWindow(TRUE);
				m_pSttMeasInfoAmp[ma * 4 + 0]->EnableWindow(TRUE);
			} else {
				m_pSttMeasInfoVolts[ma * 4 + 0]->EnableWindow(FALSE);
				m_pSttMeasInfoAmp[ma * 4 + 0]->EnableWindow(FALSE);
			}

			if (lpWorkInfo->m_bAgingOpeChInfo[group][ma * 4 + 1] == FALSE) {
				m_pSttMeasInfoVolts[ma * 4 + 1]->EnableWindow(TRUE);
				m_pSttMeasInfoAmp[ma * 4 + 1]->EnableWindow(TRUE);
			} else {
				m_pSttMeasInfoVolts[ma * 4 + 1]->EnableWindow(FALSE);
				m_pSttMeasInfoAmp[ma * 4 + 1]->EnableWindow(FALSE);
			}

			if (lpWorkInfo->m_bAgingOpeChInfo[group][ma * 4 + 2] == FALSE) {
				m_pSttMeasInfoVolts[ma * 4 + 2]->EnableWindow(TRUE);
				m_pSttMeasInfoAmp[ma * 4 + 2]->EnableWindow(TRUE);
			} else {
				m_pSttMeasInfoVolts[ma * 4 + 2]->EnableWindow(FALSE);
				m_pSttMeasInfoAmp[ma * 4 + 2]->EnableWindow(FALSE);
			}

			if (lpWorkInfo->m_bAgingOpeChInfo[group][ma * 4 + 3] == FALSE) {
				m_pSttMeasInfoVolts[ma * 4 + 3]->EnableWindow(TRUE);
				m_pSttMeasInfoAmp[ma * 4 + 3]->EnableWindow(TRUE);
			} else {
				m_pSttMeasInfoVolts[ma * 4 + 3]->EnableWindow(FALSE);
				m_pSttMeasInfoAmp[ma * 4 + 3]->EnableWindow(FALSE);
			}
		}
	}

	if (lpWorkInfo->m_nGrpEthConnect[group] != FALSE)
		GetDlgItem(IDC_STT_GROUP_CTRL_BD_STATUS)->SetWindowText(_T("Connected"));
	else
		GetDlgItem(IDC_STT_GROUP_CTRL_BD_STATUS)->SetWindowText(_T("Unconnected"));


	if (lpWorkInfo->m_nTLampConnect != FALSE)
		GetDlgItem(IDC_STT_TOWERLAMP_STATUS)->SetWindowText(_T("Connected"));
	else
		GetDlgItem(IDC_STT_TOWERLAMP_STATUS)->SetWindowText(_T("Unconnected"));
}

void CCNS_AgingChamberDlg::Lf_sendPacketSTART() {
	int group = m_pApp->m_actGroup;

	// Main Board의 Setting 및 START
	if (lpWorkInfo->m_nGroupStatus[group] == AGING_COMPLETE) {
		m_pApp->m_pCommand->Gf_setAgingSTOP(group);
	}

	Lf_setAgingSTART();

	Lf_setThreadStartStop(START);

	Lf_setButtonEnable();

	m_bOnOffFlag[group] = FALSE;

	// ON, OFF Log 기록.
	CString modelName, ptnName;
	m_cboActGrModelSelList.GetWindowText(modelName);
	m_cboActGrPtnGroupSelList.GetWindowText(ptnName);

	lpWorkInfo->m_nGroupStatus[group] = AGING_RUNNING;
	lpWorkInfo->m_nGroupStatusOld[group] = lpWorkInfo->m_nGroupStatus[group];

	m_pApp->Gf_writeWorkingRatio(m_pApp->m_actGroup, WORK_RATIO_START);
	/*	imsi
	if(m_bTempCheckStartFlag == FALSE)
	{
		m_bTempCheckStartFlag = TRUE;

		CTime time = CTime::GetCurrentTime();
		m_nTempCheckMin = time.GetMinute();
	}
	*/
}

void CCNS_AgingChamberDlg::Lf_sendPacketHOLD() {
	Lf_setButtonEnable();
	Lf_setThreadStartStop(HOLD);
}

void CCNS_AgingChamberDlg::Lf_sendPacketEND() {
	// Thread Stop은 "END" 동작 앞에 동작하도록 하자 !!
	Lf_setThreadStartStop(STOP);

	// Main Board의 POWER OFF
	Lf_setAgingEND();

	Lf_setButtonEnable();

	// ON, OFF Log 기록.
	CString modelName, ptnName;
	m_cboActGrModelSelList.GetWindowText(modelName);
	m_cboActGrPtnGroupSelList.GetWindowText(ptnName);
	lpWorkInfo->m_nGroupStatus[m_pApp->m_actGroup] = AGING_STOP;
	lpWorkInfo->m_nGroupStatusOld[m_pApp->m_actGroup] = lpWorkInfo->m_nGroupStatus[m_pApp->m_actGroup];
	m_pApp->Gf_writeWorkingRatio(m_pApp->m_actGroup, WORK_RATIO_END);
}

void CCNS_AgingChamberDlg::Lf_sendPacketFUSING() {
	Lf_setAgingFusing();
	Lf_getAgingStatus();	// Fusing 후 Status 정보를 바로 Update한다.

	Lf_updateAgingStatus();
	Lf_setButtonEnable();

	Lf_initTempFlag();

	m_bOnOffFlag[m_pApp->m_actGroup] = FALSE;
	lpWorkInfo->m_nGroupStatus[m_pApp->m_actGroup] = AGING_READY;
	lpWorkInfo->m_nGroupStatusOld[m_pApp->m_actGroup] = lpWorkInfo->m_nGroupStatus[m_pApp->m_actGroup];
}

void CCNS_AgingChamberDlg::Lf_setAgingSTART() {
	CString skey, sdata;
	int group;
	int offset = 0;

	group = m_pApp->m_actGroup;

	sdata.Format(_T("GROUP-%c"), (group + 'A'));
	m_pApp->Gf_writeMLog(_T("[Aging Start]"), sdata);

	// 해당 Group의 모델 및 Pattern Group을 update한다.
	skey.Format(_T("LAST_MODELGROUP_%c"), (group + 'A'));
	m_cboActGrModelGroupList.GetLBText(m_cboActGrModelGroupList.GetCurSel(), sdata);
	Write_SysIniFile(_T("SYSTEM"), skey, sdata);

	skey.Format(_T("LAST_MODELNAME_%c"), (group + 'A'));
	m_cboActGrModelSelList.GetLBText(m_cboActGrModelSelList.GetCurSel(), sdata);
	Write_SysIniFile(_T("SYSTEM"), skey, sdata);

	skey.Format(_T("LAST_PATTERNGROUP_%c"), (group + 'A'));
	m_cboActGrPtnGroupSelList.GetLBText(m_cboActGrPtnGroupSelList.GetCurSel(), sdata);
	Write_SysIniFile(_T("SYSTEM"), skey, sdata);

	skey.Format(_T("LAST_PATTERNSCAN_%c"), (group + 'A'));
	m_edtActGrPtnScan.GetWindowText(sdata);
	Write_SysIniFile(_T("SYSTEM"), skey, sdata);

	m_pApp->m_pCommand->Gf_setPowerSequence(group, ON, LCM_ALL, NACK);

	delayMs(lpWorkInfo->m_nOnDelay[group][0]);
	delayMs(lpWorkInfo->m_nOnDelay[group][1]);
}

void CCNS_AgingChamberDlg::Lf_setAgingEND() {
	int group;
	CString sdata;

	group = m_pApp->m_actGroup;

	sdata.Format(_T("GROUP-%c"), (group + 'A'));
	m_pApp->Gf_writeMLog(_T("[Aging End]"), sdata);

	m_pApp->m_pCommand->Gf_setAgingSTOP(group);

	// 	if(Lf_commAckCheck(CMD_SET_AGINGSTARTSTOP) == FALSE)
	// 	{
	// 		m_pApp->Gf_writeMLog(_T("[Aging End]"), _T("Ack Fail."));		
	// 		m_pApp->m_pCommand->Gf_setAgingSTOP(group);
	// 	}

	delayMs(100);

	m_pApp->m_pCommand->Gf_setPowerSequence(group, OFF, LCM_ALL, NACK);

	delayMs(lpWorkInfo->m_nOffDelay[group][0] + lpWorkInfo->m_nOffDelay[group][1]);

	lpWorkInfo->m_nAgingTimeOut[group] = 0;

	for (size_t i = 0; i < MAX_ALARM; i++) {
		lpWorkInfo->m_nAlarmTimeOut[group][i] = -1;
	}
}

BOOL CCNS_AgingChamberDlg::Lf_setAgingFusing() {
	BOOL bRet = TRUE;
	int ma = 0;
	CString sdata = _T("");
	CMessageError err_dlg;

	// Fusing 중에는 Monitoring이 동작하지 않도록 한다.
	KillTimer(1);

	// 각 Group의 PG에 SYSTEM Data를 Fusing 한다.
	bRet = Lf_setSystemFusing();
	if (bRet == FALSE) {
		for (ma = 0; ma < MAX_MAIN; ma++) {
			sdata.Format(_T("Group-%c Main%02d NG."), m_pApp->m_actGroup + 'A', ma + 1);
			if (lpWorkInfo->m_nFusingRetSys[ma] != FUSING_OK)	m_pApp->Gf_writeMLog(_T("[Fusing]"), sdata.GetBuffer(0));
		}

		m_pApp->Gf_writeMLog(_T("[Fusing]"), _T("Auto Retry."));

		bRet = Lf_setSystemFusing();
		if (bRet == FALSE) {
			for (ma = 0; ma < MAX_MAIN; ma++) {
				sdata.Format(_T("Group-%c Main%02d NG."), m_pApp->m_actGroup + 'A', ma + 1);
				if (lpWorkInfo->m_nFusingRetSys[ma] != FUSING_OK)	m_pApp->Gf_writeMLog(_T("[Fusing]"), sdata.GetBuffer(0));
			}

			err_dlg.m_strEMessage.Format(_T("Group-%c Main%02d 'Main Board' FUSING ERROR ==> MODEL DATA FUSING ERROR"), m_pApp->m_actGroup + 'A', ma + 1);
			err_dlg.DoModal();
		}
	}

	bRet = Lf_setGroupCtrlBdFusing();
	if (bRet == FALSE) {
		err_dlg.m_strEMessage.Format(_T("Group-%c'Group Control Board' FUSING ERROR ==> MODEL DATA FUSING ERROR"), m_pApp->m_actGroup + 'A');
		err_dlg.DoModal();
	}

	delayMs(200);

	// Fusing 완료 후 Monitoring Timer를 동작시킨다.
	SetTimer(1, TIM1_INTERVAL, NULL);

	return bRet;
}

BOOL CCNS_AgingChamberDlg::Lf_setSystemFusing() {
	CString sdata;
	int group;
	BOOL bRet;

	group = m_pApp->m_actGroup;
	sdata.Format(_T("System Data, GROUP-%c"), (group + 'A'));
	m_pApp->Gf_writeMLog(_T("[Fusing]"), sdata);

	memset(lpWorkInfo->m_nFusingRetSys, FUSING_NG_PG, sizeof(lpWorkInfo->m_nFusingRetSys));
	bRet = m_pApp->m_pCommand->Gf_setFusingSystemInfo(group);

	int ackCnt = 0;
	ULONGLONG sTick, eTick;
	sTick = ::GetTickCount64();
	bRet = FALSE;
	while (true) {
		ackCnt = 0;
		for (int ma = 0; ma < MAX_MAIN; ma++) {
			if (lpWorkInfo->m_nMainEthConnect[group][ma] == FALSE) {
				ackCnt++;
				continue;
			}

			if (lpWorkInfo->m_nFusingRetSys[ma] == FUSING_OK) {
				ackCnt++;
			}
		}

		// ACK Receive Check
		if (ackCnt == MAX_MAIN) {
			bRet = TRUE;
			break;
		}

		// Time Out Limit 체크
		eTick = ::GetTickCount64();

		if ((eTick - sTick) > 2500)
			break;

		delayMs(100);
	}

	return bRet;
}

BOOL CCNS_AgingChamberDlg::Lf_setGroupCtrlBdFusing() {
	CString sdata;
	int group;
	BOOL bRet;

	group = m_pApp->m_actGroup;
	sdata.Format(_T("Group Control Data, GROUP-%c"), (group + 'A'));
	m_pApp->Gf_writeMLog(_T("[Fusing]"), sdata);

	memset(lpWorkInfo->m_nFusingRetGrp, FUSING_NG_GRP, sizeof(lpWorkInfo->m_nFusingRetGrp));
	bRet = m_pApp->m_pCommand->Gf_setGroupControlBoard(group);

	int ackCnt = 0;
	ULONGLONG sTick, eTick;
	sTick = ::GetTickCount64();
	bRet = FALSE;
	while (true) {
		if ((lpWorkInfo->m_nFusingRetGrp[group] == FUSING_OK) || (lpWorkInfo->m_nGrpEthConnect[group] == FALSE)) {
			bRet = TRUE;
			break;
		}

		// Time Out Limit 체크
		eTick = ::GetTickCount64();

		if ((eTick - sTick) > 3000) {
			bRet = FALSE;
			break;
		}

		delayMs(100);
	}

	return bRet;
}

void CCNS_AgingChamberDlg::Lf_setActiveModelChange(int group) {
	CString sdata;
	CString groupName;
	CString modelName;
	CString patternGroup;
	CString patternScan;
	float vsync = 0.0;

	m_cboActGrModelGroupList.GetWindowText(groupName);
	lpSystemInfo->m_sLastModelGroup[group] = groupName;

	m_cboActGrModelSelList.GetWindowText(modelName);
	lpSystemInfo->m_sLastModelName[group] = modelName;

	m_cboActGrPtnGroupSelList.GetWindowText(patternGroup);
	lpSystemInfo->m_sLastPatternGroup[group] = patternGroup;

	m_edtActGrPtnScan.GetWindowText(patternScan);

	sdata.Format(_T("LAST_MODELGROUP_%c"), (group + 'A'));
	Write_SysIniFile(_T("SYSTEM"), sdata, groupName);

	sdata.Format(_T("LAST_MODELNAME_%c"), (group + 'A'));
	Write_SysIniFile(_T("SYSTEM"), sdata, modelName);

	sdata.Format(_T("LAST_PATTERNGROUP_%c"), (group + 'A'));
	Write_SysIniFile(_T("SYSTEM"), sdata, patternGroup);

	sdata.Format(_T("LAST_PATTERNSCAN_%c"), (group + 'A'));
	Write_SysIniFile(_T("SYSTEM"), sdata, patternScan);

	m_pApp->Gf_loadModelInfo(groupName, modelName);
	m_sttActGrModelName.SetWindowText(modelName);

	// 	vsync = (lpModelInfo->m_fOddMainClock*1000000)/(lpModelInfo->m_nOddHorTotal*lpModelInfo->m_nOddVerTotal);	
	// 	sdata.Format(_T("%.1f"), vsync);
	// 	GetDlgItem(IDC_STT_MA_VSYNC_VAL_CH1)->SetWindowText(sdata);
	// 
	// 	vsync = (lpModelInfo->m_fCh2MainClock*1000000)/(lpModelInfo->m_nCh2HorTotal*lpModelInfo->m_nCh2VerTotal);
	// 	sdata.Format(_T("%.1f"), vsync);
	// 	GetDlgItem(IDC_STT_MA_VSYNC_VAL_CH2)->SetWindowText(sdata);

	lpWorkInfo->m_nUserCableCheck[group][LCM_CH1] = lpModelInfo->m_nOddUserCableCheck;
	lpWorkInfo->m_nUserCableCheck[group][LCM_CH2] = lpModelInfo->m_nEvenUserCableCheck;

	lpWorkInfo->m_nInterface[group][LCM_CH1] = lpModelInfo->m_nOddSignalPixel;
	lpWorkInfo->m_nInterface[group][LCM_CH2] = lpModelInfo->m_nEvenSignalPixel;

	lpWorkInfo->m_nOnDelay[group][0] = lpModelInfo->m_nOddPwrOnSeqDelay1 + lpModelInfo->m_nOddPwrOnSeqDelay2 + lpModelInfo->m_nOddPwrOnSeqDelay3 +
		lpModelInfo->m_nOddPwrOnSeqDelay4 + lpModelInfo->m_nOddPwrOnSeqDelay5 + lpModelInfo->m_nOddPwrOnSeqDelay6 +
		lpModelInfo->m_nOddPwrOnSeqDelay7 + lpModelInfo->m_nOddPwrOnSeqDelay8 + lpModelInfo->m_nOddPwrOnSeqDelay9 +
		lpModelInfo->m_nOddPwrOnSeqDelay10;

	lpWorkInfo->m_nOnDelay[group][1] = lpModelInfo->m_nEvenPwrOnSeqDelay1 + lpModelInfo->m_nEvenPwrOnSeqDelay2 + lpModelInfo->m_nEvenPwrOnSeqDelay3 +
		lpModelInfo->m_nEvenPwrOnSeqDelay4 + lpModelInfo->m_nEvenPwrOnSeqDelay5 + lpModelInfo->m_nEvenPwrOnSeqDelay6 +
		lpModelInfo->m_nEvenPwrOnSeqDelay7 + lpModelInfo->m_nEvenPwrOnSeqDelay8 + lpModelInfo->m_nEvenPwrOnSeqDelay9 +
		lpModelInfo->m_nEvenPwrOnSeqDelay10;


	lpWorkInfo->m_nOffDelay[group][0] = lpModelInfo->m_nOddPwrOffSeqDelay1 + lpModelInfo->m_nOddPwrOffSeqDelay2 + lpModelInfo->m_nOddPwrOffSeqDelay3 +
		lpModelInfo->m_nOddPwrOffSeqDelay4 + lpModelInfo->m_nOddPwrOffSeqDelay5 + lpModelInfo->m_nOddPwrOffSeqDelay6 +
		lpModelInfo->m_nOddPwrOffSeqDelay7 + lpModelInfo->m_nOddPwrOffSeqDelay8 + lpModelInfo->m_nOddPwrOffSeqDelay9 +
		lpModelInfo->m_nOddPwrOffSeqDelay10;

	lpWorkInfo->m_nOffDelay[group][1] = lpModelInfo->m_nOddPwrOffSeqDelay1 + lpModelInfo->m_nOddPwrOffSeqDelay2 + lpModelInfo->m_nOddPwrOffSeqDelay3 +
		lpModelInfo->m_nOddPwrOffSeqDelay4 + lpModelInfo->m_nOddPwrOffSeqDelay5 + lpModelInfo->m_nOddPwrOffSeqDelay6 +
		lpModelInfo->m_nOddPwrOffSeqDelay7 + lpModelInfo->m_nOddPwrOffSeqDelay8 + lpModelInfo->m_nOddPwrOffSeqDelay9 +
		lpModelInfo->m_nOddPwrOffSeqDelay10;

}

void CCNS_AgingChamberDlg::Lf_setButtonEnable() {

	for (int grp = 0; grp < MAX_GROUP; grp++) {
		m_pBtnGroupSel[grp]->EnableWindow(TRUE);
	}

	m_cboActGrModelGroupList.EnableWindow(TRUE);
	m_cboActGrModelSelList.EnableWindow(TRUE);
	m_cboActGrPtnGroupSelList.EnableWindow(TRUE);

	m_btnActGrAgingStart.EnableWindow(TRUE);
	m_btnActGrAgingHold.EnableWindow(TRUE);
	m_btnActGrAgingEnd.EnableWindow(TRUE);
	m_btnActGrFusing.EnableWindow(TRUE);
}

void CCNS_AgingChamberDlg::Lf_setButtonDisable() {
	for (int grp = 0; grp < MAX_GROUP; grp++) {
		m_pBtnGroupSel[grp]->EnableWindow(FALSE);
	}

	m_cboActGrModelGroupList.EnableWindow(FALSE);
	m_cboActGrModelSelList.EnableWindow(FALSE);
	m_cboActGrPtnGroupSelList.EnableWindow(FALSE);

	m_btnActGrAgingStart.EnableWindow(FALSE);
	m_btnActGrAgingHold.EnableWindow(FALSE);
	m_btnActGrAgingEnd.EnableWindow(FALSE);
	m_btnActGrFusing.EnableWindow(FALSE);
}

void CCNS_AgingChamberDlg::Lf_setThreadStartStop(BOOL bStart) {
	int group;
	int sceMode = FALSE;

	group = m_pApp->m_actGroup;

	if (bStart == HOLD) {
		if (m_pApp->m_bThreadPtnRollingHold[group] == TRUE)
			m_pApp->m_bThreadPtnRollingHold[group] = FALSE;
		else
			m_pApp->m_bThreadPtnRollingHold[group] = TRUE;

		return;
	}

	// Thread 시작 Flag를 Set한다.
	//if(m_cboActGrPtnGroupSelList.GetCurSel()==0)	// 0 : SCENARIO Mode
	// 0 ~  (MAX_SCENARIO-1): SCENARIO Mode  20-12-22 시나리오 추가
	int selSceIdx = m_cboActGrPtnGroupSelList.GetCurSel();
	if (selSceIdx >= 0 && selSceIdx < MAX_SCENARIO)
		sceMode = TRUE;

	selSceIdx = selSceIdx >= MAX_SCENARIO ? 0 : selSceIdx;

	if (bStart == START) {
		// Pattern Scan(Interval) 시간을 가져온다.
		CString sdata;
		GetDlgItem(IDC_EDT_ACTGROUP_INTERVAL)->GetWindowText(sdata);

		lpWorkInfo->m_runScePatternScan[group] = (int)(_tstof(sdata) * 1000);

		// Scenario 정보를 가져온다. 20-12-22 시나리오 추가 [selSceIdx]
		m_pApp->m_bThreadPtnRollingHold[group] = FALSE;
		for (int step = 0; step < SCE_MAX_STEP; step++) {
			lpWorkInfo->m_runSceStepEnable[group][step] = lpModelInfo->m_nSceStepEnable[selSceIdx][step];
			lpWorkInfo->m_runSceAgingTime[group][step] = lpModelInfo->m_nSceAgingTime[selSceIdx][step];
			lpWorkInfo->m_runScePatternGroup[group][step] = lpModelInfo->m_sScePatternGroup[selSceIdx][step];

			lpWorkInfo->m_runSceSetVccMst[group][step] = lpModelInfo->m_fOddSceSetVcc[selSceIdx][step];
			lpWorkInfo->m_runSceSetVccSlv[group][step] = lpModelInfo->m_fEvenSceSetVcc[selSceIdx][step];

			lpWorkInfo->m_runSceSetVddMst[group][step] = lpModelInfo->m_fOddSceSetVdd[selSceIdx][step];
			lpWorkInfo->m_runSceSetVddSlv[group][step] = lpModelInfo->m_fEvenSceSetVdd[selSceIdx][step];

			lpWorkInfo->m_runSceSetVblMst[group][step] = lpModelInfo->m_fOddSceSetVbl[selSceIdx][step];
			lpWorkInfo->m_runSceSetVblSlv[group][step] = lpModelInfo->m_fEvenSceSetVbl[selSceIdx][step];

			lpWorkInfo->m_runSceSetDotCLKMst[group][step] = lpModelInfo->m_fOddSceSetDotClk[selSceIdx][step];
			lpWorkInfo->m_runSceSetDotCLKSlv[group][step] = lpModelInfo->m_fEvenSceSetDotClk[selSceIdx][step];

			lpWorkInfo->m_runSceSetOnOff[group][step] = lpModelInfo->m_nSceSetOnOff[selSceIdx][step];
			lpWorkInfo->m_runSceSetDelay[group][step] = lpModelInfo->m_nSceSetDelay[selSceIdx][step];
		}
	}

	// 해당 Group의 Thread를 시작하고 Scenario mode를 설정한다.
	m_pApp->m_bThreadStartGroup[group] = bStart;
	m_pApp->m_bScenarioModeGroup[group] = sceMode;
}

void CCNS_AgingChamberDlg::Lf_setActiveStaticInfo(int group) {
	m_sttActGrModelName.SetWindowText(lpSystemInfo->m_sLastModelName[group]);

	/////////////////////////////////////////////////////////////////////////////
	m_sttActGrAgingStatus.SetWindowText(_T(""));

	/////////////////////////////////////////////////////////////////////////////
	CString sGrp;
	sGrp.Format(_T("%c"), group + _T('A'));
	m_sttActGrAgingGroupDisp.SetWindowText(sGrp);

	/////////////////////////////////////////////////////////////////////////////
//imsi	CString sTitle;
//imsi	sTitle.Format(_T("  %s Group Operation"), sGrp);
//imsi	m_sttMaOperationTitle.SetWindowText(sTitle);

//imsi	sTitle.Format(_T("  %s Group Sensing Information"), sGrp);
//imsi	m_sttMaSensingInfoTitle.SetWindowText(sTitle);

	/////////////////////////////////////////////////////////////////////////////
	Lf_setModelAgingTimeText();
}

BOOL CCNS_AgingChamberDlg::Lf_setAgingGroupSTARTInfo() {
	int group;

	group = m_pApp->m_actGroup;

	// Start시 Error 상태를 Clear한다.
	ZeroMemory(lpWorkInfo->m_nChStatusOld, sizeof(lpWorkInfo->m_nChStatusOld));

	// 선택된 모델 정보로 MC를 진행한다.
	Lf_setActiveModelChange(group);

	out_stick[group] = GetTickCount64();

	return TRUE;
}

void CCNS_AgingChamberDlg::OnBnClickedBtnStart() {
	BOOL canAlarmInit;

	CMessageError errDlg;
	//	COpenCheckResult opDlg;
	int grp = m_pApp->m_actGroup;
	CString skey = _T("");

	if (lpWorkInfo->m_nGroupStatus[grp] == AGING_ERROR) {
		errDlg.m_strEMessage.Format(_T("'GROUP-%c' ERROR. Can Not Start Aging !!"), grp + 'A');
		errDlg.DoModal();
		return;
	}

	Lf_setButtonDisable();

	int t_info;
	CMessageQuestion msg_dlg;
	msg_dlg.m_strQMessage = _T("Do you want use previous aging time?");
	msg_dlg.m_strLButton = _T("CONTINUE");
	msg_dlg.m_strRButton = _T("RESET");
	t_info = msg_dlg.DoModal();

	if (t_info == IDOK) {
		m_pApp->Gf_writeMLog(_T("[Aging Start]"), _T("Previous Time"));

		m_pApp->m_pCommand->Gf_setAgingSTART(grp);

		m_bPreviousFlag[grp] = TRUE;

		skey.Format(_T("LAST_TIMEOUT_%c"), (grp + 'A'));
		Read_SysIniFile(_T("SYSTEM"), skey, (int*)&lpWorkInfo->m_nAgingTimeOut[grp]);
		//TRACE("(int*)&lpWorkInfo->m_nAgingTimeOut[%d] = %d \r\n", grp, lpWorkInfo->m_nAgingTimeOut[grp]);

		/*알람 설정 남은 시간 ini에서 읽어오기 추가*/
		for (size_t i = 0; i < MAX_ALARM; i++) {
			skey.Format(_T("LAST_ALARM_TIMEOUT_%c_%d"), (grp + 'A'), i);
			Read_SysIniFile(_T("SYSTEM"), skey, (int*)&lpWorkInfo->m_nAlarmTimeOut[grp][i]);
		}

		skey.Format(_T("LAST_SCENARIO_INDEX_%c"), (grp + 'A'));
		Read_SysIniFile(_T("SYSTEM"), skey, (int*)&lpWorkInfo->m_nScenarioIndex[grp]);
		//TRACE("(int*)&lpWorkInfo->m_nScenarioIndex[%d] = %d \r\n", grp, lpWorkInfo->m_nScenarioIndex[grp]);

		skey.Format(_T("LAST_SCENARIO_TIMEOUT_%c"), (grp + 'A'));
		Read_SysIniFile(_T("SYSTEM"), skey, (int*)&lpWorkInfo->m_nScenarioTimeOut[grp]);
		//TRACE("(int*)&lpWorkInfo->m_nScenarioTimeOut[%d] = %d \r\n", grp, lpWorkInfo->m_nScenarioTimeOut[grp]);

		lpWorkInfo->m_nAgingTotalTime[grp] = lpModelInfo->m_nAgingTotalTime;

		for (size_t i = 0; i < MAX_ALARM; i++) {
			lpWorkInfo->m_nAlarmTotalTime[grp][i] = lpModelInfo->m_nAlarmTotalTime[i];

			canAlarmInit = TRUE;
			for (int i = 0; i < MAX_GROUP; i++) {
				if (lpWorkInfo->m_nGroupStatus[i] == AGING_RUNNING) {
					canAlarmInit = FALSE;
				}
			}

			if (canAlarmInit == FALSE) {
				lpWorkInfo->m_nAlarmTimeOut[grp][i] = -1;
			}

			if (lpWorkInfo->m_nAlarmTimeOut[grp][i] == 0) {
				lpWorkInfo->m_nAlarmTimeOut[grp][i] = -1;
			}
		}

		m_pApp->m_nSceIndex[grp] = lpWorkInfo->m_nScenarioIndex[grp];
	} else {
		m_bPreviousFlag[grp] = FALSE;

		m_pApp->Gf_writeMLog(_T("[Aging Start]"), _T("Aging Time Reset"));
		m_pApp->m_pCommand->Gf_setAgingSTART(grp);
		lpWorkInfo->m_nAgingTotalTime[grp] = lpModelInfo->m_nAgingTotalTime;
		lpWorkInfo->m_nAgingTimeOut[grp] = lpModelInfo->m_nAgingTotalTime;

		/*알람 설정 시간 초기화 추가*/
		for (size_t i = 0; i < MAX_ALARM; i++) {
			long alarm_time = lpModelInfo->m_nAlarmTotalTime[i] == 0 ? -1 : lpModelInfo->m_nAlarmTotalTime[i];
			lpWorkInfo->m_nAlarmTotalTime[grp][i] = alarm_time;
			lpWorkInfo->m_nAlarmTimeOut[grp][i] = alarm_time;

			canAlarmInit = TRUE;
			for (int i = 0; i < MAX_GROUP; i++) {
				if (lpWorkInfo->m_nGroupStatus[i] == AGING_RUNNING) {
					canAlarmInit = FALSE;
				}
			}

			if (canAlarmInit == FALSE) {
				lpWorkInfo->m_nAlarmTimeOut[grp][i] = -1;
			}
		}

		m_pApp->m_nSceIndex[grp] = 0;
		lpWorkInfo->m_nAgingTimeSec[grp] = lpModelInfo->m_nAgingTotalTime * 60;
	}

	if (Lf_setAgingGroupSTARTInfo() == TRUE) {
		m_bSendSTART = TRUE;
	}
}

void CCNS_AgingChamberDlg::OnBnClickedBtnHold() {

	m_bSendHOLD = TRUE;
}

void CCNS_AgingChamberDlg::OnBnClickedBtnStop() {

	Lf_setButtonDisable();

	m_bSendEND = TRUE;
}

void CCNS_AgingChamberDlg::OnBnClickedBtnFusing() {

	Lf_setActiveModelChange(m_pApp->m_actGroup);

	Lf_setButtonDisable();
	m_bSendFUSING = TRUE;
}

void CCNS_AgingChamberDlg::Gf_loadScenarioPatternList(int group, CString ptnGroup, int* ssa_en, int* ssa_seton, int*  ssa_mode) {
	CString iniFileName, skey, ptnName;
	int ptn_Index = 0;

	iniFileName.Format(_T("%s\\%s.ptg"), PATH_PATTERN_GROUP, ptnGroup);

	if (ptnGroup == _T("SSA(10MS)")) {
		*ssa_en = TRUE;
		*ssa_seton = FALSE;
		*ssa_mode = SSA_MODE_10MS;
		ptn_Index = 2;
	}
	else if (ptnGroup == _T("SSA(30MS)")) {
		*ssa_en = TRUE;
		*ssa_seton = FALSE;
		*ssa_mode = SSA_MODE_30MS;
		ptn_Index = 2;
	}
	else {
		*ssa_en = FALSE;
		*ssa_seton = FALSE;
		*ssa_mode = SSA_MODE_NONE;

		while (true) {
			skey.Format(_T("%d"), ptn_Index);
			Read_ProfileString(iniFileName, _T("PATTERN LIST"), skey, &ptnName);
			if (ptnName.GetLength() == 0)	break;

			m_pApp->lpWorkInfo->m_runScePatternName[group][ptn_Index] = ptnName;
			ptn_Index++;
		}
		m_pApp->lpWorkInfo->m_runScePatternCount[group] = ptn_Index;
	}

	CString sdata;
	sdata.Format(_T("GROUP-%c   Pattern Group [%s]     Pattern Count [%d]"),
		(group + 'A'), ptnGroup, ptn_Index);
	m_pApp->Gf_writeMLog(_T("[AGING PATTERN INFO]"), sdata);
}

void CCNS_AgingChamberDlg::Gf_setAgingSSAStartStop(int group, int startstop) {
	CString ipAddr;

	for (int mainCh = 0; mainCh < MAX_MAIN; mainCh++) {
		if (startstop == ON) {
			if (lpWorkInfo->m_nMainSSAStatus[group][mainCh] == FALSE) {
				if (lpWorkInfo->m_nMainEthConnect[group][mainCh] == FALSE)
					continue;

				ipAddr.Format(_T("192.168.10.%d"), ((group * MAX_MAIN) + (mainCh + 1)));
				m_pApp->m_pCommand->Gf_setAgingSSAStartStop(ipAddr, ON);
			}
		} else {
			if (lpWorkInfo->m_nMainSSAStatus[group][mainCh] == ON) {
				if (lpWorkInfo->m_nMainEthConnect[group][mainCh] == FALSE)
					continue;

				ipAddr.Format(_T("192.168.10.%d"), ((group * 18) + (mainCh + 1)));
				m_pApp->m_pCommand->Gf_setAgingSSAStartStop(ipAddr, OFF);
			}
		}
	}
}

int CCNS_AgingChamberDlg::Lf_mainAgingStatusInfo(int group) {
	int chaCheck = 0;

	// 1. ERROR 상태가 가장 우선이다. 1CH이라도 Error 있으면 Error Return.

#if 0
	lpWorkInfo->m_nMainStatus[1][9] = AGING_ERROR;// B그룹 10번 보드가 에러라고 테스트해보자.
	lpWorkInfo->m_nChStatus[1][(9 * CH_OF_MAIN) + 0] = LIMIT_HIGH;
	lpWorkInfo->m_nChErrResult[1][(9 * CH_OF_MAIN) + 0] = LIMIT_HIGH;
	lpWorkInfo->m_nChErrName[1][(9 * CH_OF_MAIN) + 0] = 0;//vcc
	lpWorkInfo->m_nChErrValue[1][(9 * CH_OF_MAIN) + 0] = 5000;//5v
#endif

	for (int ma = 0; ma < MAX_MAIN; ma++) {
		if (lpWorkInfo->m_nMainStatus[group][ma] == AGING_ERROR) {
			lpWorkInfo->m_nGroupStatus[group] = AGING_ERROR;
			m_pApp->m_bThreadPtnRollingHold[group] = FALSE;
			chaCheck++;
		} else {
			//######################################################################################
			// 동작중에 error로 빠지고 나서 보드 조취 후에도 다시 running모드로 안빠진다. 
			// 그래서 이전 모드를 기억했다가 해당 그룹에 한개의 메인보드가 에러가 없을 경우 이전 모드로 셋팅한다. 
			if (chaCheck == 0) {
				if (lpWorkInfo->m_nGroupStatusOld[group] != lpWorkInfo->m_nGroupStatus[group])
					lpWorkInfo->m_nGroupStatus[group] = lpWorkInfo->m_nGroupStatusOld[group];
			}
		}
	}


	return AGING_READY;
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpChOnOff(int chIdx) {
	delayMs(100);

	int mainBoardIdx = chIdx / 4;
	int cnt = 0;

	int grp = m_pApp->m_actGroup;
	int ch = mainBoardIdx * 4;

	// 활성 그룹이 START 상태에서만 메인보드 OFF
	if (m_pApp->m_bThreadStartGroup[m_pApp->m_actGroup] == START) {
		m_pApp->m_pCommand->Gf_setPowerSequenceChannel(m_pApp->m_actGroup, mainBoardIdx, FALSE, NACK);
		int waitTime = m_pApp->m_pCommand->getPowerOffAckWaitTime();
		delayMs(waitTime);
	}

	// 채널 활성/비활성화
	Lf_setOpeChannelOnOff(chIdx);

	// 활성화된 채널 카운트
	for (size_t i = 0; i < 4; i++) {
		if (lpWorkInfo->m_bAgingOpeChInfo[grp][ch + i] == CH_ENABLE) {
			cnt++;
		}
	}

	// 활성 그룹이 START 상태에서 활성화된 채널이 1 이상이면 메인보드 ON
	if (cnt > 0 && m_pApp->m_bThreadStartGroup[m_pApp->m_actGroup] == START) {
		m_pApp->m_pCommand->Gf_setPowerSequenceChannel(m_pApp->m_actGroup, mainBoardIdx, TRUE, NACK);
	}
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh01() {

	//Lf_setOpeChannelOnOff(0);
	OnBnClickedBtnOpChOnOff(0);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh02() {

	//Lf_setOpeChannelOnOff(1);
	OnBnClickedBtnOpChOnOff(1);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh03() {

	//Lf_setOpeChannelOnOff(2);
	OnBnClickedBtnOpChOnOff(2);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh04() {

	//Lf_setOpeChannelOnOff(3);
	OnBnClickedBtnOpChOnOff(3);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh05() {

	//Lf_setOpeChannelOnOff(4);
	OnBnClickedBtnOpChOnOff(4);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh06() {

	//Lf_setOpeChannelOnOff(5);
	OnBnClickedBtnOpChOnOff(5);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh07() {

	//Lf_setOpeChannelOnOff(6);
	OnBnClickedBtnOpChOnOff(6);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh08() {

	//Lf_setOpeChannelOnOff(7);
	OnBnClickedBtnOpChOnOff(7);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh09() {

	//Lf_setOpeChannelOnOff(8);
	OnBnClickedBtnOpChOnOff(8);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh10() {

	//Lf_setOpeChannelOnOff(9);
	OnBnClickedBtnOpChOnOff(9);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh11() {

	//Lf_setOpeChannelOnOff(10);
	OnBnClickedBtnOpChOnOff(10);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh12() {

	//Lf_setOpeChannelOnOff(11);
	OnBnClickedBtnOpChOnOff(11);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh13() {

	//Lf_setOpeChannelOnOff(12);
	OnBnClickedBtnOpChOnOff(12);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh14() {

	//Lf_setOpeChannelOnOff(13);
	OnBnClickedBtnOpChOnOff(13);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh15() {

	//Lf_setOpeChannelOnOff(14);
	OnBnClickedBtnOpChOnOff(14);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh16() {

	//Lf_setOpeChannelOnOff(15);
	OnBnClickedBtnOpChOnOff(15);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh17() {

	//Lf_setOpeChannelOnOff(16);
	OnBnClickedBtnOpChOnOff(16);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh18() {

	//Lf_setOpeChannelOnOff(17);
	OnBnClickedBtnOpChOnOff(17);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh19() {

	//Lf_setOpeChannelOnOff(18);
	OnBnClickedBtnOpChOnOff(18);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh20() {

	//Lf_setOpeChannelOnOff(19);
	OnBnClickedBtnOpChOnOff(19);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh21() {

	//Lf_setOpeChannelOnOff(20);
	OnBnClickedBtnOpChOnOff(20);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh22() {

	//Lf_setOpeChannelOnOff(21);
	OnBnClickedBtnOpChOnOff(21);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh23() {

	//Lf_setOpeChannelOnOff(22);
	OnBnClickedBtnOpChOnOff(22);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh24() {

	//Lf_setOpeChannelOnOff(23);
	OnBnClickedBtnOpChOnOff(23);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh25() {

	//Lf_setOpeChannelOnOff(24);
	OnBnClickedBtnOpChOnOff(24);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh26() {

	//Lf_setOpeChannelOnOff(25);
	OnBnClickedBtnOpChOnOff(25);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh27() {

	//Lf_setOpeChannelOnOff(26);
	OnBnClickedBtnOpChOnOff(26);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh28() {

	//Lf_setOpeChannelOnOff(27);
	OnBnClickedBtnOpChOnOff(27);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh29() {

	//Lf_setOpeChannelOnOff(28);
	OnBnClickedBtnOpChOnOff(28);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh30() {

	//Lf_setOpeChannelOnOff(29);
	OnBnClickedBtnOpChOnOff(29);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh31() {

	//Lf_setOpeChannelOnOff(30);
	OnBnClickedBtnOpChOnOff(30);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh32() {

	//Lf_setOpeChannelOnOff(31);
	OnBnClickedBtnOpChOnOff(31);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh33() {

	//Lf_setOpeChannelOnOff(32);
	OnBnClickedBtnOpChOnOff(32);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh34() {

	//Lf_setOpeChannelOnOff(33);
	OnBnClickedBtnOpChOnOff(33);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh35() {

	//Lf_setOpeChannelOnOff(34);
	OnBnClickedBtnOpChOnOff(34);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh36() {

	//Lf_setOpeChannelOnOff(35);
	OnBnClickedBtnOpChOnOff(35);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh37() {

	//Lf_setOpeChannelOnOff(36);
	OnBnClickedBtnOpChOnOff(36);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh38() {

	//Lf_setOpeChannelOnOff(37);
	OnBnClickedBtnOpChOnOff(37);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh39() {

	//Lf_setOpeChannelOnOff(38);
	OnBnClickedBtnOpChOnOff(38);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnOpCh40() {

	//Lf_setOpeChannelOnOff(39);
	OnBnClickedBtnOpChOnOff(39);
}


void CCNS_AgingChamberDlg::OnBnClickedBtnViewErrorMsg() {
	CErrorHistoryView errHistroy;
	errHistroy.DoModal();
}


void CCNS_AgingChamberDlg::OnBnClickedBtnAlarmOff() {

	int status = 0, gr = 0;

	m_pApp->Gf_writeMLog(_T("[Alarm Reset]"), _T("Alarm Flag Reset"));
	lpWorkInfo->m_bAlarmOccur = FALSE;

	for (gr = 0; gr < MAX_GROUP; gr++) {
		if (lpWorkInfo->m_nGroupStatus[gr] == AGING_RUNNING)	status++;
	}

	///////////////////////////////////////////////////////////
	// 돌아가는 그룹이 없으면 빨간색. 하나라도 돌아가는 방이 있으면 녹색.
	if (status == 0) {
		m_pApp->m_pCommand->Gf_setLampStatus(TOWER_READY);
	} else {
		m_pApp->m_pCommand->Gf_setLampStatus(TOWER_RUNNING);
	}
}


void CCNS_AgingChamberDlg::Lf_updateLimitAlarm() {
	CString sevent, sdata;
	int ch = 0;
	CErrorMassgeView errMsg;

	for (int group = GROUP_A; group < MAX_GROUP; group++) {
		// Channel 상태 Update. /Normal/Error
		for (ch = 0; ch < MAX_CHANNEL; ch++) {
			if (lpWorkInfo->m_nChStatusOld[group][ch] != lpWorkInfo->m_nChStatus[group][ch]) {
				if (lpWorkInfo->m_nChStatus[group][ch] != LIMIT_NONE) {
					sevent.Format(_T("Aging Error [GROUP-%c  CH-%02d]"), (group + 'A'), (ch + 1));
					sdata.Format(_T("[%s %s] Set:%s  Measure:%s"),
						Lf_getMeasErrorName(lpWorkInfo->m_nChErrName[group][ch]),
						((lpWorkInfo->m_nChErrResult[group][ch] == LIMIT_HIGH) ? _T("High Limit") : _T("Low Limit")),
						Lf_getLimitSetValue(ch, lpWorkInfo->m_nChErrName[group][ch], lpWorkInfo->m_nChErrResult[group][ch]),
						Lf_getLimitErrValue(lpWorkInfo->m_nChErrName[group][ch], lpWorkInfo->m_nChErrValue[group][ch]));
					m_pApp->Gf_writeMLog(sevent, sdata);

					// Alarm을 발생 시키고, Log를 기록한다.
					if (lpWorkInfo->m_bAlarmOccur == FALSE) {
						lpWorkInfo->m_bAlarmOccur = TRUE;
						m_pApp->Gf_writeMLog(_T("[Alarm Log]"), sdata.GetBuffer(0));
						m_pApp->Gf_writeAlarmLog(_T("[Alarm Log]"), sdata.GetBuffer(0));
					}

					// ErrorMassgeView
					errMsg.DoModal();
				}
			}
		}
	}
	memcpy(lpWorkInfo->m_nChStatusOld, lpWorkInfo->m_nChStatus, sizeof(lpWorkInfo->m_nChStatusOld));
}


CString CCNS_AgingChamberDlg::Lf_getMeasErrorName(int errIdx) {
	CString retVal;

	if (errIdx == LIMIT_VCC)		return _T("VCC");
	if (errIdx == LIMIT_VDD)		return _T("VDD");
	if (errIdx == LIMIT_VBL)		return _T("VBL");
	if (errIdx == LIMIT_ICC)		return _T("ICC");
	if (errIdx == LIMIT_IDD)		return _T("IDD");
	if (errIdx == LIMIT_IBL)		return _T("IBL");

	return _T("");
}

CString CCNS_AgingChamberDlg::Lf_getLimitSetValue(int ch, int name, int res) {
	CString rdata;
	float fVolVal = -1;
	float fCurVal = -1;

	if (ch % CH_OF_MAIN) {
		if ((name == LIMIT_VCC) && (res == LIMIT_LOW))			fVolVal = lpModelInfo->m_fEvenLimitVccLow;		// VCC Low
		if ((name == LIMIT_VCC) && (res == LIMIT_HIGH))			fVolVal = lpModelInfo->m_fEvenLimitVccHigh;		// VCC High
		if ((name == LIMIT_ICC) && (res == LIMIT_LOW))			fCurVal = lpModelInfo->m_fEvenLimitIccLow;		// ICC Low
		if ((name == LIMIT_ICC) && (res == LIMIT_HIGH))			fCurVal = lpModelInfo->m_fEvenLimitIccHigh;		// ICC High
		if ((name == LIMIT_VDD) && (res == LIMIT_LOW))			fVolVal = lpModelInfo->m_fEvenLimitVddLow;		// VDD Low
		if ((name == LIMIT_VDD) && (res == LIMIT_HIGH))			fVolVal = lpModelInfo->m_fEvenLimitVddHigh;		// VDD High
		if ((name == LIMIT_IDD) && (res == LIMIT_LOW))			fCurVal = lpModelInfo->m_fEvenLimitIddLow;		// IDD Low
		if ((name == LIMIT_IDD) && (res == LIMIT_HIGH))			fCurVal = lpModelInfo->m_fEvenLimitIddHigh;		// IDD High
		if ((name == LIMIT_VBL) && (res == LIMIT_LOW))			fVolVal = lpModelInfo->m_fEvenLimitVblLow;		// VBL Low
		if ((name == LIMIT_VBL) && (res == LIMIT_HIGH))			fVolVal = lpModelInfo->m_fEvenLimitVblHigh;		// VBL High
		if ((name == LIMIT_IBL) && (res == LIMIT_LOW))			fCurVal = lpModelInfo->m_fEvenLimitIblLow;		// IBL Low
		if ((name == LIMIT_IBL) && (res == LIMIT_HIGH))			fCurVal = lpModelInfo->m_fEvenLimitIblHigh;		// IBL High
	} else {
		if ((name == LIMIT_VCC) && (res == LIMIT_LOW))			fVolVal = lpModelInfo->m_fOddLimitVccLow;		// VCC Low
		if ((name == LIMIT_VCC) && (res == LIMIT_HIGH))			fVolVal = lpModelInfo->m_fOddLimitVccHigh;		// VCC High
		if ((name == LIMIT_ICC) && (res == LIMIT_LOW))			fCurVal = lpModelInfo->m_fOddLimitIccLow;		// ICC Low
		if ((name == LIMIT_ICC) && (res == LIMIT_HIGH))			fCurVal = lpModelInfo->m_fOddLimitIccHigh;		// ICC High
		if ((name == LIMIT_VDD) && (res == LIMIT_LOW))			fVolVal = lpModelInfo->m_fOddLimitVddLow;		// VDD Low
		if ((name == LIMIT_VDD) && (res == LIMIT_HIGH))			fVolVal = lpModelInfo->m_fOddLimitVddHigh;		// VDD High
		if ((name == LIMIT_IDD) && (res == LIMIT_LOW))			fCurVal = lpModelInfo->m_fOddLimitIddLow;		// IDD Low
		if ((name == LIMIT_IDD) && (res == LIMIT_HIGH))			fCurVal = lpModelInfo->m_fOddLimitIddHigh;		// IDD High
		if ((name == LIMIT_VBL) && (res == LIMIT_LOW))			fVolVal = lpModelInfo->m_fOddLimitVblLow;		// VBL Low
		if ((name == LIMIT_VBL) && (res == LIMIT_HIGH))			fVolVal = lpModelInfo->m_fOddLimitVblHigh;		// VBL High
		if ((name == LIMIT_IBL) && (res == LIMIT_LOW))			fCurVal = lpModelInfo->m_fOddLimitIblLow;		// IBL Low
		if ((name == LIMIT_IBL) && (res == LIMIT_HIGH))			fCurVal = lpModelInfo->m_fOddLimitIblHigh;		// IBL High
	}

	if (fVolVal != -1)	rdata.Format(_T("%.2fV"), fVolVal);
	if (fCurVal != -1)	rdata.Format(_T("%.2fA"), fCurVal);

	return rdata;
}

CString CCNS_AgingChamberDlg::Lf_getLimitErrValue(int name, int val) {
	CString rdata;
	int   nVal = 0;
	float fVal = 0;

	if (name == LIMIT_VCC)		rdata.Format(_T("%.2fV"), (float)(val / 1000.0));
	if (name == LIMIT_ICC)		rdata.Format(_T("%.2fA"), (float)(val / 1000.0));
	if (name == LIMIT_VDD)		rdata.Format(_T("%.2fV"), (float)(val / 1000.0));
	if (name == LIMIT_IDD)		rdata.Format(_T("%.2fA"), (float)(val / 1000.0));
	if (name == LIMIT_VBL)		rdata.Format(_T("%.2fV"), (float)(val / 1000.0));
	if (name == LIMIT_IBL)		rdata.Format(_T("%.2fA"), (float)(val / 1000.0));

	return rdata;
}

void CCNS_AgingChamberDlg::OnBnClickedBtnSensorView() {

	CSensorView sensoDlg;

	sensoDlg.DoModal();
}

/* main board idx: 0~9, isOn: true-1 false-0 */
void CCNS_AgingChamberDlg::OnBnClickedBtnMainOnOff(int mainBoardIdx, BOOL onoff) {
	CString stitle, skey;

	int grp = m_pApp->m_actGroup;
	int ch = mainBoardIdx * 4;

	// 활성 그룹이 START 상태에서만 메인보드 ON/OFF
	if (m_pApp->m_bThreadStartGroup[m_pApp->m_actGroup] == START) {
		// 해당 메인보드 채널 전체 활성화
		for (size_t i = 0; i < 4; i++) {
			lpWorkInfo->m_bAgingOpeChInfo[grp][ch + i] = CH_ENABLE;
		}
		m_pApp->m_pCommand->Gf_setChannelEnableDisable(grp, ch, CH_ENABLE);

		// 메인보드 onoff
		delayMs(100);
		m_pApp->m_pCommand->Gf_setPowerSequenceChannel(m_pApp->m_actGroup, 0, onoff, NACK);

		int waitTime = m_pApp->m_pCommand->getPowerOffAckWaitTime();
		delayMs(waitTime);
	}

	// 해당 메인보드 채널 onoff에 따라 활성, 비활성화 및 ui Display
	for (size_t i = 0; i < 4; i++) {
		if (onoff == FALSE) {
			lpWorkInfo->m_bAgingOpeChInfo[grp][ch + i] = CH_DISABLE;
			m_pBtnOpChSet[ch + i]->SetIcon(AfxGetApp()->LoadIcon(IDI_ICON_DISABLE));
		} else {
			lpWorkInfo->m_bAgingOpeChInfo[grp][ch + i] = CH_ENABLE;
			m_pBtnOpChSet[ch + i]->SetIcon(AfxGetApp()->LoadIcon(IDI_ICON_ENABLE));
		}

		stitle.Format(_T("OPE_CH_INFO (GROUP-%c)"), 'A' + grp);
		skey.Format(_T("CH%d"), ch + i + 1);
		Write_SysIniFile(stitle, skey, lpWorkInfo->m_bAgingOpeChInfo[grp][ch + i]);
	}
	// 해당 메인보드 채널들 전체 활성/비활성화
	m_pApp->m_pCommand->Gf_setChannelEnableDisable(grp, ch, CH_DISABLE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOn01() {
	OnBnClickedBtnMainOnOff(0, TRUE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOn02() {
	OnBnClickedBtnMainOnOff(1, TRUE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOn03() {
	OnBnClickedBtnMainOnOff(2, TRUE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOn04() {
	OnBnClickedBtnMainOnOff(3, TRUE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOn05() {
	OnBnClickedBtnMainOnOff(4, TRUE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOn06() {
	OnBnClickedBtnMainOnOff(5, TRUE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOn07() {
	OnBnClickedBtnMainOnOff(6, TRUE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOn08() {
	OnBnClickedBtnMainOnOff(7, TRUE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOn09() {
	OnBnClickedBtnMainOnOff(8, TRUE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOn10() {
	OnBnClickedBtnMainOnOff(9, TRUE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOff01() {
	OnBnClickedBtnMainOnOff(0, FALSE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOff02() {
	OnBnClickedBtnMainOnOff(1, FALSE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOff03() {
	OnBnClickedBtnMainOnOff(2, FALSE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOff04() {
	OnBnClickedBtnMainOnOff(3, FALSE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOff05() {
	OnBnClickedBtnMainOnOff(4, FALSE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOff06() {
	OnBnClickedBtnMainOnOff(5, FALSE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOff07() {
	OnBnClickedBtnMainOnOff(6, FALSE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOff08() {
	OnBnClickedBtnMainOnOff(7, FALSE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOff09() {
	OnBnClickedBtnMainOnOff(8, FALSE);
}

void CCNS_AgingChamberDlg::OnBnClickedBtnMainOff10() {
	OnBnClickedBtnMainOnOff(9, FALSE);
}

BOOL CCNS_AgingChamberDlg::Lf_commAckCheck(int cmd, DWORD waitTime) {
	int ackCnt = 0;
	ULONGLONG sTick, eTick;
	int group = 0;
	BOOL bRet = FALSE;
	CString sdata = _T("");

	group = m_pApp->m_actGroup;
	sTick = ::GetTickCount64();

	while (true) {
		ackCnt = 0;
		for (int ma = 0; ma < MAX_MAIN; ma++) {
			if (lpWorkInfo->m_nMainEthConnect[group][ma] == FALSE) {
				ackCnt++;
				continue;
			}

			if (lpWorkInfo->m_nCommonCmdACK[ma] == TRUE) {
				ackCnt++;
			} else {
				sdata.Format(_T("Group-%c Main %02d. CMD : %02X Ack Check NG."), (group + 'A'), ma, cmd);
				m_pApp->Gf_writeMLog(_T("[Command]"), sdata.GetBuffer(0));
			}
		}

		// ACK Receive Check
		if (ackCnt == MAX_MAIN) {
			bRet = TRUE;
			break;
		}

		// Time Out Limit 체크
		eTick = ::GetTickCount64();

		if ((eTick - sTick) > waitTime)
			break;

		delayMs(100);
	}

	return bRet;
}

void CCNS_AgingChamberDlg::Lf_initDesing() {
	if (OPERATION_MODE == MODE_OP) {
		CRect rectUserId, rectModel, rectPtn, rectBmp;

		GetDlgItem(IDC_BTN_USER_ID)->GetWindowRect(rectUserId);
		ScreenToClient(rectUserId);

		GetDlgItem(IDC_BTN_MODEL_INFO)->GetWindowRect(rectModel);
		ScreenToClient(rectModel);

		GetDlgItem(IDC_BTN_PATTERN_INFO)->GetWindowRect(rectPtn);
		ScreenToClient(rectPtn);

		GetDlgItem(IDC_BTN_BMP_INFO)->GetWindowRect(rectBmp);
		ScreenToClient(rectBmp);

		GetDlgItem(IDC_BTN_USER_ID)->ShowWindow(FALSE);
		GetDlgItem(IDC_BTN_PATTERN_INFO)->ShowWindow(FALSE);
		GetDlgItem(IDC_BTN_BMP_INFO)->ShowWindow(FALSE);
		GetDlgItem(IDC_BTN_AUTO_FW)->ShowWindow(FALSE);
		GetDlgItem(IDC_STT_OPERATION_TIT)->ShowWindow(TRUE);

		GetDlgItem(IDC_STT_OPERATION_TIT)->MoveWindow(rectUserId);
		GetDlgItem(IDC_BTN_MODEL_INFO)->MoveWindow(rectModel);
		GetDlgItem(IDC_BTN_VIEW_ERROR_MSG)->MoveWindow(rectPtn);
		GetDlgItem(IDC_BTN_SYSTEM)->MoveWindow(rectBmp);
	}
}

void CCNS_AgingChamberDlg::Lf_checkOverTemp() {
	int tempHighStatus = 0;
	int allCheck = 0;

	for (int tp = 0; tp < (TEMP_POINT / 2); tp++) {
		float LimitHigh, tempValue;

		tempValue = lpWorkInfo->m_fTempReadVal[tp];
		LimitHigh = lpSystemInfo->m_fTempHighLimit;

		if (tempValue > LimitHigh) {
			tempHighStatus = 1;
			allCheck = 1;
			lpWorkInfo->m_nTempAlarmHighStatus = TRUE;

			if (tempHighStatus != lpWorkInfo->m_nTempHighStatus) {
				lpWorkInfo->m_nTempHighStatus = tempHighStatus;

				GetDlgItem(IDC_STT_DISPLAY_TEMP_ERROR)->SetWindowText(_T("High Limit"));

				// Alarm Log는 가장 먼저 발생한 Error에 대하여 1회만 기록한다.
				CString sdata;
				sdata.Format(_T("Temperature Over Limit. Ch[%d]  Limit[%.1f]  Read[%.1f]"), tp + 1, LimitHigh, tempValue);
				m_pApp->Gf_writeMLog(_T("[Alarm Log]"), sdata.GetBuffer(0));
				m_pApp->Gf_writeAlarmLog(_T("[Alarm Log]"), sdata.GetBuffer(0));

				m_pApp->m_pCommand->Gf_setLampStatus(TOWER_ERROR);
			}
		}
	}

	if (allCheck == 0)//온도가 정상 번위내로 들어오면.....
	{
		lpWorkInfo->m_nTempAlarmHighStatus = FALSE;
		lpWorkInfo->m_nTempHighStatus = 0;

		if ((lpWorkInfo->m_nTempAlarmLowStatus == FALSE) && (lpWorkInfo->m_nTempAlarmHighStatus == FALSE))
			GetDlgItem(IDC_STT_DISPLAY_TEMP_ERROR)->SetWindowText(_T(""));
	}
}

void CCNS_AgingChamberDlg::Lf_checkLowTemp() {
	int tempLowStatus = 0;
	int allCheck = 0;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	// Low 리밋체크는 에이징이 한그룹이라도 구동중이면서 모든 온도센서 채널이 한번이라도 설정 하한치 보다 올라갔으면 체크를 시작한다.
	if (m_bTempLowStartFlag == FALSE)	return;

	for (int tp = 0; tp < (TEMP_POINT / 2); tp++) {
		float LimitLow, tempValue;

		tempValue = lpWorkInfo->m_fTempReadVal[tp];

		LimitLow = lpSystemInfo->m_fTempLowLimit;

		if (tempValue < LimitLow) {
			tempLowStatus = 1;
			allCheck = 1;
			lpWorkInfo->m_nTempAlarmLowStatus = TRUE;

			if (tempLowStatus != lpWorkInfo->m_nTempLowStatus) {
				lpWorkInfo->m_nTempLowStatus = tempLowStatus;

				GetDlgItem(IDC_STT_DISPLAY_TEMP_ERROR)->SetWindowText(_T("Low Limit"));

				// Alarm Log는 가장 먼저 발생한 Error에 대하여 1회만 기록한다.
				CString sdata;
				sdata.Format(_T("Temperature Low Limit. Ch[%d]  Limit[%.1f]  Read[%.1f]"), tp + 1, LimitLow, tempValue);
				m_pApp->Gf_writeMLog(_T("[Alarm Log]"), sdata.GetBuffer(0));
				m_pApp->Gf_writeAlarmLog(_T("[Alarm Log]"), sdata.GetBuffer(0));
				m_pApp->m_pCommand->Gf_setLampStatus(TOWER_ERROR);
			}
		}
	}

	//온도가 정상 번위내로 들어오면.....
	if (allCheck != 0) return;

	lpWorkInfo->m_nTempAlarmLowStatus = FALSE;
	lpWorkInfo->m_nTempLowStatus = 0;

	if ((lpWorkInfo->m_nTempAlarmLowStatus == FALSE) && (lpWorkInfo->m_nTempAlarmHighStatus == FALSE))
		GetDlgItem(IDC_STT_DISPLAY_TEMP_ERROR)->SetWindowText(_T(""));
}

void CCNS_AgingChamberDlg::Lf_initTempFlag() {
	lpWorkInfo->m_nTempAlarmHighStatus = FALSE;
	lpWorkInfo->m_nTempHighStatus = 0;
	lpWorkInfo->m_nTempAlarmLowStatus = FALSE;
	lpWorkInfo->m_nTempLowStatus = 0;
	GetDlgItem(IDC_STT_DISPLAY_TEMP_ERROR)->SetWindowText(_T(""));
}

void CCNS_AgingChamberDlg::Lf_updateSocketConnectionInfo() {
	if (!m_pApp->m_pUDPSocket->GetIsConnected()) {
		CString sdata = _T("Try Reconnect");
		m_pApp->Gf_writeMLog(_T("[UDP]"), sdata.GetBuffer(0));

		m_pApp->Lf_initCreateUdpSocket();
	}
}

// 모델 콤보박스 선택
void CCNS_AgingChamberDlg::OnCbnSelchangeCboActgroupModelSelect() {
	CString groupName;
	GetDlgItem(IDC_CBO_ACTGROUP_MODELGROUP_LIST)->GetWindowText(groupName);

	CString modelName;
	GetDlgItem(IDC_CBO_ACTGROUP_MODEL_SELECT)->GetWindowText(modelName);

	m_pApp->Gf_loadModelInfo(groupName, modelName);

	// Pattern Group List 정보를 Load한다.
	Lf_loadCmbPtnGroupList(m_pApp->m_actGroup, lpSystemInfo->m_sLastPatternGroup[m_pApp->m_actGroup]);

	//Lf_updateGroupInfo(m_pApp->m_actGroup);

	Lf_setModelAgingTimeText();
}

BOOL CCNS_AgingChamberDlg::OnEraseBkgnd(CDC* pDC) {
	// 에이징 정보 배경 색 변경
	CRect rect;
	GetClientRect(&rect);
	CBrush myBrush(COLOR_BG); // dialog background color


	CBrush* pOld = pDC->SelectObject(&myBrush);
	BOOL bRes = pDC->PatBlt(0, 0, rect.Width(), rect.Height(), PATCOPY);
	pDC->SelectObject(pOld); // restore old brush

	return bRes; // CDialog::OnEraseBkgnd(pDC);
}

void CCNS_AgingChamberDlg::OnMouseHover(UINT nFlags, CPoint point) {
	CDialog::OnMouseHover(nFlags, point);

	//HBITMAP bitmap = (HBITMAP) ::LoadImage(m_pApp->GetInstanceHandle(), )
}


void CCNS_AgingChamberDlg::OnBnClickedButtonTest() {
	m_pApp->m_pUDPSocket->CloseSocket();
}

void CCNS_AgingChamberDlg::Lf_updateChannelOnOffInfo() {
	const int group = m_pApp->m_actGroup;

	for (int ch = 0; ch < MAX_CHANNEL; ch++) {
		const int main = ch / CH_OF_MAIN;
		if (lpWorkInfo->m_nMainEthConnect[group][main] == FALSE) {
			continue;
		}

		if(lpWorkInfo->m_bAgingOpeChInfo[group][ch] != lpWorkInfo->m_nChOnOffStatus[group][ch]) {
			lpWorkInfo->m_bAgingOpeChInfo[group][ch] = lpWorkInfo->m_nChOnOffStatus[group][ch];

			const int icon = lpWorkInfo->m_bAgingOpeChInfo[group][ch] == CH_ENABLE ? IDI_ICON_ENABLE : IDI_ICON_DISABLE;
			m_pBtnOpChSet[ch]->SetIcon(AfxGetApp()->LoadIcon(icon));
		}
	}
}

void CCNS_AgingChamberDlg::Lf_setModelAgingTimeText()
{
	CString sdata;
	sdata.Format(_T("%02d:%02d"), (lpModelInfo->m_nAgingTotalTime / 60), (lpModelInfo->m_nAgingTotalTime % 60));
	m_sttActGrAgingSetTimeVal.SetWindowText(sdata);
}
