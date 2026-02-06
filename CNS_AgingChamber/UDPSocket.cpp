// UDPSocket.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#if (DEBUG_RECV_COUNT==1)
#include "GORTAutoAging.h"
#endif
#include "CNS_AgingChamber.h"
#include "UDPSocket.h"
#include "iphlpapi.h"

#pragma comment(lib, "ipHlpapi.lib")


// CUDPSocket
CUDPSocket::CUDPSocket() {
	ZeroMemory(m_sendBuf, sizeof(m_sendBuf));
	ZeroMemory(m_recvBuf, sizeof(m_recvBuf));

	m_bEthernetInit = TRUE;
	m_bUDPSendFail = FALSE;
	m_recvSize = 0;
	m_bIsContinueRecv = FALSE;

	m_recvSocketAddr = new SOCKADDR_IN;
	m_recvSocketAddr->sin_family = AF_INET;
	m_recvSocketAddr->sin_port = htons(UDP_SOCKET_PORT);
	m_recvSocketAddr->sin_addr.s_addr = htonl(INADDR_ANY);

#if (DEBUG_RECV_COUNT==1)
	lpWorkInfo = m_pApp->GetWorkInfo();
#endif
}

CUDPSocket::~CUDPSocket() {
	free(m_recvSocketAddr);
}

BOOL CUDPSocket::CreatSocket(UINT nSocketPort, int nSocketType) {
	CString m_stError;

	ZeroMemory(m_sendBuf, sizeof(m_sendBuf)); // 버퍼초기화

	//소켓을 생성
	if (!Create(nSocketPort, nSocketType)) { // 소켓 생성이 실패하면
		m_stError.Format(_T("Socket Create Fail -> %d"), GetLastError());
		AfxMessageBox(m_stError);
		return FALSE;
	}

	// 브로드 캐스트를 원하면 아래 추가 /////////////////////////////////////////////
	int flag = TRUE;
	int len, rflag;

	if (!SetSockOpt(SO_BROADCAST, &flag, sizeof(int))) {
		m_stError.Format(_T("SetSockOpt failed to set SO_BROADCAST:% d"), GetLastError());
		AfxMessageBox(m_stError);

		return FALSE;
	}


	len = sizeof(rflag);
	if (!GetSockOpt(SO_BROADCAST, &rflag, &len) && rflag == 0) {
		m_stError.Format(_T("GetSockOpt failed to get SO_BROADCAST:% d"), GetLastError());
		AfxMessageBox(m_stError);

		return FALSE;
	}
	//////////////////////////////////////////////////////////////////////////////

	OnConnect(0);
	return TRUE;
}

BOOL CUDPSocket::CloseSocket() {
	Close();
	OnClose(0);
	return TRUE;
}

void CUDPSocket::getLocalIPAddress() {
	CString LocalIP1, LocalIP2;

	PIP_ADAPTER_INFO pAdapterInfo;
	DWORD dwRetVal = 0;
	BOOL m_bBreak = FALSE;

	pAdapterInfo = (IP_ADAPTER_INFO*)malloc(sizeof(IP_ADAPTER_INFO));
	unsigned long ulOutBufLen = sizeof(IP_ADAPTER_INFO);

	if (GetAdaptersInfo(pAdapterInfo, &ulOutBufLen) != ERROR_SUCCESS) {
		//GlobalFree(pAdapterInfo);
		pAdapterInfo = (IP_ADAPTER_INFO*)malloc(ulOutBufLen);
	}

	if ((dwRetVal = GetAdaptersInfo(pAdapterInfo, &ulOutBufLen)) == NO_ERROR) {
		m_strLocalIP1.Format(_T("%s"), char_To_wchar(pAdapterInfo->IpAddressList.IpAddress.String));

		if (m_strLocalIP1 == _T("0.0.0.0")) {
			if (pAdapterInfo->IpAddressList.Next != NULL) {
				m_strLocalIP2.Format(_T("%s"), char_To_wchar(pAdapterInfo->IpAddressList.Next->IpAddress.String));
			}
		} else {
			if (pAdapterInfo->IpAddressList.Next != NULL) {
				m_strLocalIP2.Format(_T("%s"), char_To_wchar(pAdapterInfo->IpAddressList.Next->IpAddress.String));
			}
		}
	}
}

