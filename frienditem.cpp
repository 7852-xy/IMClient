#include "frienditem.h"
#include "ui_frienditem.h"
#include"net/def.h"
#include<QBitmap>
#include<QDebug>
#include<QTime>

FriendItem::FriendItem(QWidget *parent) :
    QWidget(parent),m_pChatDia(nullptr),
    ui(new Ui::FriendItem)
{
    ui->setupUi(this);
}

FriendItem::~FriendItem()
{
    qDebug()<<"~FriendItem()";

    delete ui;

    if(m_pChatDia){
        delete m_pChatDia;
        m_pChatDia=nullptr;
    }
}

//展示朋友信息
void FriendItem::setFriendItemInfo(int userid,int iconid,int status,QString name,QString feeling){

    friendId=userid;

    friOffid=iconid;

    statusid=status;

    if(status==DEF_STATUS_ONLINE){//在线显示彩图
        ui->pb_frimg->setIcon(QIcon(QString(":/tx/%1.png").arg(iconid)));
    }
    else if(status==DEF_STATUS_OFFLINE){//离线显示灰白
        ui->pb_frimg->setIcon(QBitmap(QString(":/tx/%1.png").arg(iconid)));
    }

    ui->la_name->setText(name);
    ui->la_feeling->setText(feeling);

}

//点击聊天显示聊天窗口
void FriendItem::on_pb_frimg_clicked()
{
    //点击头像显示聊天

    if(!m_pChatDia){
        m_pChatDia=new ChatDia;//如果是第一点击聊天就创建//判断，聊天框有一个就够了不能清除

        { //创建了才可以绑定
            connect(m_pChatDia,SIGNAL(signals_sendMsg(QString)),this,SLOT(slots_receverMeg(QString)));
        }


        //聊天框添加标题”与某某聊天
        m_pChatDia->setWindowTitle(QString("与%1的聊天").arg(ui->la_name->text()));

    }

    m_pChatDia->show();



}


//接受聊天消息绑定到chat
void FriendItem::slots_receverMeg(QString msg){

    qDebug()<<"FriendItem::slots_receverMeg(QString)"<<msg;

    //给上层船底内容id
    emit signals_reveverMsgChat(friendId,msg);

}

//
void FriendItem::setChatmsg(QString msg){


    if(!m_pChatDia){
        m_pChatDia=new ChatDia;//如果是第一点击聊天就创建//判断，聊天框有一个就够了不能清除

        { //创建了才可以绑定
            connect(m_pChatDia,SIGNAL(signals_sendMsg(QString)),this,SLOT(slots_receverMeg(QString)));
        }

        //聊天框添加标题”与某某聊天
        m_pChatDia->setWindowTitle(QString("与%1的聊天").arg(ui->la_name->text()));

    }

    QString friname=ui->la_name->text();

    m_pChatDia->showChatmsg(QString("<font color ='gray'>%1[%2]:%3</font>")
                            .arg(friname).arg(QTime::currentTime().toString(" hh:mm:ss")). arg(msg));

}

//获取朋友的名字
QString FriendItem::getFriendName(){
    return ui->la_name->text();
}

void FriendItem::setFriendOffline1(){

    ui->pb_frimg->setIcon(QBitmap(QString(":/tx/%1.png").arg(friOffid)));

    statusid=DEF_STATUS_OFFLINE;

}
