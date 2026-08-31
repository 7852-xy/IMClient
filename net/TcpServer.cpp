#include"TcpServer.h"
#include"mediator/TcpServerMediator.h"

TcpServer::TcpServer(INetMediator* p) {
    m_pInetMediator = p;
}
TcpServer::~TcpServer() {

}

// 初始化网络（加载库、创建套接字、绑定、监听、接受连接）
bool TcpServer::initNet() {

    // 1. 加载库
    WORD version = MAKEWORD(2, 2);
    WSADATA data = {};
    int err = WSAStartup(version, &data);
    if (err != 0) {
        cout << "TcpServer::WSAStartup fail" << endl;
        return false;
    }
    if (2 != HIBYTE(data.wVersion) && 2 != LOBYTE(data.wVersion)) {
        cout << "TcpServer::WSAStartup error" << endl;
        return false;
    }
    else {
        cout << "TcpServer::WSAStartup sucess" << endl;
    }

    // 2. 创建套接字 (TCP)
    m_sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (INVALID_SOCKET == m_sock) {
        cout << "TcpServer::socket error: " << WSAGetLastError() << endl;
        return false;
    }
    else {
        cout << "TcpServer::socket success" << endl;
    }

    // 3. 绑定IP和端口号
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(_TCP_PORT);
    addr.sin_addr.S_un.S_addr = INADDR_ANY;
    err = bind(m_sock, (sockaddr*)&addr, sizeof(addr));
    if (SOCKET_ERROR == err) {
        cout << "TcpServer::bind error: " << WSAGetLastError() << endl;
        return false;
    }
    else {
        cout << "TcpServer::bind success" << endl;
    }

    // 4. 监听
    err = listen(m_sock, _LISTEN_QUEUE_LEN/*等待连接的队列的最大长度*/);
    if (SOCKET_ERROR == err) {
        cout << "TcpServer::listen error" << WSAGetLastError() << endl;
        return false;
    }
    else {
        cout << "TcpServer::listen success" << endl;
    }

    // 5、接受连接，阻塞，创建线程
    HANDLE handle = (HANDLE)_beginthreadex(nullptr, 0, &acceptThread, this, 0, nullptr);
    //保存线程句柄
    if (handle) {
        m_listHandle.push_back(handle);
    }

    return true;
}

//接受连接的线程
unsigned _stdcall TcpServer::acceptThread(void* lpVoid) {

    TcpServer* pThis = (TcpServer*)lpVoid;
    sockaddr_in clientAddr{};
    int size = sizeof(clientAddr);
    SOCKET sock = INVALID_SOCKET;
    HANDLE handle = nullptr;
    //保存线程id
    unsigned int threadId = 0;
    while (pThis->m_bRunning) {
        sock = accept(pThis->m_sock, (sockaddr*)&clientAddr, &size);
        if (INVALID_SOCKET == sock) {
            cout << "TcpServer::accept error" << WSAGetLastError() << endl;
        }
        else {
            //接受连接成功才是客户端和服务端真正连接成功，打印客户端的ip地址
            cout << "TcpServer::accept success:" << inet_ntoa(clientAddr.sin_addr) << endl;
            //接受连接成功，创建新线程保持连接（发送数据）
            handle = (HANDLE)_beginthreadex(nullptr, 0, &recvThread, pThis, 0, &threadId);
            //保存线程句柄
            if (handle) {
                pThis->m_listHandle.push_back(handle);
            }
            
            //保存到map，线程id和socket对应
            pThis->m_mapThreadIdToSocket[threadId] = sock;
        }
    }
    return 1;
}

//接收数据的线程函数(调用recvData函数)
unsigned _stdcall TcpServer::recvThread(void* lpVoid) {
    TcpServer* pThis = (TcpServer*)lpVoid;
    pThis->recvData();
    return 1;
}

