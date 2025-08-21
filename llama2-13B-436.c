//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define PORT_RANGE 1024

int main(void) {
    int sock = 0;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_fd[MAX_CLIENTS];
    char buffer[2048];

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set address and port number
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(1234);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CLIENTS) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", server_addr.sin_port);

    // Accept incoming connections
    while (1) {
        client_len = sizeof(client_addr);
        client_fd[0] = accept(sock, (struct sockaddr *)&client_addr, &client_len);

        // Handle the client connection
        if (client_fd[0] < 0) {
            perror("Accept failed");
            exit(1);
        }

        // Read data from the client
        read(client_fd[0], buffer, 2048);

        // Print the received data
        printf("Received data from client: %s\n", buffer);

        // Send a response back to the client
        char *message = "Hello, client!";
        send(client_fd[0], message, strlen(message), 0);

        // Close the client connection
        close(client_fd[0]);
    }

    return 0;
}