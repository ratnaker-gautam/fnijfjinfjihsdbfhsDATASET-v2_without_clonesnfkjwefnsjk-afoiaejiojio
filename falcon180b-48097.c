//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_REQUEST_SIZE 1024
#define MAX_RESPONSE_SIZE 8192

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char request[MAX_REQUEST_SIZE];
    char response[MAX_RESPONSE_SIZE];
    int response_len;
    int ret;

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    ret = bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    ret = listen(listen_socket, BACKLOG);
    if (ret == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Web server started on port %d\n", PORT);

    while (1) {
        memset(&client_addr, 0, sizeof(client_addr));
        socklen_t addr_size = sizeof(client_addr);
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &addr_size);
        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        memset(request, 0, MAX_REQUEST_SIZE);
        ret = recv(client_socket, request, MAX_REQUEST_SIZE, 0);
        if (ret <= 0) {
            printf("Error receiving request\n");
            close(client_socket);
            continue;
        }

        printf("Received request: %s\n", request);

        ret = send(client_socket, "HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n", 40, 0);
        if (ret <= 0) {
            printf("Error sending response\n");
            close(client_socket);
            continue;
        }

        close(client_socket);
    }

    close(listen_socket);
    return 0;
}