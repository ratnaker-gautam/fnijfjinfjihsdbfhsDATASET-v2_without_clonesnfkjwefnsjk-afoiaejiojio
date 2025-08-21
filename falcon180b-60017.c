//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 5
#define BUF_SIZE 1024

int main() {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    char buffer[BUF_SIZE];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        printf("Socket creation failed\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Bind failed\n");
        exit(1);
    }

    if (listen(listen_fd, BACKLOG) == -1) {
        printf("Listen failed\n");
        exit(1);
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        socklen_t addr_size = sizeof(client_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addr_size);
        if (conn_fd == -1) {
            printf("Accept failed\n");
            continue;
        }

        char* response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n";
        char* html = "<html><body><h1>Hello, World!</h1></body></html>";
        send(conn_fd, response, strlen(response), 0);
        send(conn_fd, html, strlen(html), 0);
        close(conn_fd);
    }

    close(listen_fd);
    return 0;
}