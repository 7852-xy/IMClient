#include"TcpClientMediator.h"
#include"net/TcpClient.h"

TcpClientMediator::TcpClientMediator() {
	pInet = new TcpClient(this);
}
TcpClientMediator::~TcpClientMediator() {
	if (pInet) {
		pInet->unInitNet();
		delete pInet;
		pInet = nullptr;
	}
}
// 打开网络
bool TcpClientMediator::openNet() {
	return pInet->initNet();
}
// 关闭网络
void TcpClientMediator::closeNet() {
    pInet->unInitNet();
}
//发送数据
bool TcpClientMediator::sendData(char* data, int len, long to) {
	return pInet->sendData(data, len, to);
}
// 转发数据
void TcpClientMediator::transmiteData(char* data, int len, long from) {
    emit signals_receServerDate(data,len,from);
}
//QT信号和槽机制:两个类之间用来通知或者发送数据(加参数)
//1、两个类都直接或者间接继承自00bject，并且有QOBJECT宏
//2、在发通知或者数据点类的头文件中，使用signals声明信号，返回值是void，名字一般以signals_开头，参数列表
//信号不是函数，不需要在cpp中实现。需要在发通知或者是数据的地方使用Q_EMIT或者emit 信号名(参数列表);发送
//3、在接收数据的类的头文件中，使用public/protected/private slots声明槽函数，槽函数的参数和返回值要与信号一致
//在cpp中实现槽函数(收到数据以后要做的事情)
//4、在接收数据的类里面，发送数据对象new出来的下面，连接信号和槽函数
