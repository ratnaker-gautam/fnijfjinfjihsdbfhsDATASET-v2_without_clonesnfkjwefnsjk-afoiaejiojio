//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 8080
#define MAX_REQUEST_SIZE 1024

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_size;
    char request[MAX_REQUEST_SIZE];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(listen_socket, 5) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        client_size = sizeof(client_addr);
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &client_size);
        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        memset(request, 0, MAX_REQUEST_SIZE);
        if (recv(client_socket, request, MAX_REQUEST_SIZE, 0) == -1) {
            printf("Error receiving request\n");
            close(client_socket);
            continue;
        }

        printf("Received request: %s\n", request);

        char response[MAX_REQUEST_SIZE];
        strcpy(response, "HTTP/1.1 200 OK\r\n");
        strcat(response, "Content-Type: text/html\r\n");
        strcat(response, "Content-Length: 1024\r\n\r\n");
        strcat(response, "<html><body><h1>Hello, World!</h1></body></html>");

        if (send(client_socket, response, strlen(response), 0) == -1) {
            printf("Error sending response\n");
        }

        close(client_socket);
    }

    close(listen_socket);
    return 0;
}