//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock, cli_sock;
    struct sockaddr_in server, cli_server;
    socklen_t cli_len = sizeof(cli_server);
    char buffer[256];

    // Create the server socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 5) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((cli_sock = accept(sock, (struct sockaddr *)&cli_server, &cli_len)) < 0) {
            perror("accept failed");
            continue;
        }

        // Read data from the client
        read(cli_sock, buffer, 256);

        // Process the client request
        if (strcmp(buffer, "check_in") == 0) {
            // Check the client in
            printf("Client checked in successfully...\n");
        } else if (strcmp(buffer, "check_out") == 0) {
            // Check the client out
            printf("Client checked out successfully...\n");
        } else {
            printf("Invalid request...\n");
        }

        // Send a response back to the client
        char *message = "Hello, client!";
        send(cli_sock, message, strlen(message), 0);

        // Close the client socket
        close(cli_sock);
    }

    return 0;
}