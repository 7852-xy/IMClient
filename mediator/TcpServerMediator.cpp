#include"TcpServerMediator.h"
#include"net/TcpServer.h"

TcpServerMediator::TcpServerMediator() {
	pInet = new TcpServer(this);
}
TcpServerMediator::~TcpServerMediator() {
	if (pInet) {
		pInet->unInitNet();
		delete pInet;
		pInet = nullptr;
	}
}
// 打开网络
bool TcpServerMediator::openNet() {
	return pInet->initNet();
}
// 关闭网络
void TcpServerMediator::closeNet() {
    pInet->unInitNet();
}
//发送数据
bool TcpServerMediator::sendData(char* data, int len, long to) {
	return pInet->sendData(data, len, to);
}
// 转发数据
void TcpServerMediator::transmiteData(char* data, int len, long from) {
	//测试代码，打印接收到的数据
	cout << "TcpServerMediator::transmiteData:" << data << endl;
	//测试回一个消息
	char s11[] = "nihao";
	sendData(s11, sizeof(s11), from);
}
