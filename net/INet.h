#pragma once
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include"def.h"
#include<WinSock2.h>
#include<iostream>
#include<process.h>
//导入依赖库
#pragma comment(lib,"Ws2_32.lib")
using namespace std;
class INetMediator;
class INet {
public:
	INet() :m_sock(INVALID_SOCKET), m_handle(nullptr), m_bRunning(true), m_pInetMediator(nullptr) {}
	virtual~INet() {}
	//虚析构：delete 先调用子类析构，在调用父类析构，确保了所有资源都被正确释放。

	// 初始化网络
	virtual bool initNet() = 0;//bool 类型 比如创建，链接是否成功
	// 关闭网络
	virtual void unInitNet() = 0;
	//发送数据
	// data : 要发送的数据
	// len : 要发送的数据的长度
	// to:发给谁(目标)
	// UDP:sendto()，ip地址决定数据发给谁，ulong类型
	// TCP:send()，SOCKET决定数据发给谁，uint类型
	virtual bool sendData(char* data, int len, long to) = 0;
	// 接收数据
	virtual void recvData() = 0;
	//接收数据的线程（接收数据不确定，要一直等待，死循环，单独设置一个线程）
	//unsigned _stdcall recvThread(void* lpVoid);

protected:
	SOCKET m_sock;
	HANDLE m_handle;
	bool m_bRunning;
	INetMediator* m_pInetMediator;
};

