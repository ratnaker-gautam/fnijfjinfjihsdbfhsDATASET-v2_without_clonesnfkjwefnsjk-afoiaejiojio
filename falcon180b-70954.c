//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_REQUEST_SIZE 1024
#define DOCUMENT_ROOT "."

int main(int argc, char *argv[]) {
    int listen_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_size;
    char *response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n<html><body><h1>Welcome to the Simple Web Server!</h1></body></html>";
    char request[MAX_REQUEST_SIZE];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(listen_fd, BACKLOG) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        client_size = sizeof(client_addr);
        client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_size);
        if (client_fd == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        memset(request, 0, MAX_REQUEST_SIZE);
        if (recv(client_fd, request, MAX_REQUEST_SIZE, 0) == -1) {
            printf("Error receiving request\n");
            close(client_fd);
            continue;
        }

        if (send(client_fd, response, strlen(response), 0) == -1) {
            printf("Error sending response\n");
            close(client_fd);
            continue;
        }

        close(client_fd);
    }

    return 0;
}