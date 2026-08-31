#include "kernel.h"
#include<QDebug>
#include"net/def.h"
#include<QTextCodec>
#include"mediator/TcpClientMediator.h"
#include<QMessageBox>
#define SEND_BUF_TO_CLIENT(TYPE,NAME)\
{\
    int len=sizeof(TYPE);\
    char *pbuf=new char[len];\
    memcpy(pbuf,&NAME,len);\
    emit signals_sendDateToClient(pbuf,len,0);\
}

Kernel::Kernel(QObject *parent) : QObject(parent),m_plogindia(new LoginDia),m_pMediator(new TcpClientMediator),m_pMainWidget(nullptr)
{

    m_pArrProtFun[DEF_REGISTER_RS-DEF_BASE_PACKAGETYPE]=&Kernel::dealRegisterRs;
    m_pArrProtFun[DEF_LOGIN_RS-DEF_BASE_PACKAGETYPE]=&Kernel::dealLoginRs;
    m_pArrProtFun[DEF_FRIEND-DEF_BASE_PACKAGETYPE]=&Kernel::dealFriendInfo;
    m_pArrProtFun[DEF_CHATMSG_RS-DEF_BASE_PACKAGETYPE]=&Kernel::dealChatmsgRs;
    m_pArrProtFun[DEF_CHATMSG_RQ-DEF_BASE_PACKAGETYPE]=&Kernel::dealChatmsgRq;
    m_pArrProtFun[DEF_ADD_FRIEND_RS-DEF_BASE_PACKAGETYPE]=&Kernel::dealAddFriendRs;
    m_pArrProtFun[DEF_ADD_FRIEND_RQ-DEF_BASE_PACKAGETYPE]=&Kernel::dealAddFriendRq;
    m_pArrProtFun[DEF_FRIEND_OFFLINE-DEF_BASE_PACKAGETYPE]=&Kernel::dealFriendOffine;




    //关闭进程
    connect(m_plogindia,SIGNAL(signals_closeProcess()),SLOT(slots_closeProcess()));

    connect(this,SIGNAL(signals_sendDateToClient(char*,int,long)),SLOT(slots_receServerDate(char*,int,long)));

    //绑定登录信息
    connect(m_plogindia,SIGNAL(signals_sendLoginInfom(QString,QString)),SLOT(slots_recvLoginInfom(QString,QString)));
    //绑定注册信息
    connect(m_plogindia,SIGNAL(signals_sendRegisInfom(QString,QString,QString)),SLOT(slots_recvRegisInfom(QString,QString,QString)));

    //模拟加好友定时器
    m_pAddFriendTimer=new QTimer;//创建定时器
    m_pAddFriendTimer->setSingleShot(true);//设定此定时器，是单次生效
    connect(m_pAddFriendTimer,SIGNAL(timeout()),this,SLOT(slots_dealaddFriendTimer()));

    //模拟下线定时器
    m_pFriendOfflineTimer=new QTimer;//创建定时器
    m_pFriendOfflineTimer->setSingleShot(true);//设定此定时器，是单次生效
    connect(m_pFriendOfflineTimer,SIGNAL(timeout()),this,SLOT(slots_dealFriendOfflineTimer()));

    m_plogindia->show();//展示窗口

    // 打开网络
    if(!m_pMediator->openNet()){
        QMessageBox::about(m_plogindia,"提示","打开网络失败");
        exit(1);
    }

    connect(m_pMediator,SIGNAL(signals_receServerDate(char*,int,long)),this,SLOT(slots_receServerDate(char*,int,long)));
    //测试一下
    //m_pMediator->sendData("123456",sizeof("123456"),10);

}


// UTF8转码成GB2312
void Kernel::utf8ToGb2312(QString src, char* dst, int len){
    QTextCodec* dc =QTextCodec::codecForName("gb2312");
    QByteArray ba= dc->fromUnicode(src);
    strcpy_s(dst, len, ba.data());
}

//GB2312转码成UTF8
QString Kernel::gb2312ToUtf8(char* src){
    QTextCodec* dc = QTextCodec::codecForName("gb2312");
    return dc->toUnicode(src);
}


