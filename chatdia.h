#ifndef CHATDIA_H
#define CHATDIA_H

#include <QWidget>

namespace Ui {
class ChatDia;
}

class ChatDia : public QWidget
{
    Q_OBJECT

public:
    explicit ChatDia(QWidget *parent = nullptr);
    ~ChatDia();

public:
    //显示聊天内容2
    void showChatmsg(QString msg);


private slots:
    void on_pb_send_clicked();


    void on_pb_clear_clicked();

signals:
    void signals_sendMsg(QString);

private:
    Ui::ChatDia *ui;
};

#endif // CHATDIA_H
