#include "mainwidget.h"
#include "ui_mainwidget.h"
#include<QDebug>
#include<QInputDialog>
#include<QMessageBox>
//#define ADD_FRI "添加好友"
//#define ADD_SET "系统设置"



MainWidget::MainWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MainWidget)
{
    ui->setupUi(this);

    m_pQmeu=new QMenu;

    //为菜单添加行为
    m_pQmeu->addAction("添加好友");
    m_pQmeu->addAction("系统设置");

    connect(m_pQmeu,SIGNAL(triggered(QAction *)),this,SLOT(slots_dealMenuSet(QAction *)));

    //删除上面的小标


}

MainWidget::~MainWidget()
{
    qDebug()<<"~MainWidget()";

    delete ui;

    if(m_pQmeu){
        delete m_pQmeu;
        m_pQmeu=nullptr;
    }

    for(FriendItem* pf:m_mapIdToFriend){
        if(pf){
            pf->close();
            delete pf;
            pf=nullptr;
        }
    }


}
void MainWidget::setMyselfInfo(int iconid,QString name,QString feeling){

    ui->la_name->setText(name);
    ui->le_feeling->setText(feeling);
    ui->pb_img->setIcon(QIcon(QString(":/tx/%1.png").arg(iconid)));
}

void MainWidget::setFriendInfo(int userid,int iconid,int status,QString name,QString feeling){

    if(m_mapIdToFriend.count(userid)>0){
        //如果有就取出来，更新
        FriendItem* pFriItem=m_mapIdToFriend[userid];
        //展示朋友信息
        pFriItem->setFriendItemInfo(userid,iconid,status,name,feeling);
    }
    else{
        //如果map表里面没有朋友，那么创建新的
        FriendItem* pFriItem=new FriendItem;

        //展示朋友信息
        pFriItem->setFriendItemInfo(userid,iconid,status,name,feeling);

        QListWidgetItem* pListItem = new QListWidgetItem;

        ui->lw_friendlst->addItem(pListItem);

        ui->lw_friendlst->setItemWidget(pListItem, pFriItem);
        //将 FriendItem 放到 QListwidgetItem 上

        //将 QListWidgetItem 高度 ，和 FriendItem 高度保持一致
        QRect rect=pFriItem->geometry();

        pListItem ->setSizeHint(QSize(rect.width(),rect.height()));

        //将朋友添加到链表中，方便后续查找使用
        m_mapIdToFriend[userid]=pFriItem;

        //创建了才可以绑定
        connect(pFriItem,SIGNAL(signals_reveverMsgChat(int,QString)),this,SIGNAL(signals_receverMsgChat_tomain(int,QString)));

    }

}

//处理朋友聊天
void MainWidget::setFriendChatmsg(int friendid,QString msg){

    //需要找到指定的朋友，并在聊天框设置回复内容
    if(m_mapIdToFriend.count(friendid)>0){
        FriendItem* pFriItem=m_mapIdToFriend[friendid];
        pFriItem->setChatmsg(msg);
    }

}

//处理菜单设置
void MainWidget::slots_dealMenuSet(QAction *paction){

    if(paction->text()=="添加好友"){
        qDebug()<<"点击了添加好友";

      QString name=QInputDialog::getText(this,"添加好友","请输入好友昵称").trimmed();

      //判断输入的名字是否为空
      if(name.isEmpty()){
         QMessageBox::information(nullptr,"提示","不能为空");
         return ;
      }

      //判断是否为自己的名字
      if(ui->la_name->text()==name){
          QMessageBox::information(nullptr,"提示","不能为自己的名字");
          return ;
      }

      //遍历朋友信息是否为朋友名字
      for(FriendItem* pf:m_mapIdToFriend){
          if(pf->getFriendName()==name){
              QMessageBox::information(nullptr,"提示","已经是好友了");
              return ;
          }
      }

      //以上条件满足，添加好友发送信号
      emit signals_addFriend(name);

    }
    else if(paction->text()=="系统设置"){
        qDebug()<<"点击了系统设置";

    }


}



//点击菜单按钮以后显示菜单
void MainWidget::on_pb_menu_clicked()
{
    //获取鼠标点，基于屏幕的位置
    QPoint po = QCursor::pos();

    //获取菜单的大小
    QSize size =m_pQmeu->sizeHint();

    //重新设置y坐标的值
    po. setY(po.y()-size.height());

    //在指定位置弹出菜单
    m_pQmeu->exec(po);

}


QString MainWidget::getMyname(){

    return ui->la_name->text();

}

//处理下线
void MainWidget::setFriendOffline(int friOffId){

    if(m_mapIdToFriend.count(friOffId)>0){
        FriendItem* pFriItem=m_mapIdToFriend[friOffId];
        pFriItem->setFriendOffline1();
    }

}

void MainWidget::on_pb_quit_clicked()
{
    //发送信号通知kernel
    emit signals_MyOffline();
}

