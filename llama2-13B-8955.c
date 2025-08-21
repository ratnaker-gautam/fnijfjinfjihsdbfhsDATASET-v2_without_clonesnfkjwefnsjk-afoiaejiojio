//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(void) {
    int sock, port, count = 0;
    struct sockaddr_in server;
    char buffer[1024];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(0);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, PORT_RANGE) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        // Accept an incoming connection
        if ((port = accept(sock, NULL, NULL)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Connection accepted from %s:%d\n",
               inet_ntoa(server.sin_addr), ntohs(server.sin_port));

        // Send a brave greeting to the client
        send(port, "Hello, brave adventurer! I am the port scanner. What brings you here?\n", 1024, 0);

        // Receive the client's response and print it
        recv(port, buffer, 1024, 0);
        printf("Client responded with: %s\n", buffer);

        // Close the socket
        close(port);

        // Increment the count of connected clients
        count++;

        // Check if we've reached the maximum number of connections
        if (count >= PORT_RANGE) {
            break;
        }
    }

    // Close the listening socket
    close(sock);

    printf("Scanned %d ports successfully\n", count);

    return 0;
}