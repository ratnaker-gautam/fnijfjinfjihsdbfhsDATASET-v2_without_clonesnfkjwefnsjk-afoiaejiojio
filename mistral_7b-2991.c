//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: relaxed
#include <arpa/inet.h>
#include <netinet/tcp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define RANDOM_STRING_LENGTH 16

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_address, client_address;
    char buffer[BUFFER_SIZE] = {0};
    char random_string[RANDOM_STRING_LENGTH];

    // Initialize server socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(server_fd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(server_fd, 3);

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connection from a client
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client_address, NULL)) < 0) {
            perror("accept failed");
            continue;
        }

        // Read data from the client
        int read_size = recv(client_fd, buffer, BUFFER_SIZE, 0);
        if (read_size <= 0) {
            perror("recv failed");
            close(client_fd);
            continue;
        }

        // Generate a random string
        for (int i = 0; i < RANDOM_STRING_LENGTH; i++) {
            random_string[i] = 'a' + rand() % 26;
        }

        // Send the random string back to the client
        send(client_fd, random_string, RANDOM_STRING_LENGTH, 0);

        printf("Sent random string to client: %s\n", random_string);

        close(client_fd);
    }

    return 0;
}