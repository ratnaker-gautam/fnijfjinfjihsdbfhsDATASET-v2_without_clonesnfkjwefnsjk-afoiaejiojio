//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

#define BUFFER_SIZE 1024

void error_handling(char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, res;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == 0) {
        error_handling("Error creating socket");
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // Bind socket to address
    res = bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (res < 0) {
        error_handling("Error binding socket");
    }

    // Listen for incoming connections
    res = listen(sockfd, 5);
    if (res < 0) {
        error_handling("Error listening on socket");
    }

    while (1) {
        // Accept a new connection
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            error_handling("Error accepting new connection");
        }

        // Send welcome message
        res = send(newsockfd, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);
        if (res < 0) {
            error_handling("Error sending message");
        }

        // Receive message from client
        res = recv(newsockfd, buffer, BUFFER_SIZE, 0);
        if (res < 0) {
            error_handling("Error receiving message");
        }

        // Send message back to client
        res = send(newsockfd, buffer, strlen(buffer), 0);
        if (res < 0) {
            error_handling("Error sending message");
        }

        // Close connection
        close(newsockfd);
    }

    close(sockfd);
    return 0;
}