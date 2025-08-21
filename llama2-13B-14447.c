//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_CONNECTIONS 100

int main(void) {
    int sock, port, i, j;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CONNECTIONS) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    // Loop to accept connections
    for (i = 0; i < MAX_CONNECTIONS; i++) {
        // Accept an incoming connection
        if ((sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Print the IP address and port number of the client
        printf("Connection from %s:%d\n",
            inet_ntoa(client.sin_addr), ntohs(client.sin_port));

        // Send a message to the client
        send(sock, "Hello, client!", 13, 0);

        // Receive a message from the client
        recv(sock, buffer, 256, 0);

        // Print the message received from the client
        printf("Received message from client: %s\n", buffer);

        // Close the connection
        close(sock);
    }

    // Close the socket
    close(sock);

    return 0;
}