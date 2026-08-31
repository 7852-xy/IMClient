#pragma once


#ifndef __DEF_H__
#define __DEF_H__

//UDP协议端口号
#define _UDP_PORT 98765
//TCP协议端口号
#define _TCP_PORT 56789
//监听队列的最大长度
#define _LISTEN_QUEUE_LEN 100
//函数数组长度
#define _PROTOCOL_COUNT 20

//请求
#define DEF_BASE_PACKAGETYPE 1000

//注册
#define DEF_REGISTER_RQ (DEF_BASE_PACKAGETYPE+0)
#define DEF_REGISTER_RS (DEF_BASE_PACKAGETYPE+1)

//登录
#define DEF_LOGIN_RQ (DEF_BASE_PACKAGETYPE+2)
#define DEF_LOGIN_RS (DEF_BASE_PACKAGETYPE+3)

//朋友信息
#define DEF_FRIEND (DEF_BASE_PACKAGETYPE+4)

//聊天请求
#define DEF_CHATMSG_RQ (DEF_BASE_PACKAGETYPE+5)
#define DEF_CHATMSG_RS (DEF_BASE_PACKAGETYPE+6)

//添加好友请求
#define DEF_ADD_FRIEND_RQ (DEF_BASE_PACKAGETYPE+7)
#define DEF_ADD_FRIEND_RS (DEF_BASE_PACKAGETYPE+8)

//下线请求
#define DEF_FRIEND_OFFLINE (DEF_BASE_PACKAGETYPE+9)


//注册结果
#define DEF_REGISTER_RS_SUC 0
#define DEF_REGISTER_NAME_EXISTS 1
#define DEF_REGISTER_TEL_EXISTS  2

//登录结果
#define DEF_LOGIN_RS_SUC 0
#define DEF_LOGIN_RS_NOT 1
#define DEF_LOGIN_RS_PASS 2

//请求聊天和回复请求聊天结果
#define DEF_CHATMSG_SUC 0
#define DEF_CHATMSG_FALL 1

//添加好友的结果(接受，拒绝，朋友下线，用户不存在)
#define DEF_ADD_FRIEND_SUC 0
#define DEF_ADD_FRIEND_FALL 1
#define DEF_ADD_FRIEND_OFFLINE 2
#define DEF_ADD_FRIEND_NONAME 3

//在线状态
#define DEF_STATUS_ONLINE 0
#define DEF_STATUS_OFFLINE 1

#define DEF_NAME_LEN 30
#define DEF_TEL_LEN  20
#define DEF_PASS_LEN 20
#define DEF_FEELING_LEN 100

//聊天内容长度
#define DEF_CHARMSG_LEN (1024*8)

using packageType =unsigned int;

//注册请求
struct PROT_REGISTER_INFO_RQ{

    packageType packType;//协议包类型（无符号整型数字）
    char name[DEF_NAME_LEN];
    char tel[DEF_TEL_LEN];
    char pass[DEF_PASS_LEN];

    PROT_REGISTER_INFO_RQ():packType(DEF_REGISTER_RQ){}

};

//回复注册请求
struct PROT_REGISTER_INFO_RS{

    packageType packType;//协议包类型（无符号整型数字）
    int result;

    PROT_REGISTER_INFO_RS(int _result):packType(DEF_REGISTER_RS),result(_result)
    {}


};


//登陆请求
struct PROT_LOGIN_INFO_RQ{

    packageType packType;//协议包类型（无符号整型数字）
    char tel[DEF_TEL_LEN];
    char pass[DEF_PASS_LEN];

    PROT_LOGIN_INFO_RQ():packType(DEF_LOGIN_RQ)
    {}

};

//回复登录请求
struct PROT_LOGIN_INFO_RS{

    packageType packType;//协议包类型（无符号整型数字）

     int result;//登录结果

    int userid;//用户唯一标识


    PROT_LOGIN_INFO_RS(int _result,int _userid):packType(DEF_LOGIN_RS),result(_result),userid(_userid)
    {}


};

//朋友和自己的信息
struct PROT_FRIEND_INFO{

    packageType packType;
    int userid;
    int iconid;//图片id
    int status;//在线状态
    char name[DEF_NAME_LEN];
    char feeling[DEF_FEELING_LEN];//个性签名
    PROT_FRIEND_INFO(int _userid,int _iconid,int _status):packType(DEF_FRIEND),userid(_userid),iconid(_iconid),status(_status)
    {}

};


//聊天请求
struct PROT_CHATMSG_RQ{

    packageType packType;//协议包类型（无符号整型数字）
    int myid;//我的id
    int friendid;//朋友的id
    char chatmsg[DEF_CHARMSG_LEN];//聊天内容

    PROT_CHATMSG_RQ(int _myid,int _friendid):packType(DEF_CHATMSG_RQ),myid(_myid),friendid(_friendid)
    {}

};

//回复聊天请求
struct PROT_CHATMSG_RS{

    packageType packType;//协议包类型（无符号整型数字）
    int fromid;//发出请求的id
    int destid;//接受者的id
    int result;//结果

    PROT_CHATMSG_RS(int _fromid,int _destid,int _result):packType(DEF_CHATMSG_RS),fromid(_fromid),destid(_destid),result(_result)
    {}

};

//添加好友请求
struct PROT_ADD_FRIEND_RQ{

    packageType packType;//协议包类型（无符号整型数字）
    int myid;//我的id
    char myname[DEF_NAME_LEN];//我的名字
    char friendname[DEF_NAME_LEN];//要添加的朋友的名字

    PROT_ADD_FRIEND_RQ(int _myid):packType(DEF_ADD_FRIEND_RQ),myid(_myid)
    {}

};

//回复添加好友请求
struct PROT_ADD_FRIEND_RS{

    packageType packType;//协议包类型（无符号整型数字）
    int fromid;//回复方的id
    int destid;//发出请求的id
    char fromname[DEF_NAME_LEN];//回复方的名字
    char destname[DEF_NAME_LEN];//发出请求的名字
    int result;//结果

    PROT_ADD_FRIEND_RS(int _fromid,int _destid,int _result):packType(DEF_ADD_FRIEND_RS),fromid(_fromid),destid(_destid),result(_result)
    {}

};

//下线请求协议
struct PROT_FRIEND_OFFLINE{

    packageType packType;//协议包类型（无符号整型数字）
    int myid;

    PROT_FRIEND_OFFLINE(int _myid):packType(DEF_FRIEND_OFFLINE),myid(_myid)
    {}


};

#endif //__DEF_H__


