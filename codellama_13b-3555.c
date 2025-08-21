//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: surprised
/*
* C Chat Server
*
* Written by [Your Name]
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define MAX_BUF_SIZE 1024

int main(int argc, char **argv) {
    int sockfd, new_sockfd, portno;
    socklen_t clilen;
    char buffer[MAX_BUF_SIZE];
    struct sockaddr_in serv_addr, cli_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Initialize socket address structure
    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = 8000;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind socket to port
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, MAX_CLIENTS);
    clilen = sizeof(cli_addr);

    // Accept incoming connections
    while (1) {
        new_sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (new_sockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        // Read message from client
        bzero(buffer, MAX_BUF_SIZE);
        read(new_sockfd, buffer, MAX_BUF_SIZE);
        printf("Client message: %s\n", buffer);

        // Send message to client
        char msg[] = "Hello, client!";
        write(new_sockfd, msg, strlen(msg));

        // Close socket
        close(new_sockfd);
    }

    return 0;
}