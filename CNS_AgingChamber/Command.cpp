// CCommand.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "T2CmdGen.h"
#include "Command.h"


// CCommand
IMPLEMENT_DYNAMIC(CCommand, CWnd)

CCommand::CCommand() {
	lpSystemInfo = m_pApp->GetSystemInfo();
	lpModelInfo = m_pApp->GetModelInfo();
	lpWorkInfo = m_pApp->GetWorkInfo();
}

CCommand::~CCommand() {}


BEGIN_MESSAGE_MAP(CCommand, CWnd)
END_MESSAGE_MAP()

int CCommand::getPowerOffAckWaitTime() {
	int wait_time = 0;

	if (wait_time < lpModelInfo->m_nOddPwrOffSeqDelay1) wait_time = lpModelInfo->m_nOddPwrOffSeqDelay1;
	if (wait_time < lpModelInfo->m_nOddPwrOffSeqDelay2) wait_time = lpModelInfo->m_nOddPwrOffSeqDelay2;
	if (wait_time < lpModelInfo->m_nOddPwrOffSeqDelay3) wait_time = lpModelInfo->m_nOddPwrOffSeqDelay3;
	if (wait_time < lpModelInfo->m_nOddPwrOffSeqDelay4) wait_time = lpModelInfo->m_nOddPwrOffSeqDelay4;
	if (wait_time < lpModelInfo->m_nOddPwrOffSeqDelay5) wait_time = lpModelInfo->m_nOddPwrOffSeqDelay5;
	if (wait_time < lpModelInfo->m_nOddPwrOffSeqDelay6) wait_time = lpModelInfo->m_nOddPwrOffSeqDelay6;
	if (wait_time < lpModelInfo->m_nOddPwrOffSeqDelay7) wait_time = lpModelInfo->m_nOddPwrOffSeqDelay7;
	if (wait_time < lpModelInfo->m_nOddPwrOffSeqDelay8) wait_time = lpModelInfo->m_nOddPwrOffSeqDelay8;
	if (wait_time < lpModelInfo->m_nOddPwrOffSeqDelay9) wait_time = lpModelInfo->m_nOddPwrOffSeqDelay9;
	if (wait_time < lpModelInfo->m_nOddPwrOffSeqDelay10) wait_time = lpModelInfo->m_nOddPwrOffSeqDelay10;

	if (wait_time < lpModelInfo->m_nEvenPwrOffSeqDelay1) wait_time = lpModelInfo->m_nEvenPwrOffSeqDelay1;
	if (wait_time < lpModelInfo->m_nEvenPwrOffSeqDelay2) wait_time = lpModelInfo->m_nEvenPwrOffSeqDelay2;
	if (wait_time < lpModelInfo->m_nEvenPwrOffSeqDelay3) wait_time = lpModelInfo->m_nEvenPwrOffSeqDelay3;
	if (wait_time < lpModelInfo->m_nEvenPwrOffSeqDelay4) wait_time = lpModelInfo->m_nEvenPwrOffSeqDelay4;
	if (wait_time < lpModelInfo->m_nEvenPwrOffSeqDelay5) wait_time = lpModelInfo->m_nEvenPwrOffSeqDelay5;
	if (wait_time < lpModelInfo->m_nEvenPwrOffSeqDelay6) wait_time = lpModelInfo->m_nEvenPwrOffSeqDelay6;
	if (wait_time < lpModelInfo->m_nEvenPwrOffSeqDelay7) wait_time = lpModelInfo->m_nEvenPwrOffSeqDelay7;
	if (wait_time < lpModelInfo->m_nEvenPwrOffSeqDelay8) wait_time = lpModelInfo->m_nEvenPwrOffSeqDelay8;
	if (wait_time < lpModelInfo->m_nEvenPwrOffSeqDelay9) wait_time = lpModelInfo->m_nEvenPwrOffSeqDelay9;
	if (wait_time < lpModelInfo->m_nEvenPwrOffSeqDelay10) wait_time = lpModelInfo->m_nEvenPwrOffSeqDelay10;

	return wait_time;
}

