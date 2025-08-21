//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

// Function to handle client request
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    char request_line[BUFFER_SIZE];
    char method[10];
    char uri[1024];
    char version[10];
    int i, j;

    // Read request line
    bzero(buffer, BUFFER_SIZE);
    read(client_socket, buffer, BUFFER_SIZE);
    sscanf(buffer, "%s %s %s", method, uri, version);

    // Log request
    printf("Received request: %s %s %s\n", method, uri, version);

    // Forward request to server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    bzero(&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
    connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));

    sprintf(buffer, "%s %s %s\r\n", method, uri, version);
    write(server_socket, buffer, strlen(buffer));

    bzero(buffer, BUFFER_SIZE);
    read(server_socket, buffer, BUFFER_SIZE);

    close(server_socket);

    // Send response to client
    send(client_socket, buffer, strlen(buffer), 0);
    close(client_socket);
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    bzero(&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "0.0.0.0", &server_addr.sin_addr);
    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_socket, 5);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        printf("Accepted connection from %s:%d\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));
        handle_client(client_socket);
    }

    return 0;
}