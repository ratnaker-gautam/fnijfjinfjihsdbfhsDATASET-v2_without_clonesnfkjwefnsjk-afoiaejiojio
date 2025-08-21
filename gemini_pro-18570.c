//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, len;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[1024], *str;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Initialize the server address structure
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(sockfd, 5) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept a connection
    len = sizeof(cliaddr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
    if (newsockfd < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Exchange messages with the client
    while (1) {
        // Receive a message from the client
        str = buffer;
        len = recv(newsockfd, buffer, sizeof(buffer), 0);
        if (len < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        // Reverse the message
        while (*str != '\0') {
            *str = *str + 1;
            str++;
        }

        // Send the reversed message back to the client
        if (send(newsockfd, buffer, len, 0) < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }
    }

    // Close the sockets
    close(sockfd);
    close(newsockfd);

    return 0;
}