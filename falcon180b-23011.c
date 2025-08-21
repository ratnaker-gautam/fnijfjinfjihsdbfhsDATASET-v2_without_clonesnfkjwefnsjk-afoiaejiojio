//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 5
#define BUFFERSIZE 1024

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_size;
    char buffer[BUFFERSIZE];

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket.\n");
        return 1;
    }

    // Set socket options
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Error setting socket options.\n");
        return 1;
    }

    // Bind socket to IP and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket.\n");
        return 1;
    }

    // Listen for connections
    if (listen(server_socket, BACKLOG) < 0) {
        printf("Error listening on socket.\n");
        return 1;
    }

    // Accept connections and handle requests
    while (1) {
        // Accept connection
        client_size = sizeof(client_addr);
        if ((client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_size)) < 0) {
            printf("Error accepting connection.\n");
            continue;
        }

        // Handle request
        char* response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n<html><body><h1>Hello, world!</h1></body></html>";
        send(client_socket, response, strlen(response), 0);

        // Close connection
        close(client_socket);
    }

    return 0;
}