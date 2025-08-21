//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_CLIENT_LEN 1024

int main(void) {
    int sock, port, client_len;
    struct sockaddr_in server, client;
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
    server.sin_port = htons(1234);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", server.sin_port);

    while (1) {
        // Accept an incoming connection
        if ((port = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Print the client address and port
        printf("Client connected from IP address %s, port %d\n",
            inet_ntoa(client.sin_addr), ntohs(client.sin_port));

        // Read data from the client
        read(port, buffer, 256);
        printf("Client message: %s\n", buffer);

        // Send a response back to the client
        char *message = "Hello, client!";
        send(port, message, strlen(message), 0);

        // Close the socket
        close(port);
    }

    return 0;
}