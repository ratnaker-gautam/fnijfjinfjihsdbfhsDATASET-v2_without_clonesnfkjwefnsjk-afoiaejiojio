//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    int listen_fd, conn_fd, read_size;
    struct sockaddr_in addr;
    char buffer[1024];
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    if (bind(listen_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }
    if (listen(listen_fd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    while (1) {
        conn_fd = accept(listen_fd, NULL, NULL);
        if (conn_fd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        printf("Got connection from %s\n", inet_ntoa(addr.sin_addr));
        read_size = read(conn_fd, buffer, sizeof(buffer));
        if (read_size < 0) {
            perror("read");
            exit(EXIT_FAILURE);
        }
        printf("Received: %s\n", buffer);
        send(conn_fd, "HTTP/1.1 200 OK\r\n\r\n", 26, 0);
        read_size = read(conn_fd, buffer, sizeof(buffer));
        if (read_size < 0) {
            perror("read");
            exit(EXIT_FAILURE);
        }
        printf("Received: %s\n", buffer);
        printf("Sent: %s\n", buffer);
        close(conn_fd);
    }
    return 0;
}