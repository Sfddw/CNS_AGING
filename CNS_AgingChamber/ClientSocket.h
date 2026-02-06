#pragma once

// CClientSocket 명령 대상입니다.

class CClientSocket : public CSocket
{
public:
	CClientSocket();
	virtual ~CClientSocket();

	CAsyncSocket *m_pListenSocketC;
	BOOL m_bIsContinueRecv;			// 연속된 Packet인지 새로운 Packet인지 구분하는 Flag
	int  m_recvCommand;				// 받은 Command
	int  m_recvTotalLength;			// 전체 받을 Packet의 Length
	char m_recvBuf[PACKET_SIZE*4];	// 받은 데이터를 저장
	int  m_recvSize;				// 받은 데이터의 Size

	void SetListenSocket(CAsyncSocket* pSocket);
	virtual void OnClose(int nErrorCode);
	virtual void OnReceive(int nErrorCode);
	void parseReceivePacket(CString recvIP, int nRead, char* buf);

};


