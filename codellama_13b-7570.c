//Code Llama-13B DATASET v1.0 Category: Network Topology Mapper ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_BUFFER 1024

int main() {
    int sock, n;
    char buffer[MAX_BUFFER];
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Initialize the server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8000);

    // Bind the socket to the server address
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Server listening on port 8000...\n");

    while (1) {
        // Accept an incoming connection
        int client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
        if (client_sock < 0) {
            perror("Accept failed");
            exit(1);
        }

        // Get the client's IP address
        char *client_ip = inet_ntoa(client.sin_addr);

        // Print the client's IP address
        printf("Client connected: %s\n", client_ip);

        // Send the client a welcome message
        n = write(client_sock, "Welcome to the server!", 21);
        if (n < 0) {
            perror("Write failed");
            exit(1);
        }

        // Read the client's message
        n = read(client_sock, buffer, MAX_BUFFER);
        if (n < 0) {
            perror("Read failed");
            exit(1);
        }

        // Print the client's message
        printf("Client message: %s\n", buffer);

        // Close the connection
        close(client_sock);
    }

    return 0;
}