//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: interoperable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 10
#define BUFFERSIZE 1024

void handle_request(int client_socket) {
    char request[BUFFERSIZE];
    memset(request, 0, BUFFERSIZE);
    recv(client_socket, request, BUFFERSIZE, 0);

    printf("Request received: %s\n", request);

    char response[BUFFERSIZE];
    memset(response, 0, BUFFERSIZE);
    strcat(response, "HTTP/1.1 200 OK\r\n");
    strcat(response, "Content-Type: text/html\r\n");
    strcat(response, "Connection: close\r\n");
    strcat(response, "\r\n");
    strcat(response, "<html><body><h1>Hello, World!</h1></body></html>");

    send(client_socket, response, strlen(response), 0);
    close(client_socket);
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, BACKLOG) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server started on port %d\n", PORT);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        handle_request(client_socket);
    }

    close(server_socket);
    return 0;
}