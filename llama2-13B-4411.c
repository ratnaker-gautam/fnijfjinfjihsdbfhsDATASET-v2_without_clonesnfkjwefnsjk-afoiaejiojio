//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 10
#define MAX_WORD_LENGTH 256

int main(void) {
    int sock_fd, client_sock_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;

    // Create the server socket
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the server socket
    if (bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock_fd, MAX_CLIENT_CONNECTIONS) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", server_addr.sin_port);

    while (1) {
        // Accept an incoming connection
        client_sock_fd = accept(sock_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock_fd < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Read words from the client
        read(client_sock_fd, buffer, 256);
        word[0] = buffer[0];
        word_count++;

        // Send the word count back to the client
        send(client_sock_fd, &word_count, sizeof(int), 0);

        // Close the client socket
        close(client_sock_fd);
    }

    return 0;
}