//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUF_SIZE 1024
#define QOS_PORT 8080
#define QOS_ADDR "127.0.0.1"

int main(int argc, char *argv[]) {
    int sock, ret;
    struct sockaddr_in server_addr, client_addr;
    char buf[BUF_SIZE];
    socklen_t client_size;
    int opt = 1;
    char *response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(QOS_PORT);
    server_addr.sin_addr.s_addr = inet_addr(QOS_ADDR);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr))) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 5)) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        client_size = sizeof(client_addr);
        ret = accept(sock, (struct sockaddr *)&client_addr, &client_size);
        if (ret == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        send(ret, response, strlen(response), 0);
        close(ret);
    }

    return 0;
}