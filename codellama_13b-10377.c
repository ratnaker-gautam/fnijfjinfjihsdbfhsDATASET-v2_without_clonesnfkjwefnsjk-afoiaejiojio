//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: Romeo and Juliet
// Romeo and Juliet Socket Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define BUFLEN 1024

int main() {
    int sockfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen;
    char buf[BUFLEN];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        return -1;
    }

    // Setup the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        printf("Error binding socket\n");
        return -1;
    }

    // Listen for incoming connections
    if (listen(sockfd, 3) < 0) {
        printf("Error listening on socket\n");
        return -1;
    }

    // Accept an incoming connection
    clilen = sizeof(cliaddr);
    connfd = accept(sockfd, (struct sockaddr *) &cliaddr, &clilen);
    if (connfd < 0) {
        printf("Error accepting connection\n");
        return -1;
    }

    // Receive the message from the client
    if (recv(connfd, buf, BUFLEN, 0) < 0) {
        printf("Error receiving message\n");
        return -1;
    }

    // Print the received message
    printf("Received message: %s\n", buf);

    // Close the connection
    close(connfd);
    close(sockfd);

    return 0;
}