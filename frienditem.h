#ifndef FRIENDITEM_H
#define FRIENDITEM_H

#include "chatdia.h"
#include <QWidget>

namespace Ui {
class FriendItem;
}

class FriendItem : public QWidget
{
    Q_OBJECT

public:
    explicit FriendItem(QWidget *parent = nullptr);
    ~FriendItem();

private:
    Ui::FriendItem *ui;
    int friendId;//存储朋友的id

    ChatDia * m_pChatDia;
public:
    int friOffid;
    int statusid;

public:

    //展示朋友的信息
    void setFriendItemInfo(int userid,int iconid,int status,QString name,QString feeling);
    int getFriendId(){return friendId;}
    //设置聊天内容
    void setChatmsg(QString msg);
    //获取朋友的名字
    QString getFriendName();

    void setFriendOffline1();

signals:
    //接受聊天消息绑定到mainwidget
    void signals_reveverMsgChat(int,QString);

private slots:
    //点击聊天显示聊天窗口
    void on_pb_frimg_clicked();

    //接受聊天消息绑定到chat
    void slots_receverMeg(QString);

};

#endif // FRIENDITEM_H
