//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 1984
#define QUEUE_SIZE 5

// A very simple echo server
int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    struct sockaddr_in serv_addr, cli_addr;

    // Create a new socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Set up the server address
    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = PORT;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, QUEUE_SIZE);
    printf("Server is listening on port %d.\n", portno);

    // Accept incoming connections
    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        // Fork a new process to handle the connection
        if (fork() == 0) {
            // Child process
            close(sockfd);

            // Echo messages from the client
            char buffer[256];
            while (1) {
                bzero(buffer, 256);
                int n = read(newsockfd, buffer, 255);
                if (n < 0) {
                    perror("ERROR reading from socket");
                    exit(1);
                }
                if (n == 0) {
                    // Client has closed the connection
                    printf("Client closed connection.\n");
                    break;
                }
                n = write(newsockfd, buffer, n);
                if (n < 0) {
                    perror("ERROR writing to socket");
                    exit(1);
                }
            }
            close(newsockfd);
            exit(0);
        } else {
            // Parent process
            close(newsockfd);
        }
    }

    // Close the socket
    close(sockfd);
    return 0;
}