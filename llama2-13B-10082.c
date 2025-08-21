//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock, port, count = 0;
    struct sockaddr_in server;
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set address and port
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(0);

    // Bind the socket
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, PORT_RANGE) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Port scanner listening...\n");

    while (1) {
        // Accept an incoming connection
        sock = accept(sock, (struct sockaddr *)NULL, NULL);
        if (sock < 0) {
            perror("Accept failed");
            continue;
        }

        // Get the client's address and port
        getpeername(sock, (struct sockaddr *)&server, NULL);
        port = ntohs(server.sin_port);

        // Print the client's information
        printf("Client: %s (%d)\n", inet_ntoa(server.sin_addr), port);

        // Increment the count
        count++;

        // Close the socket
        close(sock);
    }

    printf("Port scanner finished. Scanned %d ports.\n", count);

    return 0;
}