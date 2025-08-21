//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno, newsockfd, addrlen;
    struct sockaddr_in serv_addr, cli_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Bind socket to local host and port
    bzero((char *)&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(5000);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);
    addrlen = sizeof(cli_addr);

    // Accept a connection, blocking if no connection is available
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);
    if (newsockfd < 0) {
        perror("ERROR on accept");
        exit(1);
    }

    // Receive data from the client
    bzero((char *)&serv_addr, sizeof(serv_addr));
    recvfrom(newsockfd, (char *)&serv_addr, sizeof(serv_addr), 0, NULL, NULL);

    // Send data to the client
    bzero((char *)&serv_addr, sizeof(serv_addr));
    sendto(newsockfd, "Welcome to the Post-Apocalyptic Network!", 32, 0, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    // Close the socket
    close(newsockfd);
    close(sockfd);

    return 0;
}