// ListenSocket.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CNS_AgingChamber.h"
#include "CNS_AgingChamberDlg.h"
#include "ListenSocket.h"
#include "ClientSocket.h"
// CListenSocket

CListenSocket::CListenSocket()
{
	lpWorkInfo		= m_pApp->GetWorkInfo();
}

CListenSocket::~CListenSocket()
{
}


// CListenSocket 멤버 함수

void CListenSocket::OnAccept(int nErrorCode)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CClientSocket* pClient = new CClientSocket;
	struct sockaddr_in client_addr;
	int client_addr_size = sizeof(struct sockaddr_in);
	CString str;
	CString sIP=_T("");
	char temp_ipaddr[24]={0,}; 
	int ip=0, gr = 0, gIp=0;

	if(m_pApp->m_bProcExit == TRUE)
		return;

	if(Accept(*pClient, (LPSOCKADDR)&client_addr, &client_addr_size)) 
	{ 
		// 클라이언트 접속 요청이 오면 서버-클라이언트를 연결시켜준다
		pClient->SetListenSocket(this);
		m_ptrClientSocketList.AddTail(pClient);

		ip = client_addr.sin_addr.S_un.S_un_b.s_b4;

		str.Format(_T("IP Number : %d"), ip);
		m_pApp->Gf_writeMLog(_T("Cilent Connect "), str.GetBuffer(0));

		if(ip > 66)
		{
			if(ip == 100)
			{
				lpWorkInfo->m_nTLampConnect = TRUE;
				m_pApp->m_pDioSocket = pClient->m_hSocket;
				m_pApp->m_pSocketTowerLamp = pClient; 
			}
			else
			{
				str.Format(_T("IP : %d"), ip);
				m_pApp->Gf_writeMLog(_T("Unvalid IP"), str.GetBuffer(0));
				AfxMessageBox(_T("Unvalid IP connect!. Check up"));
			}
		}
		else
		{
			gr = (ip-1)/MAX_MAIN;
			gIp = (ip-1)%MAX_MAIN;

			if(gr < MAX_GROUP)
			{
				m_pApp->m_pClientSocket[ip-1] = pClient->m_hSocket;

				lpWorkInfo->m_nMainEthConnect[gr][gIp] = 10;

				m_pApp->m_pSocketMainBoard[gr][gIp] = pClient;
			}
			else
			{
				m_pApp->m_pClientSocket[(gIp)+60] = pClient->m_hSocket;
				lpWorkInfo->m_nGrpEthConnect[gIp] = TRUE;

				m_pApp->m_pSocketGroupCtrl[ip- 61] = pClient;
			}
		}
	}
	else 
	{
		delete pClient;
		AfxMessageBox(_T("ERROR : Failed can't accept new Client!"));
	}

	CAsyncSocket::OnAccept(nErrorCode);
}

void CListenSocket::CloseClientSocket(CSocket* pClient)
{
	POSITION pos;
	int i=0;
	int ip=0, gr = 0, gIp=0;	

	pos = m_ptrClientSocketList.Find(pClient);	

	if(pos != NULL)
	{
		if(pClient != NULL)
		{
			for(i=0; i<MAX_IP_NUM; i++)
			{
				if(pClient->m_hSocket == m_pApp->m_pClientSocket[i])
				{
					gr = i/MAX_MAIN;
					gIp = i%MAX_MAIN;

					if(i < 60)
					{
						lpWorkInfo->m_nMainEthConnect[gr][gIp] = FALSE;

						if(m_pApp->m_pSocketMainBoard[gr][gIp] != NULL)
						{
							m_pApp->m_pSocketMainBoard[gr][gIp]->ShutDown();
							m_pApp->m_pSocketMainBoard[gr][gIp]->Close();
							m_pApp->m_pSocketMainBoard[gr][gIp] = NULL;
						}
					}
					else
					{
						if(i == 60)			
						{
							lpWorkInfo->m_nGrpEthConnect[0] = FALSE;
							m_pApp->m_pSocketGroupCtrl[0]->ShutDown();
							m_pApp->m_pSocketGroupCtrl[0]->Close();
							m_pApp->m_pSocketGroupCtrl[0] = NULL;
						}
						else if(i == 61)	
						{
							lpWorkInfo->m_nGrpEthConnect[1] = FALSE;
							m_pApp->m_pSocketGroupCtrl[1]->ShutDown();
							m_pApp->m_pSocketGroupCtrl[1]->Close();
							m_pApp->m_pSocketGroupCtrl[1] = NULL;
						}
						else if(i == 62)	
						{
							lpWorkInfo->m_nGrpEthConnect[2] = FALSE;
							m_pApp->m_pSocketGroupCtrl[2]->ShutDown();
							m_pApp->m_pSocketGroupCtrl[2]->Close();
							m_pApp->m_pSocketGroupCtrl[2] = NULL;
						}
						else if(i == 63)	
						{
							lpWorkInfo->m_nGrpEthConnect[3] = FALSE;
							m_pApp->m_pSocketGroupCtrl[3]->ShutDown();
							m_pApp->m_pSocketGroupCtrl[3]->Close();
							m_pApp->m_pSocketGroupCtrl[3] = NULL;
						}
						else if(i == 64)	
						{
							lpWorkInfo->m_nGrpEthConnect[4] = FALSE;
							m_pApp->m_pSocketGroupCtrl[4]->ShutDown();
							m_pApp->m_pSocketGroupCtrl[4]->Close();
							m_pApp->m_pSocketGroupCtrl[4] = NULL;
						}
						else if(i == 65)	
						{
							lpWorkInfo->m_nGrpEthConnect[5] = FALSE;
							m_pApp->m_pSocketGroupCtrl[5]->ShutDown();
							m_pApp->m_pSocketGroupCtrl[5]->Close();
							m_pApp->m_pSocketGroupCtrl[5] = NULL;
						}
					}
					break;
				}			
			}

			if(pClient->m_hSocket == m_pApp->m_pDioSocket)
			{
				lpWorkInfo->m_nTLampConnect = FALSE;
			}

			pClient->ShutDown();
			pClient->Close();
		}
		m_ptrClientSocketList.RemoveAt(pos);
		delete pClient;
	}
}

