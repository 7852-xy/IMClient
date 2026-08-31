#ifndef LOGINDIA_H
#define LOGINDIA_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class LoginDia; }
QT_END_NAMESPACE

class LoginDia : public QMainWindow
{
    Q_OBJECT

public:
    LoginDia(QWidget *parent = nullptr);
    ~LoginDia();

    //重写父类的关闭事件
    void closeEvent(QCloseEvent *);

private slots:
    void on_pb_register_clicked();

    void on_pb_register_clear_clicked();

    void on_pb_login_clicked();

    void on_pb_clear_clicked();

//发送信号，登录注册
signals:
    void signals_sendLoginInfom(QString tel,QString pass);
    void signals_sendRegisInfom(QString name,QString tel,QString pass);
    //通知kernel关闭进程
    void signals_closeProcess();


private:
    Ui::LoginDia *ui;
};
#endif // LOGINDIA_H
