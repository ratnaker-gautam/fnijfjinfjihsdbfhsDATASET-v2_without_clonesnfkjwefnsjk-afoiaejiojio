//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, valread;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen;
    char buffer[1024];
    char *hello = "Hello from server";

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int)) < 0) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Initialize server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    while (1) {
        clilen = sizeof(cliaddr);
        if ((newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Send a greeting message to the client
        valread = send(newsockfd, hello, strlen(hello), 0);
        if (valread < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }

        // Receive a message from the client
        valread = read(newsockfd, buffer, 1024);
        if (valread < 0) {
            perror("read failed");
            exit(EXIT_FAILURE);
        }

        // Print the message from the client
        printf("Client: %s\n", buffer);

        // Close the client socket
        close(newsockfd);
    }

    // Close the server socket
    close(sockfd);

    return 0;
}