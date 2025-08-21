//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, len;
    struct sockaddr_in servaddr, cliaddr;

    // Create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Initialize the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept an incoming connection
    len = sizeof(cliaddr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cliaddr, &len);
    if (newsockfd < 0) {
        perror("accept");
        exit(1);
    }

    // Send a welcome message to the client
    char *welcome = "Welcome to the TCP server!\n";
    if (send(newsockfd, welcome, strlen(welcome), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Receive data from the client
    char buffer[256];
    if (recv(newsockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        exit(1);
    }

    // Print the data received from the client
    printf("Data received from the client: %s\n", buffer);

    // Send a response to the client
    char *response = "Thank you for your message!\n";
    if (send(newsockfd, response, strlen(response), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Close the socket
    close(newsockfd);
    close(sockfd);

    return 0;
}