//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080
#define MAX_MESSAGE_LENGTH 1024
#define MAX_NUM_CONNECTIONS 5

int main() {
    int listen_socket, conn_socket, bytes_received;
    struct sockaddr_in server_addr, client_addr;
    int addr_size = sizeof(struct sockaddr_in);
    char message[MAX_MESSAGE_LENGTH];

    // Create a socket
    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to a specific port
    if (bind(listen_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listen_socket, MAX_NUM_CONNECTIONS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Chat server is listening on port %d...\n", PORT);

    while (1) {
        // Accept a new connection
        conn_socket = accept(listen_socket, (struct sockaddr *) &client_addr, &addr_size);
        if (conn_socket < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Connection from %s established.\n", inet_ntoa(client_addr.sin_addr));

        // Receive message from client
        bytes_received = recv(conn_socket, message, MAX_MESSAGE_LENGTH, 0);
        if (bytes_received < 0) {
            perror("Receive failed");
            exit(EXIT_FAILURE);
        }

        printf("Received message: %s\n", message);

        // Send message back to client
        send(conn_socket, message, bytes_received, 0);

        // Close connection
        close(conn_socket);
    }

    close(listen_socket);
    return 0;
}