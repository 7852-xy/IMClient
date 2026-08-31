#pragma once
#include"INetMediator.h"

class TcpClientMediator :public INetMediator {
    Q_OBJECT
public:
	TcpClientMediator();
	~TcpClientMediator();
	// 打开网络
	bool openNet();
	// 关闭网络
	void closeNet();
	//发送数据
	// data : 要发送的数据
	// len : 要发送的数据的长度
	// to:发给谁(目标)
	// UDP:sendto()，ip地址决定数据发给谁，ulong类型
	// TCP:send()，SOCKET决定数据发给谁，uint类型
	bool sendData(char* data, int len, long to);
	// 转发数据
	//转发数据给核心处理类
	//data : 要转发的数据
	//len : 数据的长度T
	//from:数据从哪来
	// UDP:recvfrom()，ip地址决定数据从哪里，ulong类型
	// TCP:recv()，SOCKET决定数据从哪个客户端来，uint类型
	void transmiteData(char* data, int len, long from);

signals:
    void signals_receServerDate(char* pbuf,int len,long from);

};