// 关闭网络
void TcpServer::unInitNet() {

    //1、回收线程资源:操作系统会给线程分配3个资源:线程id、线程句柄、内核对象，引用计数器为2
    //结束线程函数，计数器-1
    m_bRunning = false;
    HANDLE handle = nullptr;
    for (auto ite = m_listHandle.begin(); ite != m_listHandle.end();) {
        // 取出保存的句柄
        handle = *ite;
        // 回收句柄
        if (handle) {
            if (WAIT_TIMEOUT == WaitForSingleObject(handle, 5000)) {
                TerminateThread(handle, -1);
            }
        }
        //关闭线程句柄，计数器-1
        CloseHandle(m_handle);
        m_handle = nullptr;
        //把无效节点移除
        ite = m_listHandle.erase(ite);
    }
        

    // 2、关闭套接字
    if (m_sock && INVALID_SOCKET != m_sock) {
        closesocket(m_sock);
    }
    SOCKET s = INVALID_SOCKET;
    for (auto ite = m_mapThreadIdToSocket.begin(); ite != m_mapThreadIdToSocket.end();) {
        //取出当前节点保存的socket
        s = ite->second;
        // 关闭套接字
        if (s && INVALID_SOCKET != s) {
            closesocket(s);
        }
        //把无效节点从map中移除(erase会返回下个有效节点)
        ite = m_mapThreadIdToSocket.erase(ite);
    }

    // 3、卸载库
    WSACleanup();

}

//发送数据
bool TcpServer::sendData(char* data, int len, long to) {
    //1、校验传入参数是否合法
    if (!data || len < 1) {
        cout << "TcpServer::sendData paramater error" << endl;
        return false;
    }

    //2、先发数据长度len
    int nSendNum = send(to, (char*)&len, sizeof(int), 0);
    if (SOCKET_ERROR == nSendNum) {
        cout << "TcpServer::sendData error" << WSAGetLastError() << endl;
        return false;
    }

    //3、再发数据内容data
    nSendNum = send(to, data, len, 0);
    if (SOCKET_ERROR == nSendNum) {
        cout << "TcpServer::sendData error" << WSAGetLastError() << endl;
        return false;
    }

	return true;
}

// 接收数据
void TcpServer::recvData() {

    //休眠一会(为了保证acceptThread把SOCKET保存到map中)
    Sleep(5);
    //取出当前线程对用的socket
    //获取线程id
    unsigned int threadId = GetCurrentThreadId();
    // 根据线程id获取socket
    SOCKET s = INVALID_SOCKET;
    if (m_mapThreadIdToSocket.find(threadId) != m_mapThreadIdToSocket.end()) {
        s = m_mapThreadIdToSocket[threadId];
    }
    else {
        // map中没有保存当前线程的socket
        cout << "TcpServer::recvData socket error" << endl;
        return ;
    }

    //记录一个包中累计接收数据的大小
    int nOffset = 0;
    int nRecvNum = 0;
    // 保存数据长度
    int packLen = 0;
    while (m_bRunning) {
        //nOffset 每次要清零
        nOffset = 0;
        //1、接收数据长度
        nRecvNum = recv(s, (char*)&packLen, sizeof(int), 0);

        if (nRecvNum > 0) {
            //2、按照数据长度packLen申请空间
            char* pPack = new char[packLen];
            // 3、循环接受一个包的数据内容
            while (packLen > 0) {//循环结束的条件是剩余空间大小为0，packLen记录剩余空间大小
                nRecvNum = recv(s, pPack + nOffset, packLen, 0);
                if (nRecvNum > 0) {
                    //接受一个包的一部分数据以后
                    packLen -= nRecvNum;
                    nOffset += nRecvNum;
                }
                else {
                    cout << "TcpServer::recvData error" << WSAGetLastError() << endl;
                    break;
                }
            }
            // TOD0:,退出循环，说明接收数据内容成功，把数据的空间地址传给中介者类
            m_pInetMediator->transmiteData(pPack, packLen,s);

        }
        else {
            cout << "TcpServer::recvData error" << WSAGetLastError() << endl;
            break;
        }
    }

}
