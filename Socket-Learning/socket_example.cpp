// 示例：C++20 标准的 TCP socket 使用示例（适用于 POSIX / Linux）
// 中文注释，并在函数签名处标注每个参数的含义和类型。

#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#include <cstring>
#include <iostream>

using std::cout;
using std::cerr;
using std::endl;

// create_server
// 参数：
//  - port: const char* ，要监听的端口号（字符串形式），例如 "8080"。类型：const char*
// 返回：void（示例程序直接运行并阻塞在 accept）
void create_server(const char* port) {
    // getaddrinfo 参数说明（这里只演示常用用法）：
    // hints: struct addrinfo* ，用于指定查询偏好。类型：struct addrinfo*
    // servname (port): const char* ，服务或端口的字符串。类型：const char*

    struct addrinfo hints{};
    struct addrinfo* res;

    hints.ai_family = AF_UNSPEC;     // IPv4 或 IPv6（int）
    hints.ai_socktype = SOCK_STREAM; // TCP（int）
    hints.ai_flags = AI_PASSIVE;     // 用于被动绑定（int）

    int rv = getaddrinfo(nullptr, port, &hints, &res);
    if (rv != 0) {
        cerr << "getaddrinfo: " << gai_strerror(rv) << endl;
        return;
    }

    int listen_fd = -1;

    // 遍历结果，尝试创建 socket、bind
    for (struct addrinfo* p = res; p != nullptr; p = p->ai_next) {
        // socket 参数说明：
        //  - domain: int （地址族，如 AF_INET、AF_INET6）
        //  - type: int （套接字类型，如 SOCK_STREAM）
        //  - protocol: int （通常为 0，表示根据 type 选择默认协议）
        listen_fd = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
        if (listen_fd == -1) continue;

        // 设置 SO_REUSEADDR，避免重启服务时端口被占用
        int yes = 1;
        setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

        // bind 参数说明：
        //  - sockfd: int （socket 描述符）
        //  - addr: const struct sockaddr* （地址结构，通常来自 addrinfo->ai_addr）
        //  - addrlen: socklen_t （地址长度）
        if (bind(listen_fd, p->ai_addr, p->ai_addrlen) == 0) {
            // 绑定成功
            break;
        }

        close(listen_fd);
        listen_fd = -1;
    }

    freeaddrinfo(res);

    if (listen_fd == -1) {
        cerr << "Failed to bind any address" << endl;
        return;
    }

    // listen 参数说明：
    //  - sockfd: int （监听 socket 描述符）
    //  - backlog: int （连接队列长度建议，系统决定实际值）
    if (listen(listen_fd, 10) == -1) {
        cerr << "listen failed" << endl;
        close(listen_fd);
        return;
    }

    cout << "Server listening on port " << port << endl;

    while (true) {
        struct sockaddr_storage client_addr;
        socklen_t addr_len = sizeof(client_addr);

        // accept 参数说明：
        //  - sockfd: int （监听 socket）
        //  - addr: struct sockaddr* （用于输出客户端地址）
        //  - addrlen: socklen_t* （输入输出，传入缓冲大小，返回实际长度）
        int client_fd = accept(listen_fd, (struct sockaddr*)&client_addr, &addr_len);
        if (client_fd == -1) {
            cerr << "accept failed" << endl;
            continue;
        }

        // 将客户端地址转换为可读字符串
        char host[NI_MAXHOST];
        char serv[NI_MAXSERV];
        if (getnameinfo((struct sockaddr*)&client_addr, addr_len, host, sizeof(host), serv, sizeof(serv),
                        NI_NUMERICHOST | NI_NUMERICSERV) == 0) {
            cout << "Accepted connection from " << host << ":" << serv << endl;
        }

        // 接收数据（示例：一次性读取最多 1024 字节）
        // recv 参数说明：
        //  - sockfd: int （连接 socket 描述符）
        //  - buf: void* （数据缓冲区）
        //  - len: size_t （缓冲区长度）
        //  - flags: int （标志，通常为 0）
        char buf[1024];
        ssize_t n = recv(client_fd, buf, sizeof(buf) - 1, 0);
        if (n > 0) {
            buf[n] = '\0';
            cout << "Received: " << buf << endl;

            const char* reply = "Hello from server\n";
            // send 参数说明：
            //  - sockfd: int （连接 socket）
            //  - buf: const void* （要发送的数据）
            //  - len: size_t （数据长度）
            //  - flags: int （标志，通常为 0）
            send(client_fd, reply, strlen(reply), 0);
        }

        close(client_fd);
    }

    close(listen_fd);
}

// create_client
// 参数：
//  - host: const char* ，服务器地址，域名或点分十进制 IP（类型：const char*）
//  - port: const char* ，服务器端口（字符串），例如 "8080"（类型：const char*）
void create_client(const char* host, const char* port) {
    struct addrinfo hints{};
    struct addrinfo* res;

    hints.ai_family = AF_UNSPEC;     // IPv4 或 IPv6（int）
    hints.ai_socktype = SOCK_STREAM; // TCP（int）

    int rv = getaddrinfo(host, port, &hints, &res);
    if (rv != 0) {
        cerr << "getaddrinfo: " << gai_strerror(rv) << endl;
        return;
    }

    int sockfd = -1;
    for (struct addrinfo* p = res; p != nullptr; p = p->ai_next) {
        sockfd = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
        if (sockfd == -1) continue;

        // connect 参数说明：
        //  - sockfd: int （socket 描述符）
        //  - addr: const struct sockaddr* （目标地址）
        //  - addrlen: socklen_t （地址长度）
        if (connect(sockfd, p->ai_addr, p->ai_addrlen) == 0) {
            break; // 连接成功
        }

        close(sockfd);
        sockfd = -1;
    }

    freeaddrinfo(res);

    if (sockfd == -1) {
        cerr << "Failed to connect to " << host << ":" << port << endl;
        return;
    }

    const char* msg = "Hi from client\n";
    send(sockfd, msg, strlen(msg), 0);

    char buf[1024];
    ssize_t n = recv(sockfd, buf, sizeof(buf) - 1, 0);
    if (n > 0) {
        buf[n] = '\0';
        cout << "Server replied: " << buf << endl;
    }

    close(sockfd);
}

int main(int argc, char* argv[]) {
    // 使用说明：
    //  ./socket_example server <port>   启动服务器，监听端口
    //  ./socket_example client <host> <port>   连接服务器并发送示例消息

    if (argc < 3) {
        cerr << "Usage:\n  socket_example server <port>\n  socket_example client <host> <port>" << endl;
        return 1;
    }

    std::string mode = argv[1];
    if (mode == "server") {
        // argv[2]: port（类型：char*，传递给 create_server 为 const char*）
        create_server(argv[2]);
    } else if (mode == "client") {
        if (argc < 4) {
            cerr << "client mode requires host and port" << endl;
            return 1;
        }
        // argv[2]: host（类型：char*）
        // argv[3]: port（类型：char*）
        create_client(argv[2], argv[3]);
    } else {
        cerr << "Unknown mode: " << mode << endl;
        return 1;
    }

    return 0;
}
