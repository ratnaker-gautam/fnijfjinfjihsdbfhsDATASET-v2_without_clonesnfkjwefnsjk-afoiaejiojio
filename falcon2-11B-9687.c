//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int request_handler(int sockfd, struct sockaddr_in *client_addr, char *buf, int buf_size) {
    int request_len = recv(sockfd, buf, buf_size, 0);
    if (request_len < 0) {
        perror("recv");
        return -1;
    }
    printf("Received HTTP request:\n%s\n", buf);
    char response[100] = "HTTP/1.1 200 OK\r\nContent-Length: 10\r\n\r\nHello, World!\n";
    send(sockfd, response, strlen(response), 0);
    return 0;
}

int main() {
    int listen_fd, conn_fd, i;
    struct sockaddr_in server_addr, client_addr;
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);
    if (bind(listen_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }
    if (listen(listen_fd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    for (i = 0; i < 1000; i++) {
        conn_fd = accept(listen_fd, (struct sockaddr*)&client_addr, (socklen_t*)&i);
        if (conn_fd < 0) {
            perror("accept");
            continue;
        }
        request_handler(conn_fd, &client_addr, (char*)malloc(1024), 1024);
        close(conn_fd);
    }
    close(listen_fd);
    return 0;
}