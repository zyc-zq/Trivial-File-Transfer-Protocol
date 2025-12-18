# TFTP Server & Client (C++)

[![C++](https://img.shields.io/badge/Language-C++11-blue.svg)](https://isocpp.org/)
[![Build](https://img.shields.io/badge/Build-CMake-green.svg)](https://cmake.org/)
[![License](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

一个轻量级的、基于 RFC 1350 标准的 TFTP (Trivial File Transfer Protocol) 客户端与服务端实现。
本项目采用 C++11 编写，旨在帮助开发者理解网络编程（Socket API）及 TFTP 协议的核心机制。

## 📖 项目简介

该项目包含两个独立的部分：

1. **TFTP Server**: 监听特定端口（默认 6666），处理来自客户端的读写请求。
2. **TFTP Client**: 提供交互式命令行界面，支持文件的上传与下载。

项目代码结构清晰，注释详细，非常适合作为学习 Linux 网络编程和 UDP 协议的实战案例。

## ✨ 功能特性

- **协议支持**: 实现了 TFTP 的核心功能，包括 `RRQ` (读请求)、`WRQ` (写请求)、`DATA` (数据包)、`ACK` (确认包) 和 `ERROR` (错误包)。
- **传输模式**: 仅支持 `octet` (二进制) 模式，确保图片、视频等文件的无损传输。
- **可靠传输**: 基于 UDP 实现 Stop-and-Wait (停等) 协议，保证数据传输的顺序性和完整性。
- **自定义端口**: 服务端默认监听 `6666` 端口（避开系统保留的 69 端口，无需 Root 权限）。
- **交互友好**: 客户端提供简单的菜单操作，易于上手。

## 📂 目录结构

```
.
├── tftp_server/        # 服务端代码
│   ├── header/         # 头文件 (tftp_server.h)
│   ├── src/            # 源代码 (tftp_server.cpp, main.cpp)
│   └── CMakeLists.txt  # CMake 构建脚本
├── tftp_client/        # 客户端代码
│   ├── header/         # 头文件 (tftp_client.h)
│   ├── src/            # 源代码 (tftp_client.cpp, main.cpp)
│   └── CMakeLists.txt  # CMake 构建脚本
└── README.md           # 详细教程文档
```

## 🚀 快速开始

### 环境要求

- Linux / Unix 环境 (或 Windows WSL)
- g++ 编译器 (支持 C++11)
- CMake (可选，建议 3.0+)

### 1. 编译项目

#### 方法 A: 使用 CMake (推荐)

**编译服务端:**

```bash
cd tftp_server
mkdir build && cd build
cmake ..
make
```

**编译客户端:**

```bash
cd tftp_client
mkdir build && cd build
cmake ..
make
```

#### 方法 B: 使用 g++ 直接编译

**编译服务端:**

```bash
cd tftp_server
g++ -o server src/main.cpp src/tftp_server.cpp -Iheader -std=c++11
```

**编译客户端:**

```bash
cd tftp_client
g++ -o client src/main.cpp src/tftp_client.cpp -Iheader -std=c++11
```

### 2. 运行与测试

#### 启动服务端

服务端启动后会监听 6666 端口，并指定当前目录（或指定目录）作为文件根目录。

```bash
# 在 tftp_server 目录下
./server
```

#### 启动客户端

客户端启动时需要指定服务端的 IP 地址。

```bash
# 在 tftp_client 目录下
# 假设服务端在本地运行
./client 127.0.0.1
```

#### 交互操作

客户端启动后将显示操作菜单：

```text
1. 下载文件 (Download)
2. 上传文件 (Upload)
3. 退出 (Exit)
```

- 选择 `1` 输入文件名即可从服务端下载文件。
- 选择 `2` 输入文件名即可将本地文件上传至服务端。

## 📝 协议细节

- **端口**: Server 监听 `6666` (UDP)。
- **Block Size**: 512 字节数据 + 4 字节头部 = 516 字节包大小。
- **Timeout**: 简单的超时重传机制（依赖 `recvfrom` 超时或阻塞模型）。

## 🤝 贡献

欢迎提交 Issue 或 Pull Request 来改进代码或增加新特性！

## 📄 许可证

本项目采用 [MIT License](LICENSE) 开源。
