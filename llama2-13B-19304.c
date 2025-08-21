//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 4444

int main() {
    int sock;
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
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr*) &server, sizeof(server)) < 0) {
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
        if ((client_len = accept(sock, (struct sockaddr*) &client, NULL)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Read data from the client
        read(client_len, buffer, 256);

        // Solve the following riddle to unscramble the message:
        // "THE QUICK BROWN FOX JUMPS OVER THE LAZY DOG"

        // If the riddle is solved, print the unscrambled message
        if (strcmp(buffer, "THE QUICK BROWN FOX JUMPS OVER THE LAZY DOG") == 0) {
            printf("Correct! The unscrambled message is: %s\n", buffer);
        } else {
            printf("Incorrect. The correct answer is: %s\n", buffer);
        }

        // Close the client socket
        close(client);
    }

    return 0;
}