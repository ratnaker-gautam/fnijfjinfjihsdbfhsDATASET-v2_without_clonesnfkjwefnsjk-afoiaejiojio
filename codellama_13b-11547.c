//Code Llama-13B DATASET v1.0 Category: Networking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, new_sock, bytes_received;
    char buffer[MAX_BUFFER_SIZE];
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setup server address
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to address
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    // Accept incoming connections
    while (1) {
        new_sock = accept(sock, (struct sockaddr *)&client, &client_len);
        if (new_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("New client connected: %s\n", inet_ntoa(client.sin_addr));

        // Read data from client
        bytes_received = recv(new_sock, buffer, MAX_BUFFER_SIZE, 0);
        if (bytes_received < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        printf("Received %d bytes: %s\n", bytes_received, buffer);

        // Send data back to client
        if (send(new_sock, buffer, bytes_received, 0) < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }

        // Close connection
        close(new_sock);
    }

    return 0;
}