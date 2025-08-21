//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"

int main(int argc, char *argv[]) {

    int server_socket, client_socket, bytes_read;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    // Connect to server
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Accept incoming connections
    while (1) {
        // Clear buffer
        memset(buffer, 0, BUFFER_SIZE);

        // Accept client connection
        if ((client_socket = accept(server_socket, NULL, NULL)) == -1) {
            printf("Error accepting client connection\n");
            exit(1);
        }

        // Read client request
        bytes_read = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_read <= 0) {
            printf("Error reading client request\n");
            exit(1);
        }

        // Send request to server
        send(server_socket, buffer, bytes_read, 0);

        // Read server response
        bytes_read = recv(server_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_read <= 0) {
            printf("Error reading server response\n");
            exit(1);
        }

        // Send response to client
        send(client_socket, buffer, bytes_read, 0);

        // Close sockets
        close(client_socket);
    }

    return 0;
}