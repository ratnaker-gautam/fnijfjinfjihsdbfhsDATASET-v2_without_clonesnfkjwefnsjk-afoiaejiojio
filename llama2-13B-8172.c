//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 1024

struct client {
    int sock;
    char name[MAX_CLIENT_LENGTH];
};

struct server {
    int sock;
    char greeting[MAX_SERVER_LENGTH];
};

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create the server socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(1234);

    // Bind the server socket
    if (bind(server_sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", server.sin_port);

    while (1) {
        // Accept an incoming connection
        client_sock = accept(server_sock, (struct sockaddr *)&client, &client_len);
        if (client_sock < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Read the client's name
        read(client_sock, buffer, 256);
        printf("Client: %s connected...\n", buffer);

        // Send a greeting to the client
        send(client_sock, "Greetings, noble knight! How may I serve thee?\n", 256, 0);

        // Read the client's request
        read(client_sock, buffer, 256);
        printf("Client request: %s\n", buffer);

        // Send a response to the client
        send(client_sock, "Thy request is granted, brave knight! May thy journey be prosperous.\n", 256, 0);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}