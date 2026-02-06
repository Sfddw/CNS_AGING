#pragma once
#include "afxwin.h"
#include "afxcmn.h"
#include "afxext.h"

#define MAX_FILE_SIZE		1024*1024		// 최대 1M Buff 할당.

// CAutoFirmware 대화 상자입니다.

class CAutoFirmware : public CDialog {
	DECLARE_DYNAMIC(CAutoFirmware)

public:
	CAutoFirmware(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CAutoFirmware();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_AUTO_FIRMWARE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

	LPMODELINFO		lpModelInfo;
	LPSYSTEMINFO	lpSystemInfo;
	LPWORKINFO		lpWorkInfo;

	CStatic* m_pStaticVer[MAX_MAIN];
	CStatic* m_psttFpgaMst[MAX_MAIN];
	int				m_nSelGroup;
	CString			m_sFirmwareVersionInfo;
	BYTE* m_pFirmwareData;
	int				m_nFirmwareDataLen;
	int				m_nAckCommand;
	BOOL			m_bAckReceived;

	void		Lf_initBtnIcon();
	void		Lf_initLocalValue();
	void		Lf_initFontset();
	void		Lf_initColorBrush();

	void		Lf_disableButton();
	void		Lf_enableButton();

	void		Lf_clearVersionStatus();

	BOOL		Lf_checkGroupSelect();
	void		Lf_setCheckFwGroup(int group);

	void		Lf_loadFirmwareFile();
	void		Lf_readFirmwareFile(CString strFilePath);
	void		Lf_parseDataRecord(CString strRecord, BYTE* pData);

	void		Lf_readyInitialize();
	BOOL		Lf_firmwareDownloadStart(int group);
	BOOL		Lf_checkDownloadReady1(int group);
	BOOL		Lf_checkDownloadReady2(int group);
	BOOL		Lf_sendFirmwareFile(int group);
	BOOL		Lf_sendDownloadComplete(int group);
	void		Lf_readFirmwareVersion();

private:
	CFont mFont[FONT_IDX_MAX];
	CBrush mBrush[COLOR_IDX_MAX];

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnBnClickedBtnFwMain();
	afx_msg void OnBnClickedBtnFwFileload();
	afx_msg void OnBnClickedBtnFwStart();
	afx_msg void OnBnClickedBtnFwReadversion();
	afx_msg void OnBnClickedChkFwGroupall();
	afx_msg void OnBnClickedChkFwGroupa();
	afx_msg void OnBnClickedChkFwGroupb();
	afx_msg void OnBnClickedChkFwGroupc();
	afx_msg void OnBnClickedChkFwGroupd();
	afx_msg void OnBnClickedChkFwGroupe();
	afx_msg void OnBnClickedChkFwGroupf();

	CStatic m_sttFwTitle;
	CBitmapButton m_btnFwMain;
	CProgressCtrl m_progFwProgress;

	CStatic m_sttFwFileName;
	CStatic m_sttFwStatus;
	CStatic m_sttFwPercent;

	CGradientStatic m_sttFwFWOperation;
	CGradientStatic m_sttFwGROperation;
	CGradientStatic m_sttFwVersionInfo;

	CButton m_btnFwFileLoad;
	CButton m_btnFwStart;
	CButton m_btnFwReadVersion;
	CButton m_chkFwGroupALL;
	CButton m_chkFwGroupA;
	CButton m_chkFwGroupB;
	CButton m_chkFwGroupC;
	CButton m_chkFwGroupD;
	CButton m_chkFwGroupE;
	CButton m_chkFwGroupF;

	CString m_strEMessage;
	CComboBox m_cboTargetSel;

	int		m_nTarget;
	afx_msg void OnPaint();
};
