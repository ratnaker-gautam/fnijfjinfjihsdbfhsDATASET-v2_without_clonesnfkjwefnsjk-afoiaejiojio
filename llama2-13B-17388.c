//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock_fd, client_sock_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[1024];

    // Create the server socket
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        perror("Error creating server socket");
        exit(EXIT_FAILURE);
    }

    // Set address and port number
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding server socket");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock_fd, 3) < 0) {
        perror("Error listening for incoming connections");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_sock_fd = accept(sock_fd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
            perror("Error accepting incoming connection");
            continue;
        }

        // Read data from the client
        read(client_sock_fd, buffer, 1024);

        // Check if the client sent a "panic" message
        if (strstr(buffer, "panic") != NULL) {
            // Handle the panic message
            printf("Received panic message from client\n");
            // Send a "we've got it" message back to the client
            char *message = "We've got it!";
            send(client_sock_fd, message, strlen(message), 0);
        } else {
            // If the client didn't send a "panic" message, just echo back the message
            // and continue listening for more incoming connections
            send(client_sock_fd, buffer, strlen(buffer), 0);
        }

        // Close the client socket
        close(client_sock_fd);
    }

    return 0;
}