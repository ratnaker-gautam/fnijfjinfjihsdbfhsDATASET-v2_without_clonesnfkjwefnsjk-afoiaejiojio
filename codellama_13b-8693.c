//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define PORT 8000

int main() {
    int sockfd, new_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    // Set up address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address
    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sockfd, 10);

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept incoming connections
        new_fd = accept(sockfd, (struct sockaddr *)&client_addr, &addr_size);

        // Read incoming data
        read(new_fd, buffer, BUFFER_SIZE);
        printf("Received data: %s\n", buffer);

        // Send response
        write(new_fd, "Hello, world!", strlen("Hello, world!"));

        // Close connection
        close(new_fd);
    }

    return 0;
}