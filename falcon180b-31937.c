//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define MAX_REQUEST_SIZE 1024
#define MAX_RESPONSE_SIZE 4096

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    char request_buffer[MAX_REQUEST_SIZE];
    char response_buffer[MAX_RESPONSE_SIZE];
    int request_size;
    int response_size;

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(listen_fd, 5) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Web server started on port %d\n", PORT);

    while (1) {
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, sizeof(client_addr));
        if (conn_fd < 0) {
            printf("Error accepting connection\n");
            continue;
        }

        memset(request_buffer, 0, MAX_REQUEST_SIZE);
        request_size = recv(conn_fd, request_buffer, MAX_REQUEST_SIZE, 0);
        if (request_size <= 0) {
            printf("Error receiving request\n");
            close(conn_fd);
            continue;
        }

        response_size = sprintf(response_buffer, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: %d\r\n\r\n", strlen("Hello, World!"));
        response_buffer[response_size] = '\0';

        send(conn_fd, response_buffer, strlen(response_buffer), 0);
        close(conn_fd);
    }

    return 0;
}