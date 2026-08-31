#ifndef MAINWIDGET_H
#define MAINWIDGET_H
#include "frienditem.h"
#include <QWidget>
#include<QMap>
#include<QMenu>
using namespace std;


namespace Ui {
class MainWidget;
}

class MainWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MainWidget(QWidget *parent = nullptr);
    ~MainWidget();

private:
    Ui::MainWidget *ui;

    int m_myid;//唯一识别id

    QMap<int,FriendItem*> m_mapIdToFriend;//朋友的ID和我的ID

    QMenu* m_pQmeu;//菜单的组件

public:
    void setid(int id){
        m_myid=id;
    }
    int getid(){
        return m_myid;
    }
    void setMyselfInfo(int iconid,QString name,QString feeling);

    void setFriendInfo(int userid,int iconid,int status,QString name,QString feeling);

    void setFriendChatmsg(int friendid,QString msg);

    QString getMyname();

    void setFriendOffline(int friOffId);//处理下线id


signals:
    //型号用于绑定friend的消息
    void signals_receverMsgChat_tomain(int,QString);
    void signals_addFriend(QString);
    void signals_MyOffline();

public slots:
     void slots_dealMenuSet(QAction *);

private slots:
     void on_pb_menu_clicked();
     void on_pb_quit_clicked();
};


#endif // MAINWIDGET_H
