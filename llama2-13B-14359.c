//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENT_LEN 1024

int main() {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[2048];
    int bytes_sent = 0;

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number for the server
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Read data from the client
        bytes_sent = read(client_sock, buffer, 2048);
        if (bytes_sent < 0) {
            perror("Read failed");
            close(client_sock);
            continue;
        }

        // Process the client data
        printf("Received message from client: %s\n", buffer);

        // Send a response back to the client
        char *message = "Hello, client!";
        bytes_sent = send(client_sock, message, strlen(message), 0);
        if (bytes_sent < 0) {
            perror("Send failed");
            close(client_sock);
            continue;
        }

        printf("Sent message to client: %s\n", message);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}