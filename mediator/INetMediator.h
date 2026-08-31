#pragma once
#include <QObject>
class INet;

class INetMediator:public QObject {
    Q_OBJECT
public:
    INetMediator();                    // 声明构造函数
    ~INetMediator();
	// 打开网络
	virtual bool openNet() = 0;
	// 关闭网络
	virtual void closeNet() = 0;
	//发送数据
	// data : 要发送的数据
	// len : 要发送的数据的长度
	// to:发给谁(目标)
	// UDP:sendto()，ip地址决定数据发给谁，ulong类型
	// TCP:send()，SOCKET决定数据发给谁，uint类型
	virtual bool sendData(char* data, int len, long to) = 0;
	// 转发数据
	//转发数据给核心处理类
	//data : 要转发的数据
	//len : 数据的长度T
	//from:数据从哪来
	// UDP:recvfrom()，ip地址决定数据从哪里，ulong类型
	// TCP:recv()，SOCKET决定数据从哪个客户端来，uint类型
	virtual void transmiteData(char* data, int len, long from) = 0;
protected:
    INet* pInet;
};

