//Falcon-180B DATASET v1.0 Category: Firewall ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <pthread.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_REQUEST_SIZE 4096
#define WHITE_SPACE " \t\r\n"
#define HTTP_OK "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: %d\r\n\r\n"
#define HTTP_ERROR "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\nContent-Length: %d\r\n\r\n"
#define HTML_HEADER "<html><head><title>Firewall</title></head><body>"
#define HTML_FOOTER "</body></html>"

int main() {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char request[MAX_REQUEST_SIZE];
    char response[MAX_REQUEST_SIZE];
    int response_len;

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(listen_fd, BACKLOG) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        addr_size = sizeof(client_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addr_size);
        if (conn_fd == -1) {
            perror("accept");
            continue;
        }

        memset(request, 0, MAX_REQUEST_SIZE);
        if (recv(conn_fd, request, MAX_REQUEST_SIZE, 0) <= 0) {
            close(conn_fd);
            continue;
        }

        response_len = sprintf(response, HTTP_OK, strlen(HTML_HEADER) + strlen(HTML_FOOTER));
        send(conn_fd, response, response_len, 0);
        close(conn_fd);
    }

    return 0;
}