
// CNS_AgingChamberDlg.h : 헤더 파일
//

#pragma once
#include "afxwin.h"
#include "afxcmn.h"


// CCNS_AgingChamberDlg 대화 상자
class CCNS_AgingChamberDlg : public CDialog {
	// 생성입니다.
public:
	CCNS_AgingChamberDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
	enum { IDD = IDD_CNS_AGINGCHAMBER_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	//	afx_msg LRESULT OnTcpReceive(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnUdpReceive(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnRs232Receive(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

protected:
	void	Lf_initFonts();
	void	Lf_initControlItems();
	void	Lf_initColorBrush();
	void	Lf_initValue();
	void	Lf_initButtonIcon();
	void	Lf_setOperationChannelOnOff(int ch, BOOL onoff);
	void	Lf_loadModelGroupList(int group, CString selModelGroup);
	void	Lf_loadCmbModelList(int group, CString selModelGroup, CString selModelName);
	void	Lf_loadCmbPtnGroupList(int group, CString selPatternGroup);
	void	Lf_updateGroupInfo(int group);
	void	Lf_setActiveModelInfoLoad(int group);
	void	Lf_setActiveStaticInfo(int group);
	void	Lf_updateAgingStatus();
	void	Lf_updatePowerValue();
	void	Lf_getMeasurePowerActiveGroup();
	void	Lf_getMeasurePower(int group);
	void	Lf_setOpeChannelOnOff(int ch, BOOL onoff);
	void	Lf_setOpeChannelOnOff(int ch);
	void	Lf_saveOpeChannelSet(int group);
	void	Lf_loadOpeChannelSet(int group);
	void	Lf_updateOpeChInfo(int group);
	void	Lf_updateRemainingTime();
	void	Lf_setOpeChannelEnable();
	void	Lf_updateEthConnectInfo();
	void	Lf_getAgingStatus();
	void	Lf_sendPacketSTART();
	void	Lf_sendPacketHOLD();
	void	Lf_sendPacketEND();
	void	Lf_sendPacketFUSING();
	void	Lf_setAgingSTART();
	void	Lf_setAgingEND();
	BOOL	Lf_setAgingFusing();
	BOOL	Lf_setSystemFusing();
	BOOL	Lf_setGroupCtrlBdFusing();
	void	Lf_setActiveModelChange(int group);
	void	Lf_setButtonEnable();
	void	Lf_setButtonDisable();
	void	Lf_setThreadStartStop(BOOL bStart);
	int		Lf_mainAgingStatusInfo(int group);
	BOOL	Lf_setAgingGroupSTARTInfo();
	void	Lf_updateTempeInfo(char* szpacket);
	void	Lf_getTemperature();
	void	Lf_writeTempLog();
	void	Lf_writePowerSensingLog();
	void	Lf_updateWorkingRatio(int group);
	BOOL	Lf_commAckCheck(int cmd, DWORD waitTime = ACK_WAIT_TIME);

	CString Lf_getMeasErrorName(int errIdx);
	CString Lf_getLimitSetValue(int ch, int name, int res);
	CString Lf_getLimitErrValue(int name, int val);
	void	Lf_updateLimitAlarm();
	void	Lf_initDesing();
	void	Lf_checkOverTemp();
	void	Lf_checkLowTemp();
	void	Lf_initTempFlag();

	void	Lf_updateSocketConnectionInfo();
	void	Lf_updateChannelOnOffInfo();

	void	Lf_setModelAgingTimeText();

protected:
	LPMODELINFO		lpModelInfo;
	LPSYSTEMINFO	lpSystemInfo;
	LPWORKINFO		lpWorkInfo;

	CButton* m_pBtnGroupSel[MAX_GROUP];
	CButton* m_pBtnOpChSet[MAX_CHANNEL];
	CStatic* m_pSttMeasInfoVolts[MAX_CHANNEL];
	CStatic* m_pSttMeasInfoAmp[MAX_CHANNEL];
	CStatic* m_pSttGroupSta[MAX_GROUP];
	CStatic* m_pSttTemperCh[12];
	CStatic* m_pSttTemperValue[12];
	int				m_nSttDlgCtrlVoltID[MAX_CHANNEL];
	int				m_nSttDlgCtrlAmpereID[MAX_CHANNEL];
	int				m_selectDispMode;
	int				m_nTempLogWriteMin;

private:
	CFont mFont[FONT_IDX_MAX];
	CBrush mBrush[COLOR_IDX_MAX];

