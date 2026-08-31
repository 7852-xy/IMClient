#include"TcpClient.h"
#include"mediator/TcpClientMediator.h"
TcpClient::TcpClient(INetMediator* p) {
    m_pInetMediator = p;
}
TcpClient::~TcpClient() {

}

// 初始化网络(加载库、创建套接字、连接服务器、创建接收数据的线程)
bool TcpClient::initNet() {

    // 1. 加载库
    WORD version = MAKEWORD(2, 2);
    WSADATA data = {};
    int err = WSAStartup(version, &data);
    if (err != 0) {
        cout << "TcpClient::WSAStartup fail" << endl;
        return false;
    }
    if (2 != HIBYTE(data.wVersion) && 2 != LOBYTE(data.wVersion)) {
        cout << "TcpClient::WSAStartup error" << endl;
        return false;
    }
    else {
        cout << "TcpClient::WSAStartup success" << endl;
    }

    // 2. 创建套接字 (TCP)
    m_sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (INVALID_SOCKET == m_sock) {
        cout << "TcpClient::socket error: " << WSAGetLastError() << endl;
        return false;
    }
    else {
        cout << "TcpClient::socket success" << endl;
    }

    // 3. 连接服务器
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(_TCP_PORT);
    addr.sin_addr.S_un.S_addr = inet_addr("127.0.0.1");
    err = connect(m_sock, (sockaddr*)&addr, sizeof(addr));
    if (err == SOCKET_ERROR) {
        cout << "TcpClient::connect error: " << WSAGetLastError() << endl;
        return false;
    }
    cout << "TcpClient::Connected to server." << endl;

	//4、创建接收数据的线程
	m_handle = (HANDLE)_beginthreadex(nullptr/*安全界别，空就代表默认安全级别*/,
		0/*堆栈大小，0代表使用默认堆栈大小1M*/,
		&recvThread/*线程函数的起始地址*/,
		this/*线程函数的参数列表*/,
		0/*初始化标志位，0代表创建即运行，suspand挂起*/,
		nullptr/*输出参数，操作系统给线程分配的线程id*/);

	return true;
}

//接收数据的线程函数(调用recvData函数)
unsigned _stdcall TcpClient::recvThread(void* lpVoid) {
    TcpClient* pThis = (TcpClient*)lpVoid;
    pThis->recvData();
    return 1;
}

//关闭网络(回收线程资源、主关闭套接字、卸载库)
void TcpClient::unInitNet() {

    //1、回收线程资源:操作系统会给线程分配3个资源:线程id、线程句柄、内核对象，引用计数器为2
    //结束线程函数，计数器-1
    m_bRunning = false;
    if (m_handle) {
        // 等一会，等线程函数运行到判断bool值的代码那行
        if (WAIT_TIMEOUT == WaitForSingleObject(m_handle/*等哪个线程，填线程的句柄*/, 5000/*等多少毫秒*/)) {
            /*timeout是超时，等待5000ms时间以后线程还没有结束工作*/
            //不要一开始就强制杀死线程
            TerminateThread(m_handle/*杀死哪个线程，填线程的句柄*/, -1/*退出码*/);
        }
        //关闭线程句柄，计数器-1
        CloseHandle(m_handle);
        m_handle = nullptr;
    }

    // 2、关闭套接字
    if (m_sock && INVALID_SOCKET != m_sock) {
        closesocket(m_sock);
    }

    // 3、卸载库
    WSACleanup();

}

//发送数据
bool TcpClient::sendData(char* data, int len, long to) {
    //1、校验传入参数是否合法
    if (!data || len < 1) {
        cout << "TcpClient::sendData paramater error" << endl;
        return false;
    }

    //2、先发数据长度len
    int nSendNum = send(m_sock, (char*)&len, sizeof(int), 0);
    if (SOCKET_ERROR == nSendNum) {
        cout << "TcpClient::sendData error" << WSAGetLastError() << endl;
        return false;
    }

    //3、再发数据内容data
    nSendNum = send(m_sock, data, len, 0);
    if (SOCKET_ERROR == nSendNum) {
        cout << "TcpClient::sendData error" << WSAGetLastError() << endl;
        return false;
    }

	return true;
}

// 接收数据
void TcpClient::recvData() {
    //记录一个包中累计接收数据的大小
    int nOffset = 0;
    int nRecvNum = 0;
    // 保存数据长度
    int packLen = 0;
    while (m_bRunning) {
        //nOffset 每次要清零
        nOffset = 0;
        //1、接收数据长度
        nRecvNum = recv(m_sock, (char*)&packLen, sizeof(int),0);

        if (nRecvNum > 0) {
            //2、按照数据长度packLen申请空间
            char* pPack = new char[packLen];
            // 3、循环接受一个包的数据内容
            while (packLen > 0) {//循环结束的条件是剩余空间大小为0，packLen记录剩余空间大小
                nRecvNum = recv(m_sock, pPack + nOffset, packLen, 0);
                if (nRecvNum > 0) {
                    //接受一个包的一部分数据以后
                    packLen -= nRecvNum;
                    nOffset += nRecvNum;
                }
                else {
                    cout << "TcpClient::recvData error" << WSAGetLastError() << endl;
                    break;
                }
            }
            // TOD0:,退出循环，说明接收数据内容成功，把数据的空间地址传给中介者类
            m_pInetMediator->transmiteData(pPack, packLen, m_sock);
            
        }
        else {
            cout << "TcpClient::recvData error" << WSAGetLastError() << endl;
            break;
        }

    }
}
