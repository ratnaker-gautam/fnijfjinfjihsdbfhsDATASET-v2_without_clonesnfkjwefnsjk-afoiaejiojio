//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return 1;
    }

    // Set server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind socket to address and port
    if (bind(sock, (struct sockaddr*) &server, sizeof(server)) < 0) {
        perror("Binding failed");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        return 1;
    }

    printf("Server listening on port %d...\n", PORT);

    // Accept incoming connection
    client_len = sizeof(client);
    if ((sock = accept(sock, (struct sockaddr*) &client, &client_len)) < 0) {
        perror("Accept failed");
        return 1;
    }

    printf("Connection accepted from client IP address %s and port %d...\n",
           inet_ntoa(client.sin_addr), ntohs(client.sin_port));

    // Read data from client
    read(sock, buffer, 256);
    printf("Client message: %s\n", buffer);

    // Send response to client
    char* message = "Greetings, brave knight!";
    send(sock, message, strlen(message), 0);

    // Close socket
    close(sock);

    return 0;
}