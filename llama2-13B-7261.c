//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create a server socket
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

    // Bind the server socket to the address and port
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
        if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Read data from the client
        read(client_sock, buffer, 256);

        // Perform bitwise operations on the received data
        uint32_t client_value = ntohl(*(uint32_t *)buffer);
        uint32_t server_value = client_value;

        // Perform AND operation
        server_value = server_value & 0x000000FF;

        // Perform OR operation
        server_value = server_value | 0x0000FF00;

        // Perform XOR operation
        server_value = server_value ^ 0x00010000;

        // Perform NOT operation
        server_value = ~server_value;

        // Send the result back to the client
        send(client_sock, (char *)&server_value, 4, 0);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}