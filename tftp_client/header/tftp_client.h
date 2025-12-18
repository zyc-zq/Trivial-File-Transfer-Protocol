#ifndef TFTP_CLIENT_H
#define TFTP_CLIENT_H

// 引入头文件
#include <myhead.h>
#include <errno.h>

/**
 * @brief TFTP 客户端类
 * 
 * 负责实现 TFTP 协议的客户端功能，包括连接服务器、上传文件和下载文件。
 * 核心原理是基于 UDP 协议进行数据包的交互。
 */
class TFTPClient
{
private:
    // 知识点：TFTP 默认端口通常是 69，但为了避免权限问题，本项目使用自定义端口 6666
    static const int PORT = 6666;       // 服务器端口号
    
    // 知识点：TFTP 数据包最大长度 = 2字节操作码 + 2字节块编号 + 512字节数据 = 516字节
    static const int BUFFER_SIZE = 516; // 协议包的大小

    int sfd;                        // 客户端套接字文件描述符 (Socket File Descriptor)
    struct sockaddr_in server_addr; // 服务器地址信息结构体 (存储 IP 和 端口)

    /**
     * @brief 执行下载任务 (Download)
     * 
     * 1. 提示用户输入文件名。
     * 2. 发送读请求 (RRQ) 给服务器。
     * 3. 循环接收数据包 (DATA)，并回复确认包 (ACK)。
     * 4. 将接收到的数据写入本地文件。
     * 
     * @return int 成功返回 0，失败返回 -1
     */
    int doDownload();    

    /**
     * @brief 执行上传任务 (Upload)
     * 
     * 1. 提示用户输入文件名。
     * 2. 发送写请求 (WRQ) 给服务器。
     * 3. 等待服务器回复 ACK 0。
     * 4. 循环读取本地文件，发送数据包 (DATA)，并等待 ACK。
     * 
     * @return int 成功返回 0，失败返回 -1
     */
    int doUpload();      

    // 辅助工具函数
    void clearScream();  // 清屏函数 (注意：原代码拼写为 clearScream，建议改为 clearScreen)
    void waitForInput(); // 吸收输入缓冲区的换行符，防止影响后续输入
    void showMenu();     // 打印交互菜单

public:
    /**
     * @brief 构造函数
     * 
     * 初始化 socket 资源，并设置服务器的目标地址。
     * 
     * @param serverIP 服务器的 IP 地址 (字符串格式，如 "192.168.1.10")
     */
    TFTPClient(const string &serverIP); 

    /**
     * @brief 析构函数
     * 
     * 释放 socket 资源，关闭文件描述符。
     */
    ~TFTPClient();                      

    /**
     * @brief 启动客户端
     * 
     * 进入主循环，显示菜单并根据用户输入执行相应功能。
     */
    void run(); 
};

#endif