void CCommand::makeSystemFusingData(char* packet) {
	CString makePacket;
	CString stBuff = _T("");
	int nInterface = 0, nBitSwap = 0;
	float mClk = 0.0, m_fvol = 0.0;

	/******************************************************************	Odd Channel	***************************************************************************/
	if (lpModelInfo->m_nOddSignalPixel == PIXEL_SINGLE)		nInterface = 0;
	else if (lpModelInfo->m_nOddSignalPixel == PIXEL_DUAL)	nInterface = 1;
	else if (lpModelInfo->m_nOddSignalPixel == PIXEL_QUAD)	nInterface = 2;

	nBitSwap = (lpModelInfo->m_nOddBitSwap << 5);

	if (lpModelInfo->m_nOddSignalPixel == PIXEL_SINGLE)		mClk = lpModelInfo->m_fOddMainClock;
	if (lpModelInfo->m_nOddSignalPixel == PIXEL_DUAL)			mClk = (float)(lpModelInfo->m_fOddMainClock / 2.0);
	if (lpModelInfo->m_nOddSignalPixel == PIXEL_QUAD)			mClk = (float)(lpModelInfo->m_fOddMainClock / 4.0);

	stBuff.Format(_T("INFO"));																			makePacket.Append(stBuff);	// LCD Info				: INFO
	stBuff.Format(_T("%02X"), (nInterface | nBitSwap));												makePacket.Append(stBuff);	// Info MODE
	stBuff.Format(_T("%01X"), 0);																		makePacket.Append(stBuff);	// LCD Info Polarity	: 0
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddHorActive);											makePacket.Append(stBuff);	// LCD Info H-Active	: 3088
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddVerActive);											makePacket.Append(stBuff);	// LCD Info V-Active	: 1728
	stBuff.Format(_T("%06.2f"), mClk);																	makePacket.Append(stBuff);	// LCD Info M-CLK		: 86.72
	stBuff.Format(_T("%03d"), lpModelInfo->m_nOddHorWidth);												makePacket.Append(stBuff);	// LCD Info H-Width		: 32
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddHorFrontPorch);										makePacket.Append(stBuff);	// LCD Info H-FrontPorch: 48
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddHorBackPorch);											makePacket.Append(stBuff);	// LCD Info H-BackPorch	: 80
	stBuff.Format(_T("%03d"), lpModelInfo->m_nOddVerWidth);												makePacket.Append(stBuff);	// LCD Info V-Width		: 10
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddVerFrontPorch);										makePacket.Append(stBuff);	// LCD Info V-FrontPorch: 4
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddVerBackPorch);											makePacket.Append(stBuff);	// LCD Info V-BackPorch	: 38

	/******************************************************************	Even Channel	***************************************************************************/
	if (lpModelInfo->m_nEvenSignalPixel == PIXEL_SINGLE)		nInterface = 0;
	else if (lpModelInfo->m_nEvenSignalPixel == PIXEL_DUAL)	nInterface = 1;
	else if (lpModelInfo->m_nEvenSignalPixel == PIXEL_QUAD)	nInterface = 2;
	nBitSwap = (lpModelInfo->m_nEvenBitSwap << 5);

	if (lpModelInfo->m_nEvenSignalPixel == PIXEL_SINGLE)		mClk = lpModelInfo->m_fEvenMainClock;
	if (lpModelInfo->m_nEvenSignalPixel == PIXEL_DUAL)			mClk = (float)(lpModelInfo->m_fEvenMainClock / 2.0);
	if (lpModelInfo->m_nEvenSignalPixel == PIXEL_QUAD)			mClk = (float)(lpModelInfo->m_fEvenMainClock / 4.0);
	stBuff.Format(_T("INFO"));																			makePacket.Append(stBuff);	// LCD Info				: INFO
	stBuff.Format(_T("%02X"), (nInterface | nBitSwap));												makePacket.Append(stBuff);	// Info MODE
	stBuff.Format(_T("%01X"), 0);																		makePacket.Append(stBuff);	// LCD Info Polarity	: 0
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenHorActive);											makePacket.Append(stBuff);	// LCD Info H-Active	: 3088
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenVerActive);											makePacket.Append(stBuff);	// LCD Info V-Active	: 1728
	stBuff.Format(_T("%06.2f"), mClk);																	makePacket.Append(stBuff);	// LCD Info M-CLK		: 86.72
	stBuff.Format(_T("%03d"), lpModelInfo->m_nEvenHorWidth);											makePacket.Append(stBuff);	// LCD Info H-Width		: 32
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenHorFrontPorch);										makePacket.Append(stBuff);	// LCD Info H-FrontPorch: 48
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenHorBackPorch);										makePacket.Append(stBuff);	// LCD Info H-BackPorch	: 80
	stBuff.Format(_T("%03d"), lpModelInfo->m_nEvenVerWidth);											makePacket.Append(stBuff);	// LCD Info V-Width		: 10
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenVerFrontPorch);										makePacket.Append(stBuff);	// LCD Info V-FrontPorch: 4
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenVerBackPorch);										makePacket.Append(stBuff);	// LCD Info V-BackPorch	: 38

	/******************************************************************	Odd Channel	***************************************************************************/
	stBuff.Format(_T("%01d"), lpModelInfo->m_nOddSignalType);											makePacket.Append(stBuff);	// Signal Type			: LVDS
	stBuff.Format(_T("%01d"), lpModelInfo->m_nOddSignalBit);											makePacket.Append(stBuff);	// Signal Bit			: 8Bit
	stBuff.Format(_T("%01d"), lpModelInfo->m_nOddSignalPixel);											makePacket.Append(stBuff);	// Pixel Type			: QUAD	(0:Single, 2:Dual, 3:Quad)
	stBuff.Format(_T("%01d"), lpModelInfo->m_nOddOddEvenSel);											makePacket.Append(stBuff);	// Odd Even Sel
	stBuff.Format(_T("%01d"), lpModelInfo->m_nOddLvdsRsSel);											makePacket.Append(stBuff);	// Lvds Rs Select
	stBuff.Format(_T("%01d"), lpModelInfo->m_nMstDpModuleSet);											makePacket.Append(stBuff);	// DP Module Set 30Hz Or 60Hz

	/******************************************************************	Even Channel	***************************************************************************/
	stBuff.Format(_T("%01d"), lpModelInfo->m_nEvenSignalType);											makePacket.Append(stBuff);	// Signal Type			: LVDS
	stBuff.Format(_T("%01d"), lpModelInfo->m_nEvenSignalBit);											makePacket.Append(stBuff);	// Signal Bit			: 8Bit
	stBuff.Format(_T("%01d"), lpModelInfo->m_nEvenSignalPixel);											makePacket.Append(stBuff);	// Pixel Type			: QUAD	(0:Single, 2:Dual, 3:Quad)
	stBuff.Format(_T("%01d"), lpModelInfo->m_nEvenOddEvenSel);											makePacket.Append(stBuff);	// Odd Even Sel
	stBuff.Format(_T("%01d"), lpModelInfo->m_nEvenLvdsRsSel);											makePacket.Append(stBuff);	// Lvds Rs Select
	stBuff.Format(_T("%01d"), lpModelInfo->m_nSlvDpModuleSet);											makePacket.Append(stBuff);	// DP Module Set 30Hz Or 60Hz

	/******************************************************************	Odd Channel	***************************************************************************/
	m_fvol = (float)(lpModelInfo->m_fOddVoltVcc + lpModelInfo->m_fOddVoltVccOffset);
	stBuff.Format(_T("%05d"), (int)(m_fvol * 1000 + 0.5));													makePacket.Append(stBuff);	// Power VCC			: 3.3V
	m_fvol = (float)(lpModelInfo->m_fOddVoltVdd + lpModelInfo->m_fOddVoltVddOffset);
	stBuff.Format(_T("%05d"), (int)(m_fvol * 1000 + 0.5));													makePacket.Append(stBuff);	// Power VDD			: 20.0V
	m_fvol = (float)(lpModelInfo->m_fOddVoltVbl + lpModelInfo->m_fOddVoltVblOffset);
	stBuff.Format(_T("%05d"), (int)(m_fvol * 1000 + 0.5));													makePacket.Append(stBuff);	// Power VBL			: 20.0V

	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fOddLimitVccLow * 1000 + 0.5));							makePacket.Append(stBuff);	// Limit VCC Low		: 1.0V
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fOddLimitVccHigh * 1000 + 0.5));							makePacket.Append(stBuff);	// Limit VCC High		: 5.0V
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fOddLimitVddLow * 1000 + 0.5));							makePacket.Append(stBuff);	// Limit VDD Low		: 15.0V
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fOddLimitVddHigh * 1000 + 0.5));							makePacket.Append(stBuff);	// Limit VDD High		: 24.0V
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fOddLimitVblLow * 1000 + 0.5));							makePacket.Append(stBuff);	// Limit VBL Low		: 15.0V
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fOddLimitVblHigh * 1000 + 0.5));							makePacket.Append(stBuff);	// Limit VBL High		: 24.0V

	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fOddLimitIccLow * 1000 + 0.5));							makePacket.Append(stBuff);	// Limit ICC Low		: 0mA
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fOddLimitIccHigh * 1000 + 0.5));							makePacket.Append(stBuff);	// Limit ICC High		: 2000mA
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fOddLimitIddLow * 1000 + 0.5));							makePacket.Append(stBuff);	// Limit IDD Low		: 0mA
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fOddLimitIddHigh * 1000 + 0.5));							makePacket.Append(stBuff);	// Limit IDD High		: 2500mA
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fOddLimitIblLow * 1000 + 0.5));							makePacket.Append(stBuff);	// Limit IBL Low		: 0mA
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fOddLimitIblHigh * 1000 + 0.5));							makePacket.Append(stBuff);	// Limit IBL High		: 2500mA

	/******************************************************************	Even Channel	***************************************************************************/
	m_fvol = (float)(lpModelInfo->m_fEvenVoltVcc + lpModelInfo->m_fEvenVoltVccOffset);
	stBuff.Format(_T("%05d"), (int)(m_fvol * 1000 + 0.5));													makePacket.Append(stBuff);	// Power VCC			: 3.3V
	m_fvol = (float)(lpModelInfo->m_fEvenVoltVdd + lpModelInfo->m_fEvenVoltVddOffset);
	stBuff.Format(_T("%05d"), (int)(m_fvol * 1000 + 0.5));													makePacket.Append(stBuff);	// Power VDD			: 20.0V
	m_fvol = (float)(lpModelInfo->m_fEvenVoltVbl + lpModelInfo->m_fEvenVoltVblOffset);
	stBuff.Format(_T("%05d"), (int)(m_fvol * 1000 + 0.5));													makePacket.Append(stBuff);	// Power VBL			: 20.0V

	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fEvenLimitVccLow * 1000 + 0.5));							makePacket.Append(stBuff);	// Limit VCC Low		: 1.0V
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fEvenLimitVccHigh * 1000 + 0.5));						makePacket.Append(stBuff);	// Limit VCC High		: 5.0V
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fEvenLimitVddLow * 1000 + 0.5));							makePacket.Append(stBuff);	// Limit VDD Low		: 15.0V
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fEvenLimitVddHigh * 1000 + 0.5));						makePacket.Append(stBuff);	// Limit VDD High		: 24.0V
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fEvenLimitVblLow * 1000 + 0.5));							makePacket.Append(stBuff);	// Limit VBL Low		: 15.0V
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fEvenLimitVblHigh * 1000 + 0.5));						makePacket.Append(stBuff);	// Limit VBL High		: 24.0V

	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fEvenLimitIccLow * 1000 + 0.5));							makePacket.Append(stBuff);	// Limit ICC Low		: 0mA
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fEvenLimitIccHigh * 1000 + 0.5));						makePacket.Append(stBuff);	// Limit ICC High		: 2000mA
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fEvenLimitIddLow * 1000 + 0.5));							makePacket.Append(stBuff);	// Limit IDD Low		: 0mA
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fEvenLimitIddHigh * 1000 + 0.5));						makePacket.Append(stBuff);	// Limit IDD High		: 2500mA
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fEvenLimitIblLow * 1000 + 0.5));							makePacket.Append(stBuff);	// Limit IBL Low		: 0mA
	stBuff.Format(_T("%05d"), (int)(lpModelInfo->m_fEvenLimitIblHigh * 1000 + 0.5));						makePacket.Append(stBuff);	// Limit IBL High		: 2500mA

	/******************************************************************	Odd Channel	***************************************************************************/
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOnSeqSel1);											makePacket.Append(stBuff);	// Power SEQ 1			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOnSeqSel2);											makePacket.Append(stBuff);	// Power SEQ 2			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOnSeqSel3);											makePacket.Append(stBuff);	// Power SEQ 3			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOnSeqSel4);											makePacket.Append(stBuff);	// Power SEQ 4			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOnSeqSel5);											makePacket.Append(stBuff);	// Power SEQ 5			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOnSeqSel6);											makePacket.Append(stBuff);	// Power SEQ 6			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOnSeqSel7);											makePacket.Append(stBuff);	// Power SEQ 2			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOnSeqSel8);											makePacket.Append(stBuff);	// Power SEQ 3			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOnSeqSel9);											makePacket.Append(stBuff);	// Power SEQ 4			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOnSeqSel10);										makePacket.Append(stBuff);	// Power SEQ 5			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOnSeqSel11);										makePacket.Append(stBuff);	// Power SEQ 6			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5

	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOnSeqDelay1);										makePacket.Append(stBuff);	// Power SEQ Delay 1	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOnSeqDelay2);										makePacket.Append(stBuff);	// Power SEQ Delay 2	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOnSeqDelay3);										makePacket.Append(stBuff);	// Power SEQ Delay 3	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOnSeqDelay4);										makePacket.Append(stBuff);	// Power SEQ Delay 4	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOnSeqDelay5);										makePacket.Append(stBuff);	// Power SEQ Delay 5	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOnSeqDelay6);										makePacket.Append(stBuff);	// Power SEQ Delay 1	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOnSeqDelay7);										makePacket.Append(stBuff);	// Power SEQ Delay 2	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOnSeqDelay8);										makePacket.Append(stBuff);	// Power SEQ Delay 3	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOnSeqDelay9);										makePacket.Append(stBuff);	// Power SEQ Delay 4	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOnSeqDelay10);										makePacket.Append(stBuff);	// Power SEQ Delay 5	: 0~9999ms

	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOffSeqSel1);										makePacket.Append(stBuff);	// Power SEQ 1			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOffSeqSel2);										makePacket.Append(stBuff);	// Power SEQ 2			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOffSeqSel3);										makePacket.Append(stBuff);	// Power SEQ 3			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOffSeqSel4);										makePacket.Append(stBuff);	// Power SEQ 4			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOffSeqSel5);										makePacket.Append(stBuff);	// Power SEQ 5			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOffSeqSel6);										makePacket.Append(stBuff);	// Power SEQ 6			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOffSeqSel7);										makePacket.Append(stBuff);	// Power SEQ 2			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOffSeqSel8);										makePacket.Append(stBuff);	// Power SEQ 3			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOffSeqSel9);										makePacket.Append(stBuff);	// Power SEQ 4			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOffSeqSel10);										makePacket.Append(stBuff);	// Power SEQ 5			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddPwrOffSeqSel11);										makePacket.Append(stBuff);	// Power SEQ 6			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5

	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOffSeqDelay1);										makePacket.Append(stBuff);	// Power SEQ Delay 1	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOffSeqDelay2);										makePacket.Append(stBuff);	// Power SEQ Delay 2	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOffSeqDelay3);										makePacket.Append(stBuff);	// Power SEQ Delay 3	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOffSeqDelay4);										makePacket.Append(stBuff);	// Power SEQ Delay 4	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOffSeqDelay5);										makePacket.Append(stBuff);	// Power SEQ Delay 5	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOffSeqDelay6);										makePacket.Append(stBuff);	// Power SEQ Delay 1	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOffSeqDelay7);										makePacket.Append(stBuff);	// Power SEQ Delay 2	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOffSeqDelay8);										makePacket.Append(stBuff);	// Power SEQ Delay 3	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOffSeqDelay9);										makePacket.Append(stBuff);	// Power SEQ Delay 4	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nOddPwrOffSeqDelay10);										makePacket.Append(stBuff);	// Power SEQ Delay 5	: 0~9999ms

	/******************************************************************	Even Channel	***************************************************************************/
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOnSeqSel1);										makePacket.Append(stBuff);	// Power SEQ 1			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOnSeqSel2);										makePacket.Append(stBuff);	// Power SEQ 2			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOnSeqSel3);										makePacket.Append(stBuff);	// Power SEQ 3			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOnSeqSel4);										makePacket.Append(stBuff);	// Power SEQ 4			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOnSeqSel5);										makePacket.Append(stBuff);	// Power SEQ 5			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOnSeqSel6);										makePacket.Append(stBuff);	// Power SEQ 6			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOnSeqSel7);										makePacket.Append(stBuff);	// Power SEQ 2			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOnSeqSel8);										makePacket.Append(stBuff);	// Power SEQ 3			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOnSeqSel9);										makePacket.Append(stBuff);	// Power SEQ 4			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOnSeqSel10);										makePacket.Append(stBuff);	// Power SEQ 5			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOnSeqSel11);										makePacket.Append(stBuff);	// Power SEQ 6			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5

	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOnSeqDelay1);										makePacket.Append(stBuff);	// Power SEQ Delay 1	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOnSeqDelay2);										makePacket.Append(stBuff);	// Power SEQ Delay 2	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOnSeqDelay3);										makePacket.Append(stBuff);	// Power SEQ Delay 3	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOnSeqDelay4);										makePacket.Append(stBuff);	// Power SEQ Delay 4	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOnSeqDelay5);										makePacket.Append(stBuff);	// Power SEQ Delay 5	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOnSeqDelay6);										makePacket.Append(stBuff);	// Power SEQ Delay 1	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOnSeqDelay7);										makePacket.Append(stBuff);	// Power SEQ Delay 2	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOnSeqDelay8);										makePacket.Append(stBuff);	// Power SEQ Delay 3	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOnSeqDelay9);										makePacket.Append(stBuff);	// Power SEQ Delay 4	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOnSeqDelay10);										makePacket.Append(stBuff);	// Power SEQ Delay 5	: 0~9999ms

	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOffSeqSel1);										makePacket.Append(stBuff);	// Power SEQ 1			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOffSeqSel2);										makePacket.Append(stBuff);	// Power SEQ 2			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOffSeqSel3);										makePacket.Append(stBuff);	// Power SEQ 3			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOffSeqSel4);										makePacket.Append(stBuff);	// Power SEQ 4			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOffSeqSel5);										makePacket.Append(stBuff);	// Power SEQ 5			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOffSeqSel6);										makePacket.Append(stBuff);	// Power SEQ 6			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOffSeqSel7);										makePacket.Append(stBuff);	// Power SEQ 2			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOffSeqSel8);										makePacket.Append(stBuff);	// Power SEQ 3			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOffSeqSel9);										makePacket.Append(stBuff);	// Power SEQ 4			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOffSeqSel10);										makePacket.Append(stBuff);	// Power SEQ 5			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenPwrOffSeqSel11);										makePacket.Append(stBuff);	// Power SEQ 6			: None Vcc Vdd Vbl Signal Inv Gpio0~Gpio5

	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOffSeqDelay1);										makePacket.Append(stBuff);	// Power SEQ Delay 1	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOffSeqDelay2);										makePacket.Append(stBuff);	// Power SEQ Delay 2	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOffSeqDelay3);										makePacket.Append(stBuff);	// Power SEQ Delay 3	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOffSeqDelay4);										makePacket.Append(stBuff);	// Power SEQ Delay 4	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOffSeqDelay5);										makePacket.Append(stBuff);	// Power SEQ Delay 5	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOffSeqDelay6);										makePacket.Append(stBuff);	// Power SEQ Delay 1	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOffSeqDelay7);										makePacket.Append(stBuff);	// Power SEQ Delay 2	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOffSeqDelay8);										makePacket.Append(stBuff);	// Power SEQ Delay 3	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOffSeqDelay9);										makePacket.Append(stBuff);	// Power SEQ Delay 4	: 0~9999ms
	stBuff.Format(_T("%04d"), lpModelInfo->m_nEvenPwrOffSeqDelay10);									makePacket.Append(stBuff);	// Power SEQ Delay 5	: 0~9999ms

	/******************************************************************	Odd Channel	***************************************************************************/
	stBuff.Format(_T("%01d"), lpModelInfo->m_nOddInvMode);												makePacket.Append(stBuff);	// Inverter Mode Internal or External
	stBuff.Format(_T("%01d"), lpModelInfo->m_nOddDimmingSelect);										makePacket.Append(stBuff);	// Dimming Select Analog or Digital
	stBuff.Format(_T("%03d"), lpModelInfo->m_nOddPwmFreq);												makePacket.Append(stBuff);	// PWM FREQ				: 120Hz
	stBuff.Format(_T("%03d"), lpModelInfo->m_nOddPwmDuty);												makePacket.Append(stBuff);	// PWM DUTY				: 80%
	stBuff.Format(_T("%02d"), lpModelInfo->m_nOddStringCount);											makePacket.Append(stBuff);	// LED String Count
	stBuff.Format(_T("%03d"), lpModelInfo->m_nOddStringCurrent);										makePacket.Append(stBuff);	// LED String Current
	m_fvol = (float)(lpModelInfo->m_fOddVoltVbr);
	stBuff.Format(_T("%05d"), (int)(m_fvol * 1000 + 0.5));													makePacket.Append(stBuff);	// Power VBR			: 5V Max

	/******************************************************************	Even Channel	***************************************************************************/
	stBuff.Format(_T("%01d"), lpModelInfo->m_nEvenInvMode);												makePacket.Append(stBuff);	// Inverter Mode Internal or External
	stBuff.Format(_T("%01d"), lpModelInfo->m_nEvenDimmingSelect);										makePacket.Append(stBuff);	// Dimming Select Analog or Digital
	stBuff.Format(_T("%03d"), lpModelInfo->m_nEvenPwmFreq);												makePacket.Append(stBuff);	// PWM FREQ				: 120Hz
	stBuff.Format(_T("%03d"), lpModelInfo->m_nEvenPwmDuty);												makePacket.Append(stBuff);	// PWM DUTY				: 80%
	stBuff.Format(_T("%02d"), lpModelInfo->m_nEvenStringCount);											makePacket.Append(stBuff);	// LED String Count
	stBuff.Format(_T("%03d"), lpModelInfo->m_nEvenStringCurrent);										makePacket.Append(stBuff);	// LED String Current
	m_fvol = (float)(lpModelInfo->m_fEvenVoltVbr);
	stBuff.Format(_T("%05d"), (int)(m_fvol * 1000 + 0.5));													makePacket.Append(stBuff);	// Power VBR			: 5V Max

	/******************************************************************	Odd Channel	***************************************************************************/
	stBuff.Format(_T("%01d"), lpModelInfo->m_nOddUserCableCheck);										makePacket.Append(stBuff);	// User Cable Check		: ON or OFF

	/******************************************************************	Even Channel	***************************************************************************/
	stBuff.Format(_T("%01d"), lpModelInfo->m_nEvenUserCableCheck);										makePacket.Append(stBuff);	// User Cable Check		: ON or OFF

	stBuff.Format(_T("%04d"), lpSystemInfo->m_nEthInitTime);											makePacket.Append(stBuff);	// Ethernet Reconnect Timer

	wchar_To_char(makePacket.GetBuffer(0), packet);
}

