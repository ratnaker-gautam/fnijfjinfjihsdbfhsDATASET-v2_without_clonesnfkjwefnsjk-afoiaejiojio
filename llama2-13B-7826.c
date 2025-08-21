//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock, client_len, server_len;
    struct sockaddr_in client, server;
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the client address
    memset(&client, 0, sizeof(client));
    client.sin_family = AF_INET;
    client.sin_addr.s_addr = INADDR_ANY;
    client.sin_port = htons(PORT);

    // Bind the client socket to the address and port
    if (bind(sock, (struct sockaddr *)&client, sizeof(client)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connecting failed");
        exit(EXIT_FAILURE);
    }

    // Send a message to the server
    client_len = strlen("Hello, server!");
    if (send(sock, "Hello, server!", client_len, 0) < client_len) {
        perror("Sending failed");
        exit(EXIT_FAILURE);
    }

    // Receive a message from the server
    server_len = recv(sock, buffer, 256, 0);
    if (server_len < 0) {
        perror("Receiving failed");
        exit(EXIT_FAILURE);
    }

    // Print the received message
    printf("Received message: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}