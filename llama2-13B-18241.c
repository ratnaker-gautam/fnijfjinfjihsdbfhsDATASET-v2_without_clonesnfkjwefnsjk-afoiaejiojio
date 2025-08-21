//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock, port, i;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[1024];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_port = htons(1234);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, PORT_RANGE) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    printf("Waiting for incoming connections...\n");
    while (1) {
        // Accept the connection
        if ((port = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Print the client address and port
        printf("Client address: %s port %d\n",
               inet_ntoa(client.sin_addr), ntohs(client.sin_port));

        // Send a response to the client
        send(port, "Hello, client!", 13, 0);

        // Receive data from the client
        recv(port, buffer, 1024, 0);

        // Print the received data
        printf("Received data: %s\n", buffer);

        // Close the connection
        close(port);
    }

    // Close the socket
    close(sock);

    return 0;
}