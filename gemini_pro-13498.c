//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// A simple and fun TCP/IP server program
int main() {
    // Create a socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set up the server address
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_socket, 10) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept an incoming connection
    int client_socket = accept(server_socket, NULL, NULL);
    if (client_socket == -1) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Receive a message from the client
    char message[1024];
    memset(message, 0, sizeof(message));
    if (recv(client_socket, message, sizeof(message), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Print the message from the client
    printf("Received message: %s\n", message);

    // Send a message back to the client
    const char *response = "Hello from the server!";
    if (send(client_socket, response, strlen(response), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Close the client socket
    close(client_socket);

    // Close the server socket
    close(server_socket);

    return EXIT_SUCCESS;
}