CString CCommand::makePGPatternString(int group, int ch, CString ptn_name) {
	CString fullpath;
	CString title;
	int nInterface = 0, nHorActive = 0, nVerActive = 0;

	CString groupName = lpSystemInfo->m_sLastModelGroup[group];
	CString modelName = lpSystemInfo->m_sLastModelName[group];
	fullpath.Format(_T("%s\\%s"), PATH_PATTERN_LOGICAL, ptn_name);

	title.Format(ch == 0 ? _T("MODEL_INFO_MASTER") : _T("MODEL_INFO_SLAVE"));

	Read_ModelFile(groupName, modelName, title, _T("SIGNAL_PIXEL"), &nInterface);
	Read_ModelFile(groupName, modelName, title, _T("HOR_ACTIVE"), &nHorActive);
	Read_ModelFile(groupName, modelName, title, _T("VER_ACTIVE"), &nVerActive);

	CString rtnString = CT2CmdGen::makeT2dataStrFromFile(fullpath);
	rtnString = CT2CmdGen::makeT2PatternStr(nInterface, rtnString, nHorActive, nVerActive);

#if 0
	CString evName;
	evName.Format(_T("%s_%s"), ptn_name, ch == 0 ? _T("M") : _T("S"));
	m_pApp->Gf_writeAlarmLog(evName, rtnString);
#endif

	return rtnString;
}

