//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock, cli_sock;
    struct sockaddr_in server, cli;
    char buffer[1024];
    int bytes_read, bytes_written;

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        cli_sock = accept(sock, (struct sockaddr *)&cli, (socklen_t*)&cli.sin_addr);
        if (cli_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Read data from the client
        bytes_read = read(cli_sock, buffer, 1024);
        if (bytes_read < 0) {
            perror("reading failed");
            exit(EXIT_FAILURE);
        }

        // Handle the received data
        printf("Received message: %s\n", buffer);

        // Send a response back to the client
        bytes_written = write(cli_sock, "Hello, client!", 13);
        if (bytes_written < 0) {
            perror("writing failed");
            exit(EXIT_FAILURE);
        }

        // Close the client socket
        close(cli_sock);
    }

    return 0;
}