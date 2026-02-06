#pragma once

// CListenSocket 명령 대상입니다.

class CListenSocket : public CAsyncSocket
{
public:
	CListenSocket();
	virtual ~CListenSocket();

	CPtrList m_ptrClientSocketList;
	virtual void OnAccept(int nErrorCode);
	void CloseClientSocket(CSocket* pClient);
	void SendAllMessage(int len, char* pszMessage);
	void CloseAllClientSocket();
	BOOL SendToTCP(UINT ClientSocket, int length, char* m_sendPacket);
	BOOL SendToTCPInd(CSocket*  pCl, int length, char* m_sendPacket);
	BOOL SendToTCPIndNACK(CSocket* pCl, int length, char* m_sendPacket);

protected:
	LPWORKINFO		lpWorkInfo;
};