//统一接受服务端返回的数据，注册
void Kernel::slots_receServerDate(char*pbuf,int len,long from){

    qDebug()<<"slots_receServerDate收到服务端返回的数据";
    packageType type=*(packageType*)pbuf;//取除协议类型

    if(type>=DEF_BASE_PACKAGETYPE){//初步判断合不合法

        //m_pArrProtFun[type-DEF_BASE_PACKAGETYPE];//取除下标对应的函数
        (this->*m_pArrProtFun[type-DEF_BASE_PACKAGETYPE])(pbuf,len,from);

    }

    delete [] pbuf;
    pbuf=nullptr;

}


//登录槽函数
void Kernel::slots_recvLoginInfom(QString tel,QString pass){
    qDebug()<<"slots_recvLoginInfom"<<tel<<" "<<pass;

    //定义登录请求的协议结构
    PROT_LOGIN_INFO_RQ loginInfoRq;
    strcpy_s(loginInfoRq.tel,DEF_TEL_LEN,tel.toStdString().c_str());
    strcpy_s(loginInfoRq.pass,DEF_PASS_LEN,pass.toStdString().c_str());

    //将registerInfoRq打包发送给服务端 //默认注册成功
    m_pMediator->sendData((char*)&loginInfoRq, sizeof(loginInfoRq), 30);

    //将loginInfoRq打包发送给服务端 //默认注册成功
    qDebug()<<QString("服务端收到数据：tel:%1 pass:%2").arg(loginInfoRq.tel).arg(loginInfoRq.pass);

}


//处理登录请求
void Kernel::dealLoginRs(char*pbuf,int len,long from){

    qDebug()<<"dealLoginRs";

    PROT_LOGIN_INFO_RS* pLoginInfoRs=(PROT_LOGIN_INFO_RS*)pbuf;

    if(pLoginInfoRs->result==DEF_LOGIN_RS_SUC){
        qDebug()<<"登陆成功";

        //隐藏登录框
        m_plogindia->hide();
        m_pMainWidget=new MainWidget;

        { //创建了才可以绑定
            connect(m_pMainWidget,SIGNAL(signals_receverMsgChat_tomain(int,QString)),this,SLOT(slots_receverMsgChat_tomain_tokern(int,QString)));

            connect(m_pMainWidget,SIGNAL(signals_addFriend(QString)),this,SLOT(slots_addFriend(QString)));

            connect(m_pMainWidget,SIGNAL(signals_MyOffline()),this,SLOT(slots_dealMyOffline()));
        }

        //设定启动定时器，8秒钟之后下线
        m_pFriendOfflineTimer->start(8000);

        //先存储自己的id
       m_pMainWidget->setid(pLoginInfoRs->userid);

        //显示主聊天窗口
        m_pMainWidget->show();


    }else if(pLoginInfoRs->result==DEF_LOGIN_RS_NOT){
        QMessageBox::information(nullptr,"提示","用户不存在");
    }else if(pLoginInfoRs->result==DEF_LOGIN_RS_PASS){
        QMessageBox::information(nullptr,"提示","密码错误");
    }


}

//处理朋友信息
void Kernel::dealFriendInfo(char*pbuf,int len,long from){

    qDebug()<<"dealFriendInfo";

    PROT_FRIEND_INFO* pFriendInfo=(PROT_FRIEND_INFO*)pbuf;

    QString name=gb2312ToUtf8(pFriendInfo->name);
    QString feeling=gb2312ToUtf8(pFriendInfo->feeling);

    if(pFriendInfo->userid==m_pMainWidget->getid()){//自己的id,自己的信息

        m_pMainWidget->setMyselfInfo(pFriendInfo->iconid,name,feeling);

    }else{//其他人的id，其他人的信息

        m_pMainWidget->setFriendInfo(pFriendInfo->userid,pFriendInfo->iconid,pFriendInfo->status,name,feeling);

    }


}


//注册槽函数
void Kernel::slots_recvRegisInfom(QString name,QString tel,QString pass){

    qDebug()<<"slots_recvRegisInfom"<<name<<" "<<tel<<" "<<pass;

    //定义注册请求的协议结构
    PROT_REGISTER_INFO_RQ registerInfoRq;
    utf8ToGb2312(name,registerInfoRq.name,sizeof(registerInfoRq.name));
    //strcpy_s(registerInfoRq.name,DEF_NAME_LEN,name.toStdString().c_str());
    strcpy_s(registerInfoRq.tel,DEF_TEL_LEN,tel.toStdString().c_str());
    strcpy_s(registerInfoRq.pass,DEF_PASS_LEN,pass.toStdString().c_str());

    //将registerInfoRq打包发送给服务端 //默认注册成功
    m_pMediator->sendData((char*)&registerInfoRq, sizeof(registerInfoRq), 20);
}


