//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    socklen_t client_len = sizeof(server_addr);
    char buffer[BUFFER_SIZE];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        client_len = sizeof(server_addr);
        if (accept(sock, (struct sockaddr *)&server_addr, &client_len) < 0) {
            perror("Accept failed");
            continue;
        }

        printf("Connection accepted from client IP address: %s, port %d\n",
               inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

        // Read data from the client
        read(sock, buffer, BUFFER_SIZE);
        printf("Received message from client: %s\n", buffer);

        // Send a response back to the client
        char *message = "Hello, client!";
        send(sock, message, strlen(message), 0);

        // Close the socket
        close(sock);
    }

    return 0;
}