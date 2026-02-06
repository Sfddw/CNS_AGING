// BMPDownload.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "BMPDownload.h"


// CBMPDownload

IMPLEMENT_DYNAMIC(CBMPDownload, CWnd)

CBMPDownload::CBMPDownload() {
	lpBmpDownInfo = new BMPDOWNINFO();
	lpWorkInfo = m_pApp->GetWorkInfo();

	lpBmpDownInfo->m_pProgress = NULL;
	lpBmpDownInfo->m_nPercentage = NULL;
}

CBMPDownload::~CBMPDownload() {
	delete lpBmpDownInfo;
}


BEGIN_MESSAGE_MAP(CBMPDownload, CWnd)
END_MESSAGE_MAP()

// CBMPDownload 메시지 처리기입니다.

BOOL CBMPDownload::Gf_setBmpDownload(int grp, int memsel, int id, int index) {
	BOOL bRet = FALSE;

	if (m_pApp->m_pCommand->Gf_setBMPDownloadTarget(grp, memsel) == TRUE) { // memsel 2: M, 1: S
		delayMs(10);
		if (m_pApp->m_pCommand->Gf_setBMPPatternWriteAddr(grp, id, index) == TRUE) { // id 0: M, 1: S
			delayMs(10);
			bRet = Lf_sendBmpRawData();
		} else {
			m_pApp->Gf_writeMLog(_T("BMP File Download CMD."), _T("Write Address Command Ack fail."));
		}
	} else {
		m_pApp->Gf_writeMLog(_T("BMP File Download CMD."), _T("Target Command Ack fail."));
	}
	return bRet;
}

BOOL CBMPDownload::Lf_sendBmpRawData() {
	BYTE* rawdata = NULL;
	CString sdata = _T("");
	DWORD filesize, len;
	UINT ptr = 0, rawSize = 0, sendSize = 0, VerDec = 0, VerInc = 0;
	int pos, WidthRead = 0;
	UINT i = 0;
	BITMAPFILEHEADER bmpHeader;
	LPBITMAPINFO pBitmapInfo;
	LPSTR tDib = NULL;
	bool ret = TRUE;

	HANDLE fd = CreateFile(lpBmpDownInfo->m_sBmpFilePath, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

	memset(lpWorkInfo->m_nBmpRawDoneCheck, 0x00, sizeof(lpWorkInfo->m_nBmpRawDoneCheck));

	if (fd < 0) {
		AfxMessageBox(_T("File HANDLE Create Error."));
		CloseHandle(fd);
		return FALSE;
	}

	if (!ReadFile(fd, (LPSTR)&bmpHeader, sizeof(bmpHeader), &len, NULL)) {
		AfxMessageBox(_T("File Read Error."));
		CloseHandle(fd);
		return FALSE;
	}

	char* dummy = NULL;

	filesize = bmpHeader.bfSize - sizeof(bmpHeader);
	tDib = new char[filesize];
	dummy = new char[filesize];
	if (!ReadFile(fd, tDib, filesize, &len, NULL)) {
		CloseHandle(fd);
		return FALSE;
	}
	CloseHandle(fd);

	pBitmapInfo = (LPBITMAPINFO)tDib;

	//###################################################################################################################
	// 1. 상하 반전되어있는 Raw데이터를 재반전 시킨다.
	VerDec = pBitmapInfo->bmiHeader.biHeight;
	WidthRead = pBitmapInfo->bmiHeader.biWidth * 3;

	while (VerDec) {
		memcpy(&dummy[VerInc * WidthRead], tDib + (WidthRead * ((pBitmapInfo->bmiHeader.biHeight - 1) - VerInc)) + 40, WidthRead);
		VerDec--;
		VerInc++;
	}
	memcpy(tDib + 40, dummy, filesize - 40);

	//###################################################################################################################
	// 2. 더미데이터 및 RGB 색좌표 재배열을 한다.
	sendSize = (pBitmapInfo->bmiHeader.biWidth * pBitmapInfo->bmiHeader.biHeight * 4);
#if 0
	while (sendSize % 57600/*115200*/) { sendSize++; }
#else
	while (sendSize % 1024) { sendSize++; }
#endif
	rawdata = new BYTE[sendSize + FPGA_BMP_SEND_SIZE];
	memset(rawdata, 0x00, sendSize);
	rawSize = (filesize - 40);
	i = 0;
	while (rawSize) {
		memcpy(&rawdata[(i * 4)], &tDib[40 + (i * 3)], 3);
		rawSize -= 3;
		i++;
	}

	//while (sendSize % 1024) { sendSize++; }

	/*CString ttt((LPCSTR) &rawdata, sizeof(rawdata));
	OutputDebugString(ttt);*/

	//###################################################################################################################
	// 3. raw데이터를 전송한다.
	while (true) {
		if (m_pApp->tcp_sendRawDataGroup(m_pApp->m_actGroup, FPGA_BMP_SEND_SIZE, (char*)&rawdata[ptr]) == FALSE)//if(m_pApp->m_pListenSocket->SendToTCP(m_pApp->m_pClientSocket[0], FPGA_BMP_SEND_SIZE, (char*)&rawdata[ptr]) == FALSE)
		{
			AfxMessageBox(_T("Download Fail."));
			break;
		}
		ptr += FPGA_BMP_SEND_SIZE;

		if (ptr >= sendSize) {
			//AfxMessageBox(_T("Download Complete."));
			break;
		}

		ProcessMessage();

		pos = (int)(((float)ptr / (float)sendSize) * 100.0);
		lpBmpDownInfo->m_pProgress->SetPos(pos);

		sdata.Format(_T("%d"), pos);
		lpBmpDownInfo->m_nPercentage->SetWindowText(sdata);
		//		delayMs(1);
		//		delayMs(5);
		//		delayMs(2000);
	}

	delayMs(500);

	//###################################################################################################################
	// 4. Done check 확인
	if (m_pApp->Gf_getBmpDoneCheck(m_pApp->m_actGroup) == FALSE)
		AfxMessageBox(_T("Done Check NG"));


	//###################################################################################################################
	// 5. Progress
	if (lpBmpDownInfo->m_pProgress != NULL) {
		lpBmpDownInfo->m_pProgress->SetPos(100);
		lpBmpDownInfo->m_nPercentage->SetWindowText(_T("100"));
	}

	//###################################################################################################################
	// 6. Release
	if (tDib) {
		delete tDib;
		tDib = NULL;
	}

	delete[] rawdata;
	delete[] dummy;

	return ret;
}

