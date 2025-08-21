//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: Romeo and Juliet
// Romeo and Juliet Chat Server
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 10
#define MAXDATASIZE 100

void error(const char *msg)
{
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, portno, clilen;
    char buffer[MAXDATASIZE];
    struct sockaddr_in serv_addr, cli_addr;
    int n;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("ERROR opening socket");

    // Set up socket address
    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = PORT;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind socket to address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
        error("ERROR on binding");

    // Listen for incoming connections
    listen(sockfd, BACKLOG);

    // Accept incoming connections
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0)
        error("ERROR on accept");

    // Receive message from client
    bzero(buffer, MAXDATASIZE);
    n = read(newsockfd, buffer, MAXDATASIZE-1);
    if (n < 0)
        error("ERROR reading from socket");

    // Send message to client
    n = write(newsockfd, buffer, n);
    if (n < 0)
        error("ERROR writing to socket");

    // Close socket
    close(newsockfd);
    close(sockfd);

    return 0;
}