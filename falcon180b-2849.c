//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int server_socket, client_socket[MAX_CLIENTS], max_socket, addrlen, new_socket, i;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];

    char buffer[BUFFER_SIZE];
    int bytes_received;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Failed to create socket\n");
        exit(EXIT_FAILURE);
    }

    // Initialize server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to an address and port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Failed to bind socket\n");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Failed to listen on socket\n");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);

    addrlen = sizeof(struct sockaddr_in);
    max_socket = server_socket;

    while (1) {
        // Accept a new connection
        if ((new_socket = accept(server_socket, (struct sockaddr *)&client_addr[MAX_CLIENTS - 1], (socklen_t*)&addrlen)) < 0) {
            printf("Failed to accept connection\n");
            exit(EXIT_FAILURE);
        }

        printf("New client connected with IP address: %s and port: %d\n", inet_ntoa(client_addr[MAX_CLIENTS - 1].sin_addr), ntohs(client_addr[MAX_CLIENTS - 1].sin_port));

        // Add the new socket to the list of clients
        for (i = 0; i < MAX_CLIENTS - 1; i++) {
            if (client_socket[i] == 0) {
                client_socket[i] = new_socket;
                break;
            }
        }

        if (i == MAX_CLIENTS - 1) {
            printf("Maximum number of clients reached\n");
            close(new_socket);
        } else {
            max_socket = new_socket;
        }
    }

    close(server_socket);
    return 0;
}