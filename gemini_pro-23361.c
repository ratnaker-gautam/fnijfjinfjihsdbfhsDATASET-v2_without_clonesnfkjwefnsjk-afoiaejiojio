//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error: socket() failed");
        exit(1);
    }

    // Set the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error: bind() failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("Error: listen() failed");
        exit(1);
    }

    // Accept an incoming connection
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
        perror("Error: accept() failed");
        exit(1);
    }

    // Send a message to the client
    char *message = "Hello, world!\n";
    if (send(newsockfd, message, strlen(message), 0) < 0) {
        perror("Error: send() failed");
        exit(1);
    }

    // Receive a message from the client
    char buffer[256];
    if (recv(newsockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("Error: recv() failed");
        exit(1);
    }

    // Print the message from the client
    printf("Message from client: %s\n", buffer);

    // Close the client socket
    close(newsockfd);

    // Close the server socket
    close(sockfd);

    return 0;
}