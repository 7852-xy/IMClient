#include"UdpNetMediator.h"
#include"net/UdpNet.h"

UdpNetMediator::UdpNetMediator() {
	pInet = new UdpNet(this);
}
UdpNetMediator::~UdpNetMediator() {
	if (pInet) {
		pInet->unInitNet();
		delete pInet;
		pInet = nullptr;
	}
}
// 打开网络
bool UdpNetMediator::openNet() {
	return pInet->initNet();
}
// 关闭网络
void UdpNetMediator::closeNet() {
    pInet->unInitNet();
}
//发送数据
bool UdpNetMediator::sendData(char* data, int len, long to) {
	return pInet->sendData(data, len, to);
}
// 转发数据
void UdpNetMediator::transmiteData(char* data, int len, long from) {
	// 测试代码:打印出接收到的数据
	cout << "UdpNetMediator::transmiteData:" << data << endl;
}
