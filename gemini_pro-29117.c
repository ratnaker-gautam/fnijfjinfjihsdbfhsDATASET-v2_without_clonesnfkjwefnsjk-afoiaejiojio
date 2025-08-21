//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 5000
#define MAX_CLIENTS 10

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    int addrlen = sizeof(struct sockaddr_in);
    char buffer[1024];
    int i;

    // Create a TCP socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(1);
    }

    // Set the server address
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(server_socket, (struct sockaddr *)&server_address, addrlen) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        // Accept an incoming connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_address, &addrlen);
        if (client_socket == -1) {
            perror("accept");
            exit(1);
        }

        // Send a welcome message to the client
        strcpy(buffer, "Welcome to the server!\n");
        send(client_socket, buffer, strlen(buffer), 0);

        // Receive messages from the client
        while (1) {
            recv(client_socket, buffer, sizeof(buffer), 0);
            if (strlen(buffer) == 0) {
                break;
            }

            // Print the message to the console
            printf("Client: %s\n", buffer);

            // Send a message back to the client
            strcpy(buffer, "I understand. Here is your result.\n");
            send(client_socket, buffer, strlen(buffer), 0);

            // Clear the buffer
            memset(buffer, 0, sizeof(buffer));
        }

        // Close the client socket
        close(client_socket);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}