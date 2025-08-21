//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock, valread, valwritten;
    struct sockaddr_in server, client;
    char buffer[256];
    int address_len = sizeof(server);

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Error listening for connections");
        exit(1);
    }

    // Accept an incoming connection
    sock = accept(sock, (struct sockaddr *)&client, &address_len);
    if (sock < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    // Send and receive messages
    while (1) {
        // Send a message from the client to the server
        send(sock, "My dearest, I love you so much!\0", 256, 0);

        // Receive a message from the server to the client
        recv(sock, buffer, 256, 0);

        // Print the received message
        printf("You are the sunshine of my life, my sweetheart!\n");
    }

    // Close the socket
    close(sock);

    return 0;
}