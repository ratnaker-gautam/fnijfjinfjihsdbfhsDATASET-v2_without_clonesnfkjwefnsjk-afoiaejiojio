//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 42

int main() {
    int sock;
    struct sockaddr_in server;
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connect failed");
        exit(1);
    }

    // Send a message to the server
    send(sock, "Hello, server!", 13, 0);

    // Receive a message from the server
    recv(sock, buffer, 256, 0);
    printf("Received message: %s\n", buffer);

    // Send a random message to the server
    srand(time(NULL));
    char *message = "You have been randomly chosen to receive a message!";
    send(sock, message, strlen(message), 0);

    // Receive another message from the server
    recv(sock, buffer, 256, 0);
    printf("Received another message: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}