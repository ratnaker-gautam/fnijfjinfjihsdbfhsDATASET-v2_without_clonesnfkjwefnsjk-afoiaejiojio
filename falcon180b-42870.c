//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS];
    int opt = 1;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    int addrlen = sizeof(client_addr[0]);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set options on the socket
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        exit(1);
    }

    // Fill in server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        printf("Waiting for client to connect...\n");
        // Accept a connection
        if ((client_socket[0] = accept(server_socket, (struct sockaddr *)&client_addr[0], (socklen_t*)&addrlen)) < 0) {
            printf("Error accepting connection\n");
            exit(1);
        }
        printf("Client connected\n");

        // Receive data from client
        memset(buffer, 0, BUFFER_SIZE);
        if (recv(client_socket[0], buffer, BUFFER_SIZE, 0) <= 0) {
            printf("Error receiving data from client\n");
            exit(1);
        }
        printf("Received data: %s\n", buffer);

        // Send response to client
        strcpy(buffer, "Response from server");
        if (send(client_socket[0], buffer, strlen(buffer), 0) <= 0) {
            printf("Error sending data to client\n");
            exit(1);
        }
        printf("Response sent to client\n");

        // Close client socket
        close(client_socket[0]);
        printf("Client disconnected\n");
    }

    return 0;
}