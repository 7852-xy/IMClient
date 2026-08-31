#pragma once
#include"INet.h"

class TcpClient : public INet {
public:
	TcpClient(INetMediator* p);
	~TcpClient();//只声明不实现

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
};

