//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: retro
// Retro Socket Programming Example

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, new_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t sin_size;
    char buffer[BUFSIZE];
    int bytes_read;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to address
    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Server started on port %d\n", PORT);

    // Accept incoming connections
    while (1) {
        sin_size = sizeof(client_addr);
        new_fd = accept(sockfd, (struct sockaddr *) &client_addr, &sin_size);
        if (new_fd == -1) {
            perror("accept");
            exit(1);
        }

        // Read data from client
        bytes_read = recv(new_fd, buffer, BUFSIZE, 0);
        if (bytes_read == -1) {
            perror("recv");
            exit(1);
        }

        // Echo data back to client
        if (send(new_fd, buffer, bytes_read, 0) == -1) {
            perror("send");
            exit(1);
        }

        // Close connection
        close(new_fd);
    }

    return 0;
}