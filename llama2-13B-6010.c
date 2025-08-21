//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 1024

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    char buffer[MAX_CLIENT_LENGTH];
    char *client_message;
    int client_length;

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating server socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Error binding server socket");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Error listening for incoming connections");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("Error accepting incoming connection");
            exit(EXIT_FAILURE);
        }

        // Read the client message
        client_length = read(client_sock, buffer, MAX_CLIENT_LENGTH);
        if (client_length < 0) {
            perror("Error reading client message");
            exit(EXIT_FAILURE);
        }
        client_message = buffer;

        // Send the client message to other clients
        printf("Received message from client: %s\n", client_message);
        for (int i = 1; i < argc; i++) {
            if (i != getpid()) {
                // Send the message to the other clients
                send(i, client_sock, client_length, 0);
            }
        }

        // Close the client socket
        close(client_sock);
    }

    return 0;
}