void CUDPSocket::getLocalGateWay() {
	int gateway;
	DWORD dwStatus;
	IP_ADAPTER_INFO* pAdapterInfo = NULL;
	IP_ADAPTER_INFO* pOriginalPtr = NULL;
	ULONG ulSizeAdapterInfo = 0;

	dwStatus = GetAdaptersInfo(pAdapterInfo, &ulSizeAdapterInfo);
	//***********************************************************************
	//버퍼 오버 플로우 일때 ulSizeAdapterInfo 크기로 메모리를 할당하고 
	//다시 GetAdaptersInfo를 호출한다.
	if (dwStatus == ERROR_BUFFER_OVERFLOW) {
		if (!(pAdapterInfo = (PIP_ADAPTER_INFO)malloc(ulSizeAdapterInfo))) {
			AfxMessageBox(_T("Get Gateway Address Error"));
		}

		dwStatus = GetAdaptersInfo(pAdapterInfo, &ulSizeAdapterInfo);
	}

	char Gageway_Addr[16];

	if (pAdapterInfo != NULL) {
		for (int x = 0; x < 16; x++)
			Gageway_Addr[x] = pAdapterInfo->GatewayList.IpAddress.String[x];

		gateway = inet_addr(pAdapterInfo->GatewayList.IpAddress.String);
		m_strGateway.Format(_T("%d.%d.%d.%d"), (gateway & 0xFF), (gateway >> 8 & 0xFF), (gateway >> 16 & 0xFF), (gateway >> 24 & 0xFF));
		free(pAdapterInfo);
	}
}

// CUDPSocket 멤버 함수
void CUDPSocket::parseReceivePacket(CString recvIP, int nRead, char* buf) {
	int source, dest;
	CString recvpacket = _T("");

	// Receive Buff의 마지막은 NULL을 넣어준다.		
	buf[nRead] = NULL;

	if (m_bIsContinueRecv == FALSE) {
		sscanf_s(&buf[PACKET_PT_SOURCE], "%02X", &source);
		sscanf_s(&buf[PACKET_PT_DEST], "%02X", &dest);
		sscanf_s(&buf[PACKET_PT_CMD], "%02X", &m_recvCommand);
		sscanf_s(&buf[PACKET_PT_LEN], "%04X", &m_recvTotalLength);

		// 목적지가 PC가 아니면 Return한다.
		if (dest != TARGET_PC)	return;

		m_recvSize += nRead;
		if (m_recvSize >= (m_recvTotalLength + 16)) {
			memcpy(m_recvBuf, buf, m_recvSize);
			m_recvBuf[m_recvSize] = NULL;
		} else {
			memcpy(m_recvBuf, buf, m_recvSize);
			m_bIsContinueRecv = TRUE;

			// 더 받을 Data가 있다면 Message Send하지 않고Retrun한다.
			return;
		}
	} else {
		memcpy(&m_recvBuf[m_recvSize], buf, nRead);
		m_recvSize += nRead;
		if (m_recvSize < (m_recvTotalLength + 16)) {
			// 더 받을 Data가 있다면 Message Send하지 않고Retrun한다.
			return;
		}
	}

	// CString IP Address를 char로 convert한다.
	char szipa[100] = { 0, };
	int nMultiByteLen = WideCharToMultiByte(CP_ACP, 0, recvIP.GetBuffer(0), -1, NULL, 0, NULL, NULL);
	WideCharToMultiByte(CP_ACP, 0, recvIP.GetBuffer(0), -1, szipa, nMultiByteLen, NULL, NULL);

	// IPAddress와 Message 같이 전달한다.
	char szmsg[1024 * 8] = { 0, };
	sprintf_s(szmsg, "%s#%s", szipa, m_recvBuf);
	AfxGetApp()->GetMainWnd()->SendMessage(WM_ETH_UDP_RECEIVE, (WPARAM)szmsg, NULL);


	// 변수를 초기화 한다.
	m_bIsContinueRecv = FALSE;
	m_recvSize = 0;
	m_recvCommand = 0;
	m_recvTotalLength = 0;
	ZeroMemory(m_recvBuf, sizeof(m_recvBuf));

}

