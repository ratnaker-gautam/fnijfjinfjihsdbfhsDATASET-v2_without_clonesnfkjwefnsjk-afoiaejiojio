//MISTRAL-7B DATASET v1.0 Category: Firewall ; Style: beginner-friendly
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define PATTERN "HTTP/1.1"

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char pattern[strlen(PATTERN) + 1];
    int pattern_len = strlen(PATTERN);

    // Initialize pattern
    strcpy(pattern, PATTERN);

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Read data from the client
        ssize_t read_size;
        while ((read_size = read(new_socket, buffer, BUFFER_SIZE)) > 0) {
            // Check if the data starts with the pattern
            if (strncmp(buffer, pattern, pattern_len) == 0) {
                // Process HTTP request
                // ...
                printf("Received HTTP request:\n%s\n", buffer);

                // Send response
                send(new_socket, "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\nHello, you've been allowed through the firewall!", strlen("HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\nHello, you've been allowed through the firewall!"), 0);

                break;
            }
        }

        // Close the connection
        close(new_socket);
    }

    return 0;
}