BOOL CCommand::Gf_setFusingSystemInfo(int grp) {
	BOOL bRet = FALSE;
	int length = 0;
	char szPacket[2048] = { 0, };

	makeSystemFusingData(szPacket);

	length = strlen(szPacket);

	bRet = m_pApp->udp_sendPacketUDPGroup(grp, TARGET_CTRL, 0, CMD_SET_FUSINGSYSTEMINFO, length, szPacket, ACK, 3000);
	return bRet;
}

BOOL CCommand::Gf_setGroupControlBoard(int grp) {
	BOOL bRet = FALSE;
	int length = 0, number = 0, ip_base = GRP_BOARD_IP;
	char szPacket[2048] = { 0, };
	CString ipaddr = _T("");

	ipaddr.Format(_T("192.168.10.%d"), (ip_base + grp));

	if (lpWorkInfo->m_nGrpEthConnect[grp] == FALSE)
		return TRUE;

	makeSystemFusingData(szPacket);

	length = strlen(szPacket);

	bRet = m_pApp->udp_sendPacketUDP(ipaddr, TARGET_GRP_CTRL, 0, CMD_SET_FUSING_GRP_CTRL_INFO, length, szPacket);
	return bRet;
}

BOOL CCommand::Gf_setPowerSequence(int grp, BOOL onoff, int ch, int bAck) {
	BOOL ret = FALSE;
	int length = 0;
	char szPacket[256] = { 0, };

	char szlog[1024] = { 0, };
	sprintf_s(szlog, "Group-%c", grp + 'A');
	if (onoff == ON) {
		m_pApp->Gf_writeMLog("[Power ON]", szlog);
	} else if (onoff == OFF) {
		m_pApp->Gf_writeMLog("[Power OFF]", szlog);

		// 파워 OFF 전 Black(방전) 패턴 출력 ( power off delay 1ms이상일 때)
		if (lpModelInfo->m_OddPwrOffDelay > 0) {
			Gf_setPGInfoPatternName(grp, _T("Black"));
			delayMs(lpModelInfo->m_OddPwrOffDelay);
		}
	}

	sprintf_s(szPacket, "%01d%01d", onoff, ch);
	length = strlen(szPacket);

	int waitTime = getPowerOffAckWaitTime();

	ret = m_pApp->udp_sendPacketUDPGroup(grp, TARGET_CTRL, 0, CMD_SET_POWERSEQUENCEONOFF, length, szPacket, bAck, 3000);

	return ret;
}

