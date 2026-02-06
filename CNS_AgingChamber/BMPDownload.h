#pragma once

/////////////////////////////////////////////////////////////////////////////
// BMP File의 Download 정보를 가지고 있는 구조체
typedef struct _ST_BMPDOWNINFO_ {
	int				m_nBmpIndex;		// BMP파일이 저장될 Nand Flash의 Index 번호.
	int				m_nDesGroup;		// Packet이 전송될 도착지 Group.

	CString			m_sBmpFileName;		// BMP파일 이름
	CString			m_sBmpFilePath;		// BMP파일 Full Path & 파일이름
	int				m_nBmpFileSize;		// BMP파일 Size
	int				m_nLcmHActive;		// LCM의 Horizontal Active Size
	int				m_nLcmVActive;		// LCM의 Vertical Active Size
	CProgressCtrl* m_pProgress;		// Progress 상태Bar
	CStatic* m_nPercentage;
}BMPDOWNINFO, * LPBMPDOWNINFO;

/////////////////////////////////////////////////////////////////////////////
// CBMPDownload
class CBMPDownload : public CWnd {
	DECLARE_DYNAMIC(CBMPDownload)

public:
	CBMPDownload();
	virtual ~CBMPDownload();

	BOOL Gf_setBmpDownload(int grp, int memsel, int id, int index);

	LPBMPDOWNINFO	lpBmpDownInfo;

	int sendPacketIdx;
	int m_status;

protected:
	DECLARE_MESSAGE_MAP()

	BOOL Lf_sendBmpRawData();

	LPWORKINFO		lpWorkInfo;
};


