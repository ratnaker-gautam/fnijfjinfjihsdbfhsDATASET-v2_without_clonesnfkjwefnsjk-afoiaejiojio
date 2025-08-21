//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_CONNECTIONS 100

int main(void)
{
    int sock, port;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_port = htons(12345);
    server.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CONNECTIONS) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Listening on port %d...\n", server.sin_port);

    while (1) {
        // Accept an incoming connection
        if ((sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("Accept failed");
            exit(1);
        }

        // Read data from the client
        read(sock, buffer, 256);

        // Print the received data
        printf("Received message from client: %s\n", buffer);

        // Send a response back to the client
        char *message = "Hello, brave client!";
        send(sock, message, strlen(message), 0);

        // Close the connection
        close(sock);
    }

    return 0;
}