	int		m_nMeasureCnt;
	int		m_nMeasureTestCnt;
	int		m_nTempCnt;
	int		m_nGrpBdCnt;

	ULONGLONG	m_nSTickSensingLog;
	ULONGLONG	m_nETickSensingLog;

	BOOL	m_bSendFUSING;
	BOOL	m_bSendSTART;
	BOOL	m_bSendTEST;
	BOOL	m_bSendHOLD;
	BOOL	m_bSendEND;
	BOOL	m_bSendEMERGENCY;

	BOOL	m_bTempCheckStartFlag;// 구동 시작 후 설정된 시간 내 설정된 온도로 올라가지 않으면 알람을 띄우기 위해 사용하는 플래그.
	BOOL	m_bOnOffFlag[MAX_GROUP];
	BOOL	m_bTempLowStartFlag;

public:
	enum SSA_MODE
	{
		SSA_MODE_NONE = 0,
		SSA_MODE_10MS,
		SSA_MODE_30MS
	};

	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnCbnSelchangeCboActgroupModelgroupList();
	afx_msg void OnBnClickedBtnGroupA();
	afx_msg void OnBnClickedBtnGroupB();
	afx_msg void OnBnClickedBtnGroupC();
	afx_msg void OnBnClickedBtnGroupD();
	afx_msg void OnBnClickedBtnGroupE();
	afx_msg void OnBnClickedBtnGroupF();
	afx_msg void OnBnClickedBtnUserId();
	afx_msg void OnBnClickedBtnModelInfo();
	afx_msg void OnBnClickedBtnPatternInfo();
	afx_msg void OnBnClickedBtnBmpInfo();
	afx_msg void OnBnClickedBtnAutoFw();
	afx_msg void OnBnClickedBtnSystem();
	afx_msg void OnBnClickedBtnMeasureVcc();
	afx_msg void OnBnClickedBtnMeasureVdd();
	afx_msg void OnBnClickedBtnMeasureVbl();
	afx_msg void OnBnClickedBtnAllOn();
	afx_msg void OnBnClickedBtnAllOff();
	afx_msg void OnBnClickedBtnOpChSave();
	afx_msg void OnBnClickedBtnFusing();
	afx_msg void OnBnClickedBtnStart();
	afx_msg void OnBnClickedBtnHold();
	afx_msg void OnBnClickedBtnStop();
	afx_msg void OnBnClickedBtnOpChOnOff(int chIdx);
	afx_msg void OnBnClickedBtnOpCh01();
	afx_msg void OnBnClickedBtnOpCh02();
	afx_msg void OnBnClickedBtnOpCh03();
	afx_msg void OnBnClickedBtnOpCh04();
	afx_msg void OnBnClickedBtnOpCh05();
	afx_msg void OnBnClickedBtnOpCh06();
	afx_msg void OnBnClickedBtnOpCh07();
	afx_msg void OnBnClickedBtnOpCh08();
	afx_msg void OnBnClickedBtnOpCh09();
	afx_msg void OnBnClickedBtnOpCh10();
	afx_msg void OnBnClickedBtnOpCh11();
	afx_msg void OnBnClickedBtnOpCh12();
	afx_msg void OnBnClickedBtnOpCh13();
	afx_msg void OnBnClickedBtnOpCh14();
	afx_msg void OnBnClickedBtnOpCh15();
	afx_msg void OnBnClickedBtnOpCh16();
	afx_msg void OnBnClickedBtnOpCh17();
	afx_msg void OnBnClickedBtnOpCh18();
	afx_msg void OnBnClickedBtnOpCh19();
	afx_msg void OnBnClickedBtnOpCh20();
	afx_msg void OnBnClickedBtnOpCh21();
	afx_msg void OnBnClickedBtnOpCh22();
	afx_msg void OnBnClickedBtnOpCh23();
	afx_msg void OnBnClickedBtnOpCh24();
	afx_msg void OnBnClickedBtnOpCh25();
	afx_msg void OnBnClickedBtnOpCh26();
	afx_msg void OnBnClickedBtnOpCh27();
	afx_msg void OnBnClickedBtnOpCh28();
	afx_msg void OnBnClickedBtnOpCh29();
	afx_msg void OnBnClickedBtnOpCh30();
	afx_msg void OnBnClickedBtnOpCh31();
	afx_msg void OnBnClickedBtnOpCh32();
	afx_msg void OnBnClickedBtnOpCh33();
	afx_msg void OnBnClickedBtnOpCh34();
	afx_msg void OnBnClickedBtnOpCh35();
	afx_msg void OnBnClickedBtnOpCh36();
	afx_msg void OnBnClickedBtnOpCh37();
	afx_msg void OnBnClickedBtnOpCh38();
	afx_msg void OnBnClickedBtnOpCh39();
	afx_msg void OnBnClickedBtnOpCh40();
	afx_msg void OnDestroy();
	afx_msg void OnBnClickedBtnViewErrorMsg();
	afx_msg void OnBnClickedBtnExit();
	afx_msg void OnBnClickedBtnAlarmOff();
	afx_msg void OnBnClickedBtnSensorView();
	afx_msg void OnBnClickedBtnMainOnOff(int mainBoardIdx, BOOL onoff);
	afx_msg void OnBnClickedBtnMainOn01();
	afx_msg void OnBnClickedBtnMainOn02();
	afx_msg void OnBnClickedBtnMainOn03();
	afx_msg void OnBnClickedBtnMainOn04();
	afx_msg void OnBnClickedBtnMainOn05();
	afx_msg void OnBnClickedBtnMainOn06();
	afx_msg void OnBnClickedBtnMainOn07();
	afx_msg void OnBnClickedBtnMainOn08();
	afx_msg void OnBnClickedBtnMainOn09();
	afx_msg void OnBnClickedBtnMainOn10();
	afx_msg void OnBnClickedBtnMainOff01();
	afx_msg void OnBnClickedBtnMainOff02();
	afx_msg void OnBnClickedBtnMainOff03();
	afx_msg void OnBnClickedBtnMainOff04();
	afx_msg void OnBnClickedBtnMainOff05();
	afx_msg void OnBnClickedBtnMainOff06();
	afx_msg void OnBnClickedBtnMainOff07();
	afx_msg void OnBnClickedBtnMainOff08();
	afx_msg void OnBnClickedBtnMainOff09();
	afx_msg void OnBnClickedBtnMainOff10();

