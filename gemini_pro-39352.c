//GEMINI-pro DATASET v1.0 Category: Networking ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include <unistd.h>
#include <fcntl.h>

#include <signal.h>

#define PORT 8080

// Function to handle SIGINT signal (Ctrl+C)
void sigint_handler(int signum) {
    printf("\nCtrl+C detected!\n");
    exit(0);
}

int main() {
    // Register SIGINT handler
    signal(SIGINT, sigint_handler);

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set the socket to non-blocking mode
    int flags = fcntl(sockfd, F_GETFL, 0);
    if (flags == -1) {
        perror("fcntl(F_GETFL)");
        exit(1);
    }
    if (fcntl(sockfd, F_SETFL, flags | O_NONBLOCK) == -1) {
        perror("fcntl(F_SETFL)");
        exit(1);
    }

    // Bind the socket to an address
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections in a loop
    while (1) {
        // Accept a connection
        struct sockaddr_in cliaddr;
        socklen_t clilen = sizeof(cliaddr);
        int connfd = accept(sockfd, (struct sockaddr *) &cliaddr, &clilen);
        if (connfd == -1) {
            perror("accept");
            continue;
        }

        // Print the client's IP address and port
        printf("Client connected: %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        // Send a welcome message to the client
        const char *welcome = "Welcome to the server!\n";
        if (send(connfd, welcome, strlen(welcome), 0) == -1) {
            perror("send");
            close(connfd);
            continue;
        }

        // Receive data from the client in a loop
        while (1) {
            char buffer[1024];
            int n = recv(connfd, buffer, sizeof(buffer), 0);
            if (n == -1) {
                perror("recv");
                close(connfd);
                break;
            } else if (n == 0) {
                printf("Client disconnected\n");
                close(connfd);
                break;
            }

            // Echo the data back to the client
            if (send(connfd, buffer, n, 0) == -1) {
                perror("send");
                close(connfd);
                break;
            }
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}