BOOL CCommand::Gf_setPowerSequenceChannel(int group, UINT ch, BOOL onoff, int bAck) {
#if 0
	BOOL ret = FALSE;
	int length = 0;
	int ip_base = 0;
	int grp = 0, ma = 0;
	char szPacket[256] = { 0, };
	CString ipaddr = _T("");

	ip_base = (group * MAX_MAIN) + 1;
	ma = ch / 4;

	if (lpWorkInfo->m_nMainEthConnect[group][ma] == FALSE)
		return ret;

	sprintf_s(szPacket, "%01d%01d", onoff, ch - (ma * 4));
	length = strlen(szPacket);

	ipaddr.Format(_T("192.168.10.%d"), (ip_base + ma));
	ret = m_pApp->udp_sendPacketUDP(ipaddr, TARGET_CTRL, 0, CMD_SET_POWERSEQUENCEONOFF, length, szPacket, bAck);

	return ret;
#else
	BOOL ret = FALSE;
	int length = 0;
	int ip_base = 0;
	int grp = 0;
	char szPacket[256] = { 0, };
	CString ipaddr = _T("");

	ip_base = (group * MAX_MAIN) + 1;

	if (lpWorkInfo->m_nMainEthConnect[group][ch] == FALSE)
		return ret;

	sprintf_s(szPacket, "%01d%01d", onoff, LCM_ALL);
	length = strlen(szPacket);

	ipaddr.Format(_T("192.168.10.%d"), (ip_base + ch));
	ret = m_pApp->udp_sendPacketUDP(ipaddr, TARGET_CTRL, 0, CMD_SET_POWERSEQUENCEONOFF, length, szPacket, bAck);

	return ret;
#endif
}

