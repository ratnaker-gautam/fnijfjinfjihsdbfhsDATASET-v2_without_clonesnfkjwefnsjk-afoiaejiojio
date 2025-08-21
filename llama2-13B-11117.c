//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock;
    struct sockaddr_in server_addr;
    socklen_t client_len = sizeof(struct sockaddr_in);
    char buffer[256];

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

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        int client_sock = accept(sock, (struct sockaddr *)NULL, &client_len);
        if (client_sock < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Read data from the client
        read(client_sock, buffer, 256);
        printf("Received message: %s\n", buffer);

        // Calculate the statistical distribution of the message lengths
        int i, j;
        int count[256];
        for (i = 0; i < 256; i++) {
            count[i] = 0;
        }
        for (i = 0; i < strlen(buffer); i++) {
            count[buffer[i]]++;
        }

        // Print the statistical distribution
        for (i = 0; i < 256; i++) {
            printf("%c: %d\n", i, count[i]);
        }

        // Close the client socket
        close(client_sock);
    }

    return 0;
}