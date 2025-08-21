//GEMINI-pro DATASET v1.0 Category: Networking ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/un.h>

#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"
#define BUF_SIZE 1024

int main() {
    // Create a TCP socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the socket options
    int optval = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1) {
        perror("setsockopt");
        return EXIT_FAILURE;
    }

    // Bind the socket to the server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept incoming connections
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sockfd;
    while ((client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len)) != -1) {
        // Create a child process to handle the client connection
        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            return EXIT_FAILURE;
        } else if (pid == 0) {
            // Close the server socket in the child process
            close(sockfd);

            // Receive data from the client
            char buf[BUF_SIZE];
            int nbytes;
            while ((nbytes = recv(client_sockfd, buf, BUF_SIZE, 0)) > 0) {
                // Send data back to the client
                if (send(client_sockfd, buf, nbytes, 0) == -1) {
                    perror("send");
                    return EXIT_FAILURE;
                }
            }

            // Close the client socket
            close(client_sockfd);

            // Exit the child process
            exit(EXIT_SUCCESS);
        } else {
            // Close the client socket in the parent process
            close(client_sockfd);
        }
    }

    // Close the server socket
    close(sockfd);

    return EXIT_SUCCESS;
}