BOOL CCommand::Gf_setChannelEnableDisable(int group, int ch, BOOL onoff, int bAck) {
	BOOL ret = FALSE;
	int length = 0, grp = 0, ma = 0, ip_base = 0;
	char szPacket[256] = { 0, };
	CString ipaddr = _T("");

	ip_base = (group * MAX_MAIN) + 1;
	ma = ch / 4;

	if (lpWorkInfo->m_nMainEthConnect[group][ma] == FALSE)
		return ret;

	//해당 메인보드 채널들 전체 활성/비활성화
	sprintf_s(szPacket, "%01d%01d%01d%01d", lpWorkInfo->m_bAgingOpeChInfo[group][(ma * 4)], lpWorkInfo->m_bAgingOpeChInfo[group][(ma * 4) + 1], lpWorkInfo->m_bAgingOpeChInfo[group][(ma * 4) + 2], lpWorkInfo->m_bAgingOpeChInfo[group][(ma * 4) + 3]);
	length = strlen(szPacket);

	ipaddr.Format(_T("192.168.10.%d"), (ip_base + ma));
	ret = m_pApp->udp_sendPacketUDP(ipaddr, TARGET_CTRL, 0, CMD_SET_CH_ENABLE_DISABLE, length, szPacket);

	return ret;
}

BOOL CCommand::Gf_getAllPowerMeasure(int grp) {
	BOOL ret = FALSE;

	ret = m_pApp->udp_sendPacketUDPGroup(grp, TARGET_CTRL, 0, CMD_GET_ALLPOWERMEASURE, 0, NULL, NACK);

	return ret;
}

BOOL CCommand::Gf_setPGInfoPatternName(int group, CString ptn_name) {
	BOOL ret = FALSE;
	int length1 = 0, length2 = 0, length3 = 0, index = 0;
	char szPacketM[4096] = { 0, };
	char szPacketS[4096] = { 0, };
	char szPacket[4096 * 2] = { 0, };
	CString ptn_str, ptn_str2;

	ptn_name.MakeUpper();

	if (ptn_name.Mid(0, 3) == _T("BMP")) {
		index = _ttoi(ptn_name.Mid(4, 2).GetBuffer(0));
		m_pApp->m_pCommand->Gf_setBMPPatternDisplay(group, index);
	} else {
		ptn_str = makePGPatternString(group, PG_MASTER, ptn_name);
		wchar_To_char(ptn_str.GetBuffer(0), szPacketM);

		ptn_str2 = makePGPatternString(group, PG_SLAVE, ptn_name);
		wchar_To_char(ptn_str2.GetBuffer(0), szPacketS);

		length1 = strlen(szPacketM);
		length2 = strlen(szPacketS);

		memcpy(szPacket, szPacketM, length1);
		memcpy(&szPacket[length1], szPacketS, length2);
		length3 = strlen(szPacket);

		ret = m_pApp->udp_sendPacketUDPGroup(group, TARGET_CTRL, 0, CMD_SET_PGINFO, length3, szPacket, NACK);
	}

	return ret;
}

BOOL CCommand::Gf_setBMPPatternWriteAddr(int grp, int pgsel, int index) {
	BOOL ret = FALSE;
	int length;
	char szPacket[256] = { 0, };

	memset(lpWorkInfo->m_nRecvCmdACKCommon, 0, sizeof(lpWorkInfo->m_nRecvCmdACKCommon));

	// BMP Index가 -1이면 AMI또는 Logical을 선택하여 전송하는 것이다. 0번째에 Download하자.
	if (index == -1)	index = 0;

	if (pgsel == 0)
		sprintf_s(szPacket, "%02d%04d%04d", index, lpModelInfo->m_nOddHorActive, lpModelInfo->m_nOddVerActive);
	else
		sprintf_s(szPacket, "%02d%04d%04d", index, lpModelInfo->m_nEvenHorActive, lpModelInfo->m_nEvenVerActive);

	length = strlen(szPacket);

	ret = m_pApp->udp_sendPacketUDPGroup(grp, TARGET_CTRL, pgsel, CMD_SET_PG_BMP_WRITE_ADDR, length, szPacket);

	ULONGLONG sTick = ::GetTickCount64();
	delayMs(100);
	while (true) {
		int nAckCount = MAX_MAIN;

		for (int ma = 0; ma < MAX_MAIN; ma++) {
			if ((lpWorkInfo->m_nMainEthConnect[grp][ma] != 0) && (lpWorkInfo->m_nRecvCmdACKCommon[ma] == FALSE)) {
				nAckCount--;
			}
		}

		// 모든 Main에서 ACK가 전송 되었으면 Return TRUE
		if (nAckCount == MAX_MAIN) {
			ret = TRUE;
			break;
		}

		// ACK Wait Time Check
		ULONGLONG eTick = ::GetTickCount64();
		if ((eTick - sTick) > 3000) {
			return FALSE;
		}

		ProcessMessage();
	}

	return ret;
}

