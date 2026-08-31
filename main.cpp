#include "logindia.h"
#include"kernel.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    //LoginDia w;//改用kernel核心处理类来统一管理
    //w.show();

    Kernel kernel;

    return a.exec();
}
//QT使用UTF8编码方式，VS使用的是GB2312编码方式
//转码都是在客户端做，发给VS之前转码成GB2312，QT收到的转码成UTF8
//有三种类型存字符串:char*、std::string、QString
//1UTF8编码方式的字符串用QString保存，GB2312编码方式的字符串用char*保存
//1std::string=>.c_str();
//QString=>.tostdString().c_str();
//什么样的数据需要转码?
//1、数据可能包括中文;2、VS需要处理的数据才需要转码
