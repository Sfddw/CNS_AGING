#pragma once


// CCommand

class CCommand : public CWnd {
	DECLARE_DYNAMIC(CCommand)

public:
	CCommand();
	virtual ~CCommand();

	/////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////
public:
	BOOL Gf_setBMPDownloadTarget(int grp, int target);
	BOOL Gf_setBMPPatternWriteAddr(int grp, int pgsel, int index);
	BOOL Gf_setBMPPatternDisplay(int grp, int index);
	BOOL Gf_setPGInfoPatternName(int grp, CString ptn_name);

	int  getPowerOffAckWaitTime();
	void makeSystemFusingData(char* packet);
	CString makePGPatternString(int group, int ch, CString ptn_name);
	void makeDotClockData(int group, float mclk, float sclk, char* packet);
	BOOL Gf_setFusingSystemInfo(int grp);
	BOOL Gf_setGroupControlBoard(int grp);
	BOOL Gf_setPowerSequence(int grp, BOOL onoff, int ch, int bAck = ACK);
	BOOL Gf_setPowerSequenceChannel(int grp, UINT ch, BOOL onoff, int bAck = ACK);
	BOOL Gf_getAllPowerMeasure(int grp);
	BOOL Gf_getAreYouReady(int grp);
	BOOL Gf_getAgingStatus();
	BOOL Gf_setLampStatus(int status);
	BOOL Gf_setAgingSTART(int grp);
	BOOL Gf_setAgingSTOP(int grp);
	BOOL Gf_setAgingSSAStartStopGroup(int grp, BOOL onoff);
	BOOL Gf_setAgingSSAStartStopGroup_10ms(int grp, BOOL onoff);
	BOOL Gf_setAgingSSAStartStopGroup_30ms(int grp, BOOL onoff);
	BOOL Gf_setAgingSSAStartStop(CString ch, BOOL onoff);
	BOOL Gf_initDDRMemory(int grp, int ch);
	BOOL Gf_setPower(int grp, float mVcc, float mVdd, float mVbl, float sVcc, float sVdd, float sVbl);
	BOOL Gf_setPGInfoDotClock(int grp, float mfreq, float sfreq);
	BOOL Gf_setChannelEnableDisable(int grp, int ch, BOOL onoff, int bAck = ACK);

protected:
	LPMODELINFO		lpModelInfo;
	LPSYSTEMINFO	lpSystemInfo;
	LPWORKINFO		lpWorkInfo;

	/////////////////////////////////////////////////////////////////////////

protected:
	DECLARE_MESSAGE_MAP()


};