	void	Gf_setAgingSSAStartStop(int group, int startstop);
	void	Gf_loadScenarioPatternList(int group, CString ptnGroup, int* ssa_en, int* ssa_seton, int* ssa_mode);

	CComboBox m_cboActGrModelGroupList;
	CComboBox m_cboActGrModelSelList;
	CComboBox m_cboActGrPtnGroupSelList;

	CStatic m_sttActGrModelName;
	CStatic m_sttActGrAgingStatus;
	CStatic m_sttActGrAgingSetTimeVal;
	CStatic m_sttActGrAgingGroupDisp;
	CStatic m_sttActGrAgingElapsTimeVal;
	CStatic m_sttActGrAgingRemainingTimeVal;

	CBitmapButton m_btnUserId;
	CBitmapButton m_btnModelinfo;
	CBitmapButton m_btnPtnInfo;
	CBitmapButton m_btnBmpInfo;
	CBitmapButton m_btnAutoFw;
	CBitmapButton m_btnSystemInfo;
	CBitmapButton m_btnErrorView;
	CBitmapButton m_btnExit;
	CBitmapButton m_btnAlarmOff;

	CButton m_btnActGrAgingStart;
	CButton m_btnActGrAgingHold;
	CButton m_btnActGrAgingEnd;
	CButton m_btnActGrFusing;

	CProgressCtrl m_progRuntime;
	CEdit m_edtActGrPtnScan;

	BOOL	m_bPreviousFlag[MAX_GROUP];
	ULONGLONG	out_stick[MAX_GROUP];
	afx_msg void OnCbnSelchangeCboActgroupModelSelect();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnMouseHover(UINT nFlags, CPoint point);
	//	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg void OnBnClickedButtonTest();
};
