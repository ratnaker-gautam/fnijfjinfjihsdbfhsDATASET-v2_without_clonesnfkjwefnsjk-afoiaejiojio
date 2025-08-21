//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>

#define PORT 80
#define BUFSIZE 1024

int main() {

    // Initialize variables
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    char buffer[BUFSIZE];
    struct sockaddr_in serv_addr, cli_addr;
    int n;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        exit(1);
    }

    // Set up the server address
    memset((char *) &serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr,sizeof(serv_addr)) < 0) {
        perror("Error on binding");
        exit(1);
    }

    // Listen for connections
    listen(sockfd,5);

    // Accept connections
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd,(struct sockaddr *) &cli_addr,&clilen);
    if (newsockfd < 0) {
        perror("Error on accept");
        exit(1);
    }

    // Read data from the client
    memset(buffer,0,BUFSIZE);
    n = read(newsockfd,buffer,BUFSIZE-1);
    if (n < 0) {
        perror("Error reading from socket");
        exit(1);
    }

    // Process the data
    printf("Received following request:\n%s",buffer);
    
    // Send data back to the client
    memset(buffer,0,BUFSIZE);
    strcpy(buffer,"HTTP/1.1 200 OK\r\nContent-Length: 11\r\nContent-Type: text/plain\r\n\r\nHello World!");
    n = write(newsockfd,buffer,strlen(buffer));
    if (n < 0) {
        perror("Error writing to socket");
        exit(1);
    }

    // Close the connection
    close(newsockfd);
    close(sockfd);

    return 0;
}