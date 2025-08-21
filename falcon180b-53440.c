//Falcon-180B DATASET v1.0 Category: Networking ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS], max_socket, new_socket, i;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    int addrlen, bytes_received;
    char *message = "Welcome to the chat server!\r\n";

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen on socket
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port 8080\n");

    while (1) {
        // Accept new client connections
        addrlen = sizeof(client_addr[0]);
        if ((new_socket = accept(server_socket, (struct sockaddr *)&client_addr[0], &addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("New client connected with IP address: %s and port: %d\n", inet_ntoa(client_addr[0].sin_addr), ntohs(client_addr[0].sin_port));

        // Send welcome message to new client
        send(new_socket, message, strlen(message), 0);

        // Add new client socket to array
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i] == 0) {
                client_socket[i] = new_socket;
                break;
            }
        }

        // Check if maximum number of clients has been reached
        if (i == MAX_CLIENTS) {
            send(new_socket, "Server is full. Please try again later.\r\n", strlen("Server is full. Please try again later.\r\n"), 0);
            close(new_socket);
        }
    }

    return 0;
}