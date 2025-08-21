//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, len;
    struct sockaddr_in server;
    char message[] = "Hello, server!";

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    // Send the message
    len = strlen(message);
    if (send(sock, message, len, 0) < len) {
        perror("Message send failed");
        exit(EXIT_FAILURE);
    }

    // Receive the response
    char buffer[1024];
    len = recv(sock, buffer, 1024, 0);
    if (len < 0) {
        perror("Message receive failed");
        exit(EXIT_FAILURE);
    }

    // Print the response
    printf("Received message: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}