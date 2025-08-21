//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: single-threaded
/*
 * Chat server example program
 * Single-threaded style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUFSIZE 1024
#define MAX_CLIENTS 5

int main(int argc, char **argv) {
    int sockfd, new_sockfd, portno, clilen;
    char buffer[BUFSIZE];
    struct sockaddr_in server_addr, client_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Bind socket to port
    portno = 5000;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(portno);
    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, MAX_CLIENTS);

    // Accept incoming connections
    while (1) {
        new_sockfd = accept(sockfd, (struct sockaddr *) &client_addr, &clilen);
        if (new_sockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        // Handle incoming messages
        while (1) {
            bzero(buffer, BUFSIZE);
            int n = read(new_sockfd, buffer, BUFSIZE);
            if (n < 0) {
                perror("ERROR reading from socket");
                exit(1);
            }
            if (n == 0) {
                break;
            }

            // Print message and echo it back to client
            printf("Received message: %s\n", buffer);
            n = write(new_sockfd, buffer, strlen(buffer));
            if (n < 0) {
                perror("ERROR writing to socket");
                exit(1);
            }
        }

        // Close socket
        close(new_sockfd);
    }

    // Close socket
    close(sockfd);

    return 0;
}