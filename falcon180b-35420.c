//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_REQUEST_LENGTH 1024
#define MAX_RESPONSE_LENGTH 8192

int main() {
    int listen_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_size;

    char *response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n";
    char request[MAX_REQUEST_LENGTH];
    char response_buffer[MAX_RESPONSE_LENGTH];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(listen_fd, 5) == -1) {
        printf("Error listening socket\n");
        exit(1);
    }

    printf("Server started on port %d\n", PORT);

    while (1) {
        client_size = sizeof(client_addr);
        client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_size);
        if (client_fd == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        memset(request, 0, MAX_REQUEST_LENGTH);
        if (recv(client_fd, request, MAX_REQUEST_LENGTH, 0) == -1) {
            printf("Error receiving request\n");
            close(client_fd);
            continue;
        }

        printf("Received request: %s", request);

        strcpy(response_buffer, response);
        strcat(response_buffer, "Hello, World!");

        if (send(client_fd, response_buffer, strlen(response_buffer), 0) == -1) {
            printf("Error sending response\n");
            close(client_fd);
            continue;
        }

        close(client_fd);
    }

    return 0;
}