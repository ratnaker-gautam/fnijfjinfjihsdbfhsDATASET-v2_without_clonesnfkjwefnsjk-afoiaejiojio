//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080

int main() {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    int addr_len;

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("Socket creation error");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind error");
        exit(1);
    }

    if (listen(listen_fd, 5) < 0) {
        perror("Listen error");
        exit(1);
    }

    while (1) {
        addr_len = sizeof(client_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addr_len);
        if (conn_fd < 0) {
            perror("Accept error");
            exit(1);
        }

        printf("Connection established with client.\n");

        char request[1024];
        int num_bytes = recv(conn_fd, request, sizeof(request), 0);
        if (num_bytes <= 0) {
            perror("Recv error");
            exit(1);
        }

        printf("Received request: %s\n", request);

        char response[1024];
        snprintf(response, sizeof(response), "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Proxy Server</h1></body></html>");
        send(conn_fd, response, strlen(response), 0);

        printf("Sent response.\n");

        close(conn_fd);
    }

    close(listen_fd);

    return 0;
}