//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main(void) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Create a UDP socket
    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(1234);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming messages
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming messages...\n");

    while (1) {
        // Receive a message from a client
        if ((recvfrom(sock, buffer, BUFFER_SIZE, 0, NULL, NULL) < 0)) {
            perror("Received error");
            exit(EXIT_FAILURE);
        }

        // Print the received message
        printf("Received message: %s\n", buffer);

        // Send a response back to the client
        char* message = "Hello, client!";
        if (sendto(sock, message, strlen(message), 0, NULL, NULL) < 0) {
            perror("Sending error");
            exit(EXIT_FAILURE);
        }
    }

    return 0;
}