//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    char buffer[1024];

    // Create a socket
    printf("Creating a socket...\n");
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address and port
    printf("Binding socket...\n");
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    printf("Listening for incoming connections...\n");
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    printf("Accepting incoming connection...\n");
    sock = accept(sock, NULL, NULL);
    if (sock < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    // Read data from the client
    printf("Reading data from client...\n");
    recv(sock, buffer, 1024, 0);
    printf("Received message: %s\n", buffer);

    // Send a response back to the client
    printf("Sending response to client...\n");
    char* message = "Hello, client!";
    send(sock, message, strlen(message), 0);

    // Close the socket
    printf("Closing socket...\n");
    close(sock);

    return 0;
}