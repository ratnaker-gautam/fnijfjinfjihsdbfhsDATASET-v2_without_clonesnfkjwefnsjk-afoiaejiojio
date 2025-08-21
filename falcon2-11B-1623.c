//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#define SERVER_PORT 8080

// Server
int main() {
    int server_socket = -1, new_socket = -1, addr_len = sizeof(struct sockaddr_in);
    struct sockaddr_in client_addr;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set up server address structure
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to address structure
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error on binding");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    listen(server_socket, 3);

    while (1) {
        // Accept incoming connection
        if ((new_socket = accept(server_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addr_len)) < 0) {
            perror("Error on accept");
            exit(EXIT_FAILURE);
        }

        // Handle incoming connection
        char buffer[256];
        while (1) {
            if (read(new_socket, buffer, sizeof(buffer)) < 0) {
                perror("Error reading from socket");
                exit(EXIT_FAILURE);
            }

            printf("%s", buffer);

            // Send message back to client
            if (write(new_socket, "Message received from server\n", strlen("Message received from server\n")) < 0) {
                perror("Error writing to socket");
                exit(EXIT_FAILURE);
            }
        }
    }

    return 0;
}