//处理注册请求
void Kernel::dealRegisterRs(char*pbuf,int len,long from){

    qDebug()<<"dealRegisterRs";

    PROT_REGISTER_INFO_RS* pRegisterInfoRs=(PROT_REGISTER_INFO_RS*)pbuf;
    if(pRegisterInfoRs->result==DEF_REGISTER_RS_SUC){
        QMessageBox::information(nullptr,"提示","注册成功");
    }else if(pRegisterInfoRs->result==DEF_REGISTER_NAME_EXISTS){
        QMessageBox::information(nullptr,"提示","注册失败,昵称已被占用");
    }else if(pRegisterInfoRs->result==DEF_REGISTER_TEL_EXISTS){
        QMessageBox::information(nullptr,"提示","注册失败，电话已被占用");
    }

}


//接受某个朋友的聊天内容然后发给服务端
void Kernel::slots_receverMsgChat_tomain_tokern(int friendId,QString msg){

    qDebug()<<"Kernel::slots_receverMsgChat_tomain_tokern"<<friendId<<msg;

    //我发送聊天请求
    PROT_CHATMSG_RQ chatMsgRq(m_pMainWidget->getid(),friendId);
    strcpy_s(chatMsgRq.chatmsg,DEF_CHARMSG_LEN,msg.toStdString().c_str());

    //发给服务端
    m_pMediator->sendData((char*)&chatMsgRq,sizeof(chatMsgRq),29);

}

//处理聊天请求
void Kernel::dealChatmsgRs(char*pbuf,int len,long from){

    qDebug()<<"Kernel::dealChatmsgRs";

    PROT_CHATMSG_RS* pChatmsgRs=(PROT_CHATMSG_RS*)pbuf;

    if(pChatmsgRs->result==DEF_CHATMSG_SUC){
        m_pMainWidget->setFriendChatmsg(pChatmsgRs->fromid,"已送达");
    }
    else if(pChatmsgRs->result==DEF_CHATMSG_FALL){
        m_pMainWidget->setFriendChatmsg(pChatmsgRs->fromid,"已下线");
    }

}


//处理回复消息
void Kernel::dealChatmsgRq(char*pbuf,int len,long from){

    qDebug()<<"Kernel::dealChatmsgRq";

    PROT_CHATMSG_RQ* pChatmsgRq=(PROT_CHATMSG_RQ*)pbuf;

    m_pMainWidget->setFriendChatmsg(pChatmsgRq->myid,QString("<p><font font-weight: bold color='black' size='5'>%1</font></p>")
                                    .arg(pChatmsgRq->chatmsg));

}

//处理添加好友
void Kernel::slots_addFriend(QString friName){

    //添加好友请求
    PROT_ADD_FRIEND_RQ addFriendQq(m_pMainWidget->getid());

    strcpy_s(addFriendQq.myname,DEF_NAME_LEN,m_pMainWidget->getMyname().toStdString().c_str());
    //strcpy_s(addFriendQq.friendname,DEF_NAME_LEN,friName.toStdString().c_str());
    utf8ToGb2312(friName,addFriendQq.friendname,sizeof(addFriendQq.friendname));

    //发个服务端
    m_pMediator->sendData((char*)&addFriendQq,sizeof(addFriendQq),65);

}


//处理回复添加好友的请求
void Kernel::dealAddFriendRs(char*pbuf,int len,long from){

    PROT_ADD_FRIEND_RS* pAddfriendRs=(PROT_ADD_FRIEND_RS*)pbuf;

    QString friendname=gb2312ToUtf8(pAddfriendRs->fromname);



    if(pAddfriendRs->result==DEF_ADD_FRIEND_SUC){

        QMessageBox::information(m_pMainWidget,"提示",QString("%1接受了好友申请").arg(pAddfriendRs->fromname));
    }

    else if(pAddfriendRs->result==DEF_ADD_FRIEND_FALL){

        QMessageBox::information(m_pMainWidget,"提示",QString("%1拒绝了好友申请").arg(pAddfriendRs->fromname));
    }

    else if(pAddfriendRs->result==DEF_ADD_FRIEND_OFFLINE){

        QMessageBox::information(m_pMainWidget,"提示",QString("%1不在线").arg(friendname));
    }

    else if(pAddfriendRs->result==DEF_ADD_FRIEND_NONAME){

        QMessageBox::information(m_pMainWidget,"提示",QString("%1用户不存在").arg(friendname));
    }

}

