#include "chatdia.h"
#include "ui_chatdia.h"
#include<QMessageBox>
#include<QTime>
#include<QDebug>

ChatDia::ChatDia(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ChatDia)
{
    ui->setupUi(this);
}

ChatDia::~ChatDia()
{
    qDebug()<<"~ChatDia()";

    delete ui;
}

//发送聊天内容
void ChatDia::on_pb_send_clicked()
{

    //获取聊天内容
    QString msg=ui->td_inputmsg->toPlainText();

    if(msg.isEmpty()){//判断消息内容是否为空
        QMessageBox::information(this,"提示","消息内容不能为空");
        return ;
    }

    //获取带格式的聊天框
    msg=ui->td_inputmsg->toHtml();

    //追加到聊天框
    ui->tb_chatmsg->append(QString("<font color='gray'>我[%1]:</font><p><font font-weight: bold color='black' size='5'>%2</font></p>")
    .arg(QTime::currentTime().toString("hh:mm:ss")).arg(msg));

    //发送到上层

    emit signals_sendMsg(msg);


    //清空发送框
    ui->td_inputmsg->clear();


}


void ChatDia::showChatmsg(QString msg){

    ui->tb_chatmsg->append(msg);

}

//点击清空按钮清空
void ChatDia::on_pb_clear_clicked()
{
    ui->td_inputmsg->clear();
}

