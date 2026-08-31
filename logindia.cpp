#include "logindia.h"
#include "ui_logindia.h"
#include<string>
#include<QMessageBox>
#include<QDebug>

LoginDia::LoginDia(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::LoginDia)
{
    ui->setupUi(this);
}

LoginDia::~LoginDia()
{
    qDebug()<<"~LoginDia()";
    delete ui;
}

//重写父类关闭事件
void LoginDia::closeEvent(QCloseEvent *){
    //通知kernel关闭进程
    emit signals_closeProcess();

}

//注册按钮
void LoginDia::on_pb_register_clicked()
{
    //获取输入内容
    QString name=ui->le_name->text().trimmed();
    QString tel= ui->le_register_tel->text().trimmed();
    QString pass=ui->le_register_pass->text().trimmed();
    QString passagain=ui->le_pass_again->text().trimmed();

    //校验是否为空
    if(name.isEmpty()||tel.isEmpty()||pass.isEmpty()||passagain.isEmpty()){
        QMessageBox::warning(this,"警告","注册信息不能为空");
        return;
    }

    //校验电话号码11位数
    if(tel.size()!=11){
        QMessageBox::warning(this,"警告","电话号码11位");
        return;
    }
    for(int i=0;i<11;i++){
        if(tel[i]<'0'||tel[i]>'9'){
            QMessageBox::warning(this,"警告","电话号码只能为数字");
            return;
        }
    }

    //判断两次输入密码是否一致
    if(pass!=passagain){
        QMessageBox::warning(this,"警告","密码不一致");
        return;
    }

/*
// 字符串校验:（客户端和服务端都要校验，而且规则要一致）
// 1、是否为空或者是全空格
// 2、校验长度是否合法
//3、校验内容是否符合要求(电话号码全数字，)
假设输入一个12345 or 1 = 1,然后条件判断，那后面恒成立
*/
    //发送注册信息
    emit signals_sendRegisInfom(name,tel,pass);

}

//注册清空按钮
void LoginDia::on_pb_register_clear_clicked()
{
    ui->le_name->clear();
    ui->le_register_tel->clear();
    ui->le_register_pass->clear();
    ui->le_pass_again->clear();
}

//登录按钮
void LoginDia::on_pb_login_clicked()
{
    //获取输入信息
    QString tel= ui->le_tel->text().trimmed();
    QString pass=ui->le_pass->text().trimmed();

    //校验是否为空
    if(tel.isEmpty()||pass.isEmpty()){
        QMessageBox::warning(this,"警告","注册信息不能为空");
        return;
    }

    //校验电话号码11位数
    if(tel.size()!=11){
        QMessageBox::warning(this,"警告","电话号码11位");
        return;
    }
    for(int i=0;i<11;i++){
        if(tel[i]<'0'||tel[i]>'9'){
            QMessageBox::warning(this,"警告","电话号码只能为数字");
            return;
        }
    }

    //发送登录信息
    emit signals_sendLoginInfom(tel,pass);

}

//登录清空按钮
void LoginDia::on_pb_clear_clicked()
{
    ui->le_tel->clear();
    ui->le_pass->clear();
}