BOOL CCommand::Gf_setBMPPatternDisplay(int grp, int index) {
	BOOL ret = FALSE;
	int length = 0;
	CString sdata = _T(""), groupName = _T(""), modelName = _T("");
	char szPacket[256] = { 0, };
	int nMstHorActive = 0, nMstVerActive = 0, nSlvHorActive = 0, nSlvVerActive = 0;

	groupName = lpSystemInfo->m_sLastModelGroup[grp];
	modelName = lpSystemInfo->m_sLastModelName[grp];

	sdata.Format(_T("MODEL_INFO_MASTER"));
	Read_ModelFile(groupName, modelName, sdata, _T("HOR_ACTIVE"), &nMstHorActive);
	Read_ModelFile(groupName, modelName, sdata, _T("VER_ACTIVE"), &nMstVerActive);
	sdata.Format(_T("MODEL_INFO_SLAVE"));
	Read_ModelFile(groupName, modelName, sdata, _T("HOR_ACTIVE"), &nSlvHorActive);
	Read_ModelFile(groupName, modelName, sdata, _T("VER_ACTIVE"), &nSlvVerActive);

	sprintf_s(szPacket, "%02d%04d%04d%04d%04d", index, nMstHorActive, nMstVerActive, nSlvHorActive, nSlvVerActive);
	length = strlen(szPacket);

	//ret = m_pApp->tcp_sendPacketGroupTest(grp, TARGET_CTRL, 0, CMD_SET_PG_BMP_READ_ADDR, length, szPacket);
	ret = m_pApp->udp_sendPacketUDPGroup(grp, TARGET_CTRL, 0, CMD_SET_PG_BMP_READ_ADDR, length, szPacket, NACK);

	return ret;
}

BOOL CCommand::Gf_setBMPDownloadTarget(int grp, int target) {
	BOOL ret = FALSE;
	int length = 0;
	CString sdata = _T("");
	char szPacket[256] = { 0, };

	memset(lpWorkInfo->m_nRecvCmdACKCommon, 0, sizeof(lpWorkInfo->m_nRecvCmdACKCommon));
	sprintf_s(szPacket, "%01d", target);

	length = strlen(szPacket);

	//ret = m_pApp->tcp_sendPacketGroupTest(grp, TARGET_CTRL, 0, CMD_SET_PG_BMP_DOWNLOAD_TARGET, length, szPacket,ACK, 3000);
	ret = m_pApp->udp_sendPacketUDPGroup(grp, TARGET_CTRL, 0, CMD_SET_PG_BMP_DOWNLOAD_TARGET, length, szPacket, ACK, 3000);

	ULONGLONG sTick = ::GetTickCount64();
	delayMs(100);
	while (true) {
		int nAckCount = MAX_MAIN;

		for (int ma = 0; ma < MAX_MAIN; ma++) {
			if ((lpWorkInfo->m_nMainEthConnect[grp][ma] != 0) && (lpWorkInfo->m_nRecvCmdACKCommon[ma] == FALSE)) {
				nAckCount--;
			}
		}

		// 모든 Main에서 ACK가 전송 되었으면 Return TRUE
		if (nAckCount == MAX_MAIN) {
			m_pApp->Gf_writeMLog(_T("Ack Check"), _T("OK"));
			ret = TRUE;
			break;
		}

		// ACK Wait Time Check
		ULONGLONG eTick = ::GetTickCount64();
		if ((eTick - sTick) > 3000) {
			return FALSE;
		}

		ProcessMessage();
	}

	return ret;
}

BOOL CCommand::Gf_setAgingSTART(int grp) {
	BOOL ret = FALSE;
	int length = 0;
	char szPacket[256] = { 0, };

	sprintf_s(szPacket, "%01d", START);
	length = strlen(szPacket);

	ret = m_pApp->udp_sendPacketUDPGroup(grp, TARGET_CTRL, 0, CMD_SET_AGINGSTARTSTOP, length, szPacket);

	return ret;
}

BOOL CCommand::Gf_setAgingSTOP(int grp) {
	BOOL ret = FALSE;
	int length = 0;
	char szPacket[256] = { 0, };

	sprintf_s(szPacket, "%01d", STOP);
	length = strlen(szPacket);

	ret = m_pApp->udp_sendPacketUDPGroup(grp, TARGET_CTRL, 0, CMD_SET_AGINGSTARTSTOP, length, szPacket, NACK);
	return ret;
}

BOOL CCommand::Gf_getAgingStatus() {
	BOOL ret = FALSE;

	ret = m_pApp->udp_sendPacketUDP(BROADCAST_ALL, TARGET_CTRL, 0, CMD_GET_AGINGSTATUS, 0, NULL, NACK);

	return ret;
}

BOOL CCommand::Gf_setAgingSSAStartStopGroup(int group, BOOL onoff) {
	BOOL ret = FALSE;
	int length = 0;
	char szPacket[256] = { 0, };

	sprintf_s(szPacket, "%01d%05d", onoff, 100);	// 100은 100ms이다.
	length = strlen(szPacket);

	//ret = m_pApp->tcp_sendPacketGroupTest(group, TARGET_CTRL, 0, CMD_SET_SSA_START_STOP, length, szPacket,NACK);
	ret = m_pApp->udp_sendPacketUDPGroup(group, TARGET_CTRL, 0, CMD_SET_SSA_START_STOP, length, szPacket, NACK);

	return ret;
}

BOOL CCommand::Gf_setAgingSSAStartStopGroup_10ms(int group, BOOL onoff) {
	BOOL ret = FALSE;
	int length = 0;
	char szPacket[256] = { 0, };

	sprintf_s(szPacket, "%01d%05d", onoff, 6);
	length = strlen(szPacket);

	ret = m_pApp->udp_sendPacketUDPGroup(group, TARGET_CTRL, 0, CMD_SET_SSA_START_STOP, length, szPacket, NACK);

	return ret;
}