void CListenSocket::SendAllMessage(int len, char* pszMessage)
{
	POSITION pos=0;
	int recLen=0;

	pos = m_ptrClientSocketList.GetHeadPosition();

	CClientSocket* pClient = NULL;

	while(pos != NULL) 
	{
		pClient = (CClientSocket*)m_ptrClientSocketList.GetNext(pos);
		if(pClient != NULL) 
		{
			recLen = pClient->Send(pszMessage, len);

			if(recLen != len) 
			{
				AfxMessageBox(_T("일부 데이터가 정상적을 전송되지 못했습니다!")); // 사실send all은 전송이 완벽하지 않아도 된다.
			}
		}
	}
}

BOOL CListenSocket::SendToTCP(UINT ClientSocket, int length, char* m_sendPacket)
{
	int Cnt = 0, transmitSize = 0;
	POSITION pos;
	CClientSocket* pClient = NULL;
	int iResult = 0, nValue = 1;	
	
	pos = m_ptrClientSocketList.GetHeadPosition();

	while (pos != NULL)
	{
		pClient = (CClientSocket*)m_ptrClientSocketList.GetNext(pos);

		if(pClient != NULL)
		{
			if(ClientSocket == pClient->m_hSocket)
			{
				transmitSize = pClient->Send(m_sendPacket, length);

				while (1)
				{
					if(length == transmitSize)	
						break;

					delayMs(1);
					if(Cnt++ > 2000)							
						return FALSE;
				}
				break;
			}
		}
	}
	return TRUE;
}

BOOL CListenSocket::SendToTCPInd(CSocket* pCl, int length, char* m_sendPacket)
{
	int Cnt = 0, transmitSize = 0;

	if(pCl != NULL)
	{
		transmitSize = pCl->Send(m_sendPacket, length);

		while (1)
		{
			if(length == transmitSize)	
				break;
			
			if(Cnt++ > 2000)	
				return FALSE;

			delayMs(1);
		}
	}

	return TRUE;
}

BOOL CListenSocket::SendToTCPIndNACK(CSocket* pCl, int length, char* m_sendPacket)
{

	if(pCl != NULL)
	{
		pCl->Send(m_sendPacket, length);
	}

	return TRUE;
}

void CListenSocket::CloseAllClientSocket()
{
	// Disconnect all clients
	POSITION pos;
	pos = m_ptrClientSocketList.GetHeadPosition();
	CClientSocket* pClient = NULL;
	CString str=_T("");
	while (pos != NULL)
	{
		pClient = (CClientSocket*)m_ptrClientSocketList.GetNext(pos);

		if (pClient != NULL)
		{
			pClient->ShutDown();
			pClient->Close();
		}
	}
	m_ptrClientSocketList.RemoveAll();

	ZeroMemory(lpWorkInfo->m_nMainEthConnect, sizeof(lpWorkInfo->m_nMainEthConnect));
	ZeroMemory(lpWorkInfo->m_nGrpEthConnect, sizeof(lpWorkInfo->m_nGrpEthConnect));

	for(int grp=0; grp < MAX_GROUP;grp++)
	{
		for(int ma=0; ma < MAX_MAIN; ma++)
		{
			if(m_pApp->m_pSocketMainBoard[grp][ma] != NULL)
			{
//				m_pApp->m_pSocketMainBoard[grp][ma]->ShutDown();
//				m_pApp->m_pSocketMainBoard[grp][ma]->Close();
				m_pApp->m_pSocketMainBoard[grp][ma] = NULL;
			}				
		}

		if(m_pApp->m_pSocketGroupCtrl[grp] != NULL)
		{
//			m_pApp->m_pSocketGroupCtrl[grp]->ShutDown();
//			m_pApp->m_pSocketGroupCtrl[grp]->Close();
			m_pApp->m_pSocketGroupCtrl[grp] = NULL;
		}
	}

//	m_pApp->m_pSocketTowerLamp->ShutDown();
//	m_pApp->m_pSocketTowerLamp->Close();
	m_pApp->m_pSocketTowerLamp = NULL;
}

