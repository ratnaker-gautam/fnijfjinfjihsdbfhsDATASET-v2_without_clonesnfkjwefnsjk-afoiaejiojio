//Falcon-180B DATASET v1.0 Category: Networking ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    int addrlen = sizeof(client_addr);

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        error_handling("socket failed");
        exit(1);
    }

    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("bind failed");
        exit(2);
    }

    if (listen(listen_fd, BACKLOG) < 0) {
        error_handling("listen");
        exit(3);
    }

    printf("Server is running on port %d\n", PORT);

    while (TRUE) {
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);
        if (conn_fd == -1) {
            error_handling("accept");
        }

        char buffer[BUF_SIZE];
        memset(buffer, 0, BUF_SIZE);

        int bytes_received = recv(conn_fd, buffer, BUF_SIZE, 0);
        if (bytes_received <= 0) {
            error_handling("recv");
        }

        printf("Received message: %s\n", buffer);

        send(conn_fd, "Message received", strlen("Message received"), 0);
    }

    close(listen_fd);
    return 0;
}

void error_handling(char *message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(1);
}