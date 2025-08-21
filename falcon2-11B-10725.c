//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in servaddr;
    struct hostent *server;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address structure
    bzero((char *) &servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(5000);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("ERROR on binding");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("ERROR on listening");
        exit(EXIT_FAILURE);
    }

    // Accept a connection
    while (1) {
        printf("Waiting for a connection...\n");
        struct sockaddr_in cliaddr;
        socklen_t clilen = sizeof(cliaddr);
        int newsockfd = accept(sockfd, (struct sockaddr *) &cliaddr, &clilen);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(EXIT_FAILURE);
        }

        // Receive data from the client
        char buffer[1024];
        bzero(buffer, sizeof(buffer));
        int n = recv(newsockfd, buffer, sizeof(buffer), 0);
        if (n < 0) {
            perror("ERROR reading from socket");
            exit(EXIT_FAILURE);
        }
        printf("Received %d bytes from client: %s\n", n, buffer);

        // Close the connection
        close(newsockfd);
    }
    return 0;
}