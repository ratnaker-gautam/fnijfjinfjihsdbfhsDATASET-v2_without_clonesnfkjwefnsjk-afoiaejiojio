//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25

int main() {
    int sock, client_sock;
    struct sockaddr_in server, client;
    char buffer[256];
    int recv_size;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    // Read from the client
    while (1) {
        recv_size = recv(sock, buffer, 256, 0);
        if (recv_size < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        // Print the received message
        printf("Received message: %s\n", buffer);

        // Send a response
        char* message = "Thank you for your message!";
        send(sock, message, strlen(message), 0);
    }

    // Close the socket
    close(sock);

    return 0;
}