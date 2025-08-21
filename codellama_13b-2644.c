//Code Llama-13B DATASET v1.0 Category: Networking ; Style: innovative
/*
 * Example program to show how to create a TCP server in C
 * that listens on a specific port and sends a response
 * to any client that connects to it.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080 // port to listen on
#define MAX_CONNECTIONS 5 // maximum number of simultaneous connections

int main() {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    char buffer[256];
    struct sockaddr_in serv_addr, cli_addr;
    int n, pid;

    // create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        exit(1);
    }

    // initialize the server address
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // bind the socket to the port
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // listen for incoming connections
    listen(sockfd, MAX_CONNECTIONS);

    // loop forever, handling incoming connections
    while (1) {
        // accept incoming connections
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("Error accepting connection");
            exit(1);
        }

        // handle the connection in a separate process
        pid = fork();
        if (pid < 0) {
            perror("Error forking process");
            exit(1);
        }

        // parent process closes the socket
        if (pid > 0) {
            close(newsockfd);
        }

        // child process handles the connection
        if (pid == 0) {
            // read data from the client
            n = read(newsockfd, buffer, 255);
            if (n < 0) {
                perror("Error reading from socket");
                exit(1);
            }

            // send response to client
            n = write(newsockfd, "Hello, client!", 13);
            if (n < 0) {
                perror("Error writing to socket");
                exit(1);
            }

            // close the socket
            close(newsockfd);
            exit(0);
        }
    }

    return 0;
}