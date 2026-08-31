#ifndef KERNEL_H
#define KERNEL_H
#include"logindia.h"
#include"mediator/INetMediator.h"
#include <QObject>
#include"mainwidget.h"
#include<QTimer>
#include"net/def.h"
class Kernel : public QObject
{
    Q_OBJECT
public:
    explicit Kernel(QObject *parent = nullptr);

signals:

public:
    LoginDia* m_plogindia;

    MainWidget* m_pMainWidget;

    INetMediator* m_pMediator;

    using PROTFUN = void(Kernel::*)(char*,int,long);

    PROTFUN m_pArrProtFun[_PROTOCOL_COUNT];//类成员函数指针数组，绑定服务端回复的协议和处理函数

    QTimer * m_pAddFriendTimer;//模拟别人添加我为好友的定时器

    QTimer * m_pFriendOfflineTimer;//模拟好友下线的定时器

//各种处理函数
public:

    // UTF8转码成GB2312
    void utf8ToGb2312(QString src, char* dst, int len);
    //GB2312转码成UTF8
    QString gb2312ToUtf8(char* src);

    void dealRegisterRs(char*pbuf,int len,long from);
    void dealLoginRs(char*pbuf,int len,long from);
    void dealFriendInfo(char*pbuf,int len,long from);
    void dealChatmsgRs(char*pbuf,int len,long from);
    void dealChatmsgRq(char*pbuf,int len,long from);
    void dealAddFriendRs(char*pbuf,int len,long from);
    void dealAddFriendRq(char*pbuf,int len,long from);
    void dealFriendOffine(char*pbuf,int len,long from);




//信号槽接收发送的信号
public slots:
    void slots_recvLoginInfom(QString,QString);
    void slots_recvRegisInfom(QString,QString,QString);
    void slots_addFriend(QString);//处理添加好友
    void slots_dealaddFriendTimer();//模拟定时器，别人添加我为好友
    void slots_dealFriendOfflineTimer();//模拟定时器下线
    void slots_dealMyOffline();
    //接受 通知kernel关闭进程
    void slots_closeProcess();


public slots:
    void slots_receServerDate(char*,int,long);

    //接收消息mainwidget
    void slots_receverMsgChat_tomain_tokern(int,QString);

signals:
    void signals_sendDateToClient(char* pbuf,int len,long from);




};

#endif // KERNEL_H
