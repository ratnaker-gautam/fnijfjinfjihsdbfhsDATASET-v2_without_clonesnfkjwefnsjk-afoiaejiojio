//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8888
#define BACKLOG 5

int main() {
    int sockfd, new_fd, len;
    struct sockaddr_in serv_addr;
    int opt = 1;

    // Create socket file descriptor
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Initialize server address structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind socket to local address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, BACKLOG) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept a connection
        new_fd = accept(sockfd, NULL, NULL);
        if (new_fd == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Fork a new process to handle the connection
        if (fork() == 0) {
            // Close the listening socket
            close(sockfd);

            // Handle the connection
            int n;
            char buffer[1024];
            while ((n = recv(new_fd, buffer, sizeof(buffer), 0)) > 0) {
                printf("Received %d bytes: %s\n", n, buffer);
                send(new_fd, "ACK\n", 4, 0);
            }
            printf("Connection closed\n");
            close(new_fd);
            exit(0);
        } else {
            // Close the new socket
            close(new_fd);
        }
    }

    return 0;
}