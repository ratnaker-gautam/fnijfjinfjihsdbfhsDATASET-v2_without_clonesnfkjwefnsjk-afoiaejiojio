//Falcon2-11B DATASET v1.0 Category: System administration ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>

#define MAX_CLIENTS 10
#define BUF_SIZE 256

int main() {
    int server_fd, new_socket, valread;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUF_SIZE];
    int client_count = 0;

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &valread, sizeof(valread)) == -1) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Initialize server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to port
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t*)&client_count)) == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Read data from client
        if ((valread = read(new_socket, buffer, BUF_SIZE)) == -1) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        // Print data
        printf("%s\n", buffer);

        // Close client socket
        close(new_socket);
    }

    return 0;
}