void CUDPSocket::OnReceive(int nErrorCode) {
	char buf[PACKET_SIZE] = { 0 };
	int addrlen = sizeof(SOCKADDR_IN);
	SOCKADDR_IN fromAddr = { 0 };

	int nRead = ReceiveFrom(buf, PACKET_SIZE - 1, (SOCKADDR*)&fromAddr, &addrlen, 0);
	if (nRead == SOCKET_ERROR) {
		int err = GetLastError();
		if (err != WSAEWOULDBLOCK) {
			CString errMsg;
			errMsg.Format(_T("UDP 수신 오류: %d"), err);
			AfxMessageBox(errMsg, MB_ICONERROR);
		}
		return;
	}

	// null termination 보장
	buf[nRead] = '\0';

	CString recvIP;
	recvIP.Format(_T("%d.%d.%d.%d"),
		fromAddr.sin_addr.S_un.S_un_b.s_b1,
		fromAddr.sin_addr.S_un.S_un_b.s_b2,
		fromAddr.sin_addr.S_un.S_un_b.s_b3,
		fromAddr.sin_addr.S_un.S_un_b.s_b4
	);

	// 수신 IP 확인 후 무시할 IP는 제거 (자기자신 포함)
	if (recvIP == _T("127.0.0.1") || recvIP == m_strLocalIP1 || recvIP == m_strLocalIP2)
		return;

	parseReceivePacket(recvIP, nRead, buf);
	CAsyncSocket::OnReceive(nErrorCode);
}

BOOL CUDPSocket::GetIsConnected() {
	return isConnected;
}

void CUDPSocket::SetIsConnected(BOOL _isConnected) {
	isConnected = _isConnected;
}

/* 소켓이 연결되었을 때 */
void CUDPSocket::OnConnect(int nErrorCode) {
	isConnected = true;
	
	CString sdata = _T("Connected");
	m_pApp->Gf_writeMLog(_T("[UDP]"), sdata.GetBuffer(0));
}

/* 소켓이 닫혔을 때 */
void CUDPSocket::OnClose(int nErrorCode) {
	isConnected = false;

	CString sdata = _T("Disconnected");
	m_pApp->Gf_writeMLog(_T("[UDP]"), sdata.GetBuffer(0));
}

BOOL CUDPSocket::SendToUDP(CString remoteIP, int length, char* m_sendPacket) {
	if (length <= 0 || m_sendPacket == nullptr)
		return FALSE;

	int bytesSent = 0;
	while (bytesSent < length) {
		int chunkSize = min(1450, length - bytesSent);
		int result = SendTo(m_sendPacket + bytesSent, chunkSize, UDP_SOCKET_PORT, remoteIP);

		if (result == SOCKET_ERROR) {
			int err = GetLastError();
			if (err == WSAEWOULDBLOCK) {
				Sleep(1); // 또는 PeekMessage()로 처리
				continue;
			}
			else {
				CString errMsg;
				errMsg.Format(_T("UDP 송신 오류: %d"), err);
				AfxMessageBox(errMsg, MB_ICONERROR);
				return FALSE;
			}
		}

		bytesSent += result;
	}

	ZeroMemory(m_sendBuf, sizeof(m_sendBuf));
	return TRUE;
}