//稍后有人加我
void Kernel::slots_dealaddFriendTimer(){

    //添加ccc对张三的好友申请
    PROT_ADD_FRIEND_RQ addFriendQq(153);

    strcpy_s(addFriendQq.myname,DEF_NAME_LEN,"ccc");
    strcpy_s(addFriendQq.friendname,DEF_NAME_LEN,"张三");

    qDebug()<<QString("收到了%1（%2）对%3的好友请求").arg(addFriendQq.myid).arg(addFriendQq.myname).arg(addFriendQq.friendname);

    SEND_BUF_TO_CLIENT(PROT_ADD_FRIEND_RQ,addFriendQq)

}

//
void Kernel::dealAddFriendRq(char*pbuf,int len,long from){

    PROT_ADD_FRIEND_RQ* pAddfriendRq=(PROT_ADD_FRIEND_RQ*)pbuf;

    //QMessageBox::information(m_pMainWidget,"提示",QString("收到了%1的好友请求").arg(pAddfriendRq->myid));
    QMessageBox::StandardButton but=QMessageBox::information(m_pMainWidget,"提示",QString("收到了%1的好友请求").arg(pAddfriendRq->myname)
                                                             ,QMessageBox::Yes|QMessageBox::No);

    if(but ==QMessageBox::Yes){ //接受申请
        PROT_ADD_FRIEND_RS addFriRs(m_pMainWidget->getid(),pAddfriendRq->myid,DEF_ADD_FRIEND_SUC);
        strcpy_s(addFriRs.fromname,DEF_NAME_LEN,m_pMainWidget->getMyname().toStdString().c_str());
        strcpy_s(addFriRs.destname ,DEF_NAME_LEN,pAddfriendRq->myname);
          //发送给服务端
        m_pMediator->sendData((char*)&addFriRs, sizeof(addFriRs), 32);//拒绝申请
    }
    else{
        PROT_ADD_FRIEND_RS addFriRs(m_pMainWidget->getid(),pAddfriendRq->myid,DEF_ADD_FRIEND_FALL);
        strcpy_s(addFriRs.fromname,DEF_NAME_LEN,m_pMainWidget->getMyname().toStdString().c_str());
        strcpy_s(addFriRs.destname,DEF_NAME_LEN,pAddfriendRq->myname);
        //发送给服务端
        m_pMediator->sendData((char*)&addFriRs, sizeof(addFriRs), 32);
    }
}

//
void Kernel::slots_dealFriendOfflineTimer(){

    qDebug()<<"Kernel::slots_dealFriendOfflineTimer";

    PROT_FRIEND_OFFLINE friendOffine(130);

    SEND_BUF_TO_CLIENT(PROT_FRIEND_OFFLINE,friendOffine)
}

//处理朋友下线请求
void Kernel::dealFriendOffine(char*pbuf,int len,long from){

    qDebug()<<"Kernel::dealFriendOffine";

    PROT_FRIEND_OFFLINE* pfriendOffine=(PROT_FRIEND_OFFLINE*)pbuf;

    m_pMainWidget->setFriendOffline(pfriendOffine->myid);

}

//自己下线
void Kernel::slots_dealMyOffline(){

    qDebug()<<"Kernel::slots_dealMyOffline";

    PROT_FRIEND_OFFLINE myOffine(m_pMainWidget->getid());

    //发给服务端
    m_pMediator->sendData((char*)&myOffine,sizeof(myOffine),39);

    //回收资源, 关闭进程
    slots_closeProcess();

}

//接受 通知kernel关闭进程
void Kernel::slots_closeProcess()
{
    //回收资源
    if(m_plogindia){
        m_plogindia->close();//关闭窗口
        delete m_plogindia;
        m_plogindia=nullptr;

    }

    if(m_pMainWidget){
        m_pMainWidget->close();//关闭窗口
        delete m_pMainWidget;
        m_pMainWidget=nullptr;
    }

    if(m_pAddFriendTimer){
        delete m_pAddFriendTimer;
        m_pAddFriendTimer=nullptr;
    }

    if(m_pFriendOfflineTimer){
        delete m_pFriendOfflineTimer;
        m_pFriendOfflineTimer=nullptr;
    }

    if(m_pMediator){
        m_pMediator->closeNet();
        delete m_pMediator;
        m_pMediator=nullptr;
    }

    //关闭进程
    exit(0);
}