BOOL CCommand::Gf_setAgingSSAStartStopGroup_30ms(int group, BOOL onoff) {
	BOOL ret = FALSE;
	int length = 0;
	char szPacket[256] = { 0, };

	sprintf_s(szPacket, "%01d%05d", onoff, 2);
	length = strlen(szPacket);

	ret = m_pApp->udp_sendPacketUDPGroup(group, TARGET_CTRL, 0, CMD_SET_SSA_START_STOP, length, szPacket, NACK);

	return ret;
}

BOOL CCommand::Gf_setAgingSSAStartStop(CString ch, BOOL onoff) {
	BOOL ret = FALSE;
	int length = 0;
	char szPacket[256] = { 0, };
	CString ptn_str;

	sprintf_s(szPacket, "%01d%05d", onoff, 100);	// 100은 100ms이다.
	length = strlen(szPacket);

	//udp	ret = m_pApp->udp_sendPacketUDP(ch, TARGET_CTRL, 0, CMD_SET_SSA_START_STOP, length, szPacket,NACK);

	return ret;
}

BOOL CCommand::Gf_getAreYouReady(int grp) {
	BOOL bRet = FALSE;

	bRet = m_pApp->udp_sendPacketUDPGroup(grp, TARGET_CTRL, 0, CMD_GET_ARE_YOU_READY, 0, NULL, NACK);

	return bRet;
}

BOOL CCommand::Gf_setLampStatus(int status) {
	BOOL ret = FALSE;
	int length = 0;
	char szPacket[128] = { 0, };
	BYTE data = 0, lamp_fuc = 0;

	if (lpWorkInfo->m_nTLampConnect == FALSE)	return TRUE;

	if (status == TOWER_ERROR) {
		data = LAMP_RED | LAMP_BUZZER;
	}

	if (status == TOWER_READY) {
		data = LAMP_YELLOW;
		lamp_fuc = 0x01;
	}

	if (status == TOWER_RUNNING) {
		data = LAMP_GREEN;
	}

	if (status == TOWER_COMPLETE) {
		data = LAMP_YELLOW | LAMP_BUZZER;
	}

	sprintf_s(szPacket, "%02x%01d", data, lamp_fuc);
	length = strlen(szPacket);

	ret = m_pApp->udp_sendPacketUDP(TOWER_LAMP_IP, TARGET_GRP_CTRL, 0, CMD_SET_LAMP_STATUS, length, szPacket, NACK);

	return ret;
}

BOOL CCommand::Gf_initDDRMemory(int grp, int ch) {
	BOOL ret = FALSE;
	int length = 0;
	char szPacket[128] = { 0, };
	CString ptn_str;

	sprintf_s(szPacket, "%01d", ch);	// 100은 100ms이다.
	length = strlen(szPacket);

	ret = m_pApp->udp_sendPacketUDPGroup(grp, TARGET_CTRL, 0, CMD_SET_BMP_DDR_INIT, length, szPacket);

	return ret;
}

BOOL CCommand::Gf_setPower(int group, float mVcc, float mVdd, float mVbl, float sVcc, float sVdd, float sVbl) {
	BOOL ret = FALSE;
	int length = 0, setMstVcc, setMstVdd, setMstVbl, setSlvVcc, setSlvVdd, setSlvVbl;
	char szPacket[512] = { 0, };
	CString ipaddr = _T("");

	ipaddr.Format(_T("192.168.10.%d"), (GRP_BOARD_IP + group));

	setMstVcc = (int)((mVcc * 1000.0) + 0.5);
	setMstVdd = (int)((mVdd * 1000.0) + 0.5);
	setMstVbl = (int)((mVbl * 1000.0) + 0.5);
	setSlvVcc = (int)((sVcc * 1000.0) + 0.5);
	setSlvVdd = (int)((sVdd * 1000.0) + 0.5);
	setSlvVbl = (int)((sVbl * 1000.0) + 0.5);
	sprintf_s(szPacket, "%05d%05d%05d%05d%05d%05d", setMstVcc, setMstVdd, setMstVbl, setSlvVcc, setSlvVdd, setSlvVbl);
	length = strlen(szPacket);

	ret = m_pApp->udp_sendPacketUDP(ipaddr, TARGET_GRP_CTRL, 0, CMD_SET_POWER, length, szPacket);

	return ret;
}

void CCommand::makeDotClockData(int group, float mclk, float sclk, char* packet) {
	CString makePacket, sdata, groupName, modelName;
	float m_fClkMst = 0.0, m_fClkSlv = 0.0;
	int nInterface = 0;

	groupName = lpSystemInfo->m_sLastModelGroup[group];
	modelName = lpSystemInfo->m_sLastModelName[group];

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_MASTER"), _T("SIGNAL_PIXEL"), &nInterface);
	if (nInterface == PIXEL_SINGLE)		m_fClkMst = mclk;
	if (nInterface == PIXEL_DUAL)			m_fClkMst = (float)(mclk / 2.0);
	if (nInterface == PIXEL_QUAD)			m_fClkMst = (float)(mclk / 4.0);

	Read_ModelFile(groupName, modelName, _T("MODEL_INFO_SLAVE"), _T("SIGNAL_PIXEL"), &nInterface);
	if (nInterface == PIXEL_SINGLE)		m_fClkSlv = sclk;
	if (nInterface == PIXEL_DUAL)			m_fClkSlv = (float)(sclk / 2.0);
	if (nInterface == PIXEL_QUAD)			m_fClkSlv = (float)(sclk / 4.0);

	makePacket.Format(_T("DCLK%06.2fDCLK%06.2f"), m_fClkMst, m_fClkSlv);
	wchar_To_char(makePacket.GetBuffer(0), packet);
}

BOOL CCommand::Gf_setPGInfoDotClock(int grp, float mfreq, float sfreq) {
	BOOL ret = FALSE;
	int length = 0, cmp = 0;
	char szPacket[1024] = { 0, };

	makeDotClockData(grp, mfreq, sfreq, szPacket);

	length = strlen(szPacket);

	return m_pApp->udp_sendPacketUDPGroup(grp, TARGET_CTRL, 0, CMD_SET_PGINFO, length, szPacket);
}