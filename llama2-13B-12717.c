//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 10
#define BUFFER_SIZE 1024

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };
    int client_sock = 0;

    // Start the server
    if (bind(sock, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, MAX_CLIENT_CONNECTIONS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", server_addr.sin_port);

    while (1) {
        // Accept a client connection
        client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }

        // Read data from the client
        char buffer[BUFFER_SIZE];
        int bytes_read = read(client_sock, buffer, BUFFER_SIZE);
        if (bytes_read < 0) {
            perror("Read failed");
            close(client_sock);
            continue;
        }

        // Print the received message
        printf("Received message from client: %s\n", buffer);

        // Send a response back to the client
        char* message = "Hello, client!";
        int bytes_written = write(client_sock, message, strlen(message));
        if (bytes_written < 0) {
            perror("Write failed");
        }

        // Close the client connection
        close(client_sock);
    }

    return 0;
}