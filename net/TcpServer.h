#pragma once
#include"INet.h"
#include<map>
#include<list>

class TcpServer : public INet {
public:
	TcpServer(INetMediator* p);
	~TcpServer();//只声明不实现

	// 初始化网络
	bool initNet();
	// 关闭网络
	void unInitNet();
	//发送数据
	bool sendData(char* data, int len, long to);
	// 接收数据
	void recvData();
	//接收数据的线程
	static unsigned _stdcall recvThread(void* lpVoid);
	//接受连接的线程
	static unsigned _stdcall acceptThread(void* lpVoid);
	//保存连接成功的线程id和socket对应
	map<unsigned int, SOCKET> m_mapThreadIdToSocket;
	//保存线程句柄
	list<HANDLE> m_listHandle;
};

