// ClientSocket.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "CNS_AgingChamberDlg.h"
#include "ClientSocket.h"
#include "ListenSocket.h"

// CClientSocket
CClientSocket::CClientSocket()
{
	ZeroMemory(m_recvBuf, sizeof(m_recvBuf));

	m_recvSize			= 0;
	m_bIsContinueRecv	= FALSE;
}

CClientSocket::~CClientSocket()
{
}


// CClientSocket 멤버 함수
void CClientSocket::SetListenSocket(CAsyncSocket* pSocket)
{
	m_pListenSocketC = pSocket;
}

void CClientSocket::OnClose(int nErrorCode)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	CSocket::OnClose(nErrorCode);

	CListenSocket* pServerSocket = (CListenSocket*)m_pListenSocketC;
	pServerSocket->CloseClientSocket(this);
}

void CClientSocket::OnReceive(int nErrorCode)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CString strTmp = _T(""), strIPAddress = _T(""), recvpacket=_T("");
	UINT uPortNumber = 0;
	char buf[1024*4];
	int nRead=0;

	::ZeroMemory(buf, sizeof(buf)); // :: 붙이고 안붙이고 차이 알아보기

	GetPeerName(strIPAddress, uPortNumber);

	nRead = Receive(buf, sizeof(buf));

	switch(nRead)
	{
	case 0:
		{
			Close();
			break;
		}
	case SOCKET_ERROR:
		{
			if (GetLastError() != WSAEWOULDBLOCK) // WSAEWOULDBLOCK이되면 걍 나간다
			{
				if(GetLastError() != WSAEMSGSIZE)
				{   // 일반적인 받기 에러처리
					CString stErr;
					stErr.Format(_T("받기에러, LastError() Code => %d"), GetLastError());
					recvpacket.Format(_T("<<SOCKET RECEVIE FAIL>>   %s#%s"), strIPAddress, stErr);
				}
				else
				{
					recvpacket.Format(_T("<<SOCKET RECEVIE FAIL>>   %s#%s"), strIPAddress, _T("데이터그램 사이즈가 너무커서 잘렸습니다."));
				}
				AfxMessageBox(recvpacket, MB_ICONERROR);
			}
			break;
		}
	default: // 에러가 아니면
		{
			if (nRead != SOCKET_ERROR && nRead != 0)
			{
				parseReceivePacket(strIPAddress, nRead, buf);				
			}
		}
	}

	CSocket::OnReceive(nErrorCode);
}

// CUDPSocket 멤버 함수
void CClientSocket::parseReceivePacket(CString recvIP, int nRead, char* buf)
{
	int source, dest;
	CString recvpacket=_T("");

	// Receive Buff의 마지막은 NULL을 넣어준다.	
	buf[nRead] = NULL;

	if(m_bIsContinueRecv==FALSE)
	{
		sscanf_s(&buf[PACKET_PT_SOURCE],"%02X", &source);
		sscanf_s(&buf[PACKET_PT_DEST],	"%02X", &dest);
		sscanf_s(&buf[PACKET_PT_CMD],	"%02X", &m_recvCommand);
		sscanf_s(&buf[PACKET_PT_LEN],	"%04X", &m_recvTotalLength);

		// 목적지가 PC가 아니면 Return한다.
		if(dest != TARGET_PC)	return;

		m_recvSize += nRead;
		if(m_recvSize >= (m_recvTotalLength+16))
		{
			memcpy(m_recvBuf, buf, m_recvSize);
			m_recvBuf[m_recvSize] = NULL;
		}
		else
		{
			memcpy(m_recvBuf, buf, m_recvSize);
			m_bIsContinueRecv = TRUE;

			// 더 받을 Data가 있다면 Message Send하지 않고Retrun한다.
			return;
		}
	}
	else
	{
		memcpy(&m_recvBuf[m_recvSize], buf, nRead);
		m_recvSize += nRead;
		if(m_recvSize < (m_recvTotalLength+16))
		{
			// 더 받을 Data가 있다면 Message Send하지 않고Retrun한다.
			return;
		}
	}

	// CString IP Address를 char로 convert한다.
	char szipa[100] = {0,};
	int nMultiByteLen = WideCharToMultiByte(CP_ACP, 0, recvIP.GetBuffer(0), -1, NULL, 0, NULL,NULL);
	WideCharToMultiByte(CP_ACP, 0, recvIP.GetBuffer(0), -1, szipa, nMultiByteLen, NULL, NULL);

	// IPAddress와 Message 같이 전달한다.
	char szmsg[1024*8] = {0,};
	sprintf_s(szmsg, "%s#%s", szipa, m_recvBuf);
	AfxGetApp()->GetMainWnd()->SendMessage(WM_ETH_TCP_RECEIVE, (WPARAM)szmsg, NULL);


	// 변수를 초기화 한다.
	m_bIsContinueRecv = FALSE;
	m_recvSize = 0;
	m_recvCommand = 0;
	m_recvTotalLength = 0;
	ZeroMemory(m_recvBuf, sizeof(m_recvBuf));
}
