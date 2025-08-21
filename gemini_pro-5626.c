//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

// Curious Constants
#define PORT 6666
#define MAX_CONNECTIONS 5
#define BUFFER_SIZE 1024

// Socket Structures
struct sockaddr_in server_addr, client_addr;
socklen_t client_addr_len;

int main(int argc, char *argv[]) {
    // Socket Creation
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket creation failed");
        return EXIT_FAILURE;
    }

    // Address Binding
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Address binding failed");
        close(server_fd);
        return EXIT_FAILURE;
    }

    // Listening for Connections
    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        perror("Listening failed");
        close(server_fd);
        return EXIT_FAILURE;
    }

    // Accept Loop
    while (1) {
        // Accept Connection
        int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_fd < 0) {
            perror("Accept failed");
            continue;
        }

        // Print Client Information
        printf("Connected to: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Read from Client
        char buffer[BUFFER_SIZE];
        int bytes_read = read(client_fd, buffer, BUFFER_SIZE);
        if (bytes_read < 0) {
            perror("Read failed");
            close(client_fd);
            continue;
        }

        // Write to Client
        buffer[bytes_read] = '\0';
        int bytes_written = write(client_fd, buffer, strlen(buffer));
        if (bytes_written < 0) {
            perror("Write failed");
            close(client_fd);
            continue;
        }

        // Close Client Connection
        close(client_fd);
    }

    // Close Server Socket
    close(server_fd);

    return EXIT_SUCCESS;
}