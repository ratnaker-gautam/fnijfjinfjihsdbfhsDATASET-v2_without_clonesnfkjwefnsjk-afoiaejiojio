//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAXLINE 1024

int main() {
    int sockfd, n;
    struct sockaddr_in servaddr;
    char buffer[MAXLINE];
    char message[MAXLINE];

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(110); // POP3 server port
    if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
        perror("inet_pton failed");
        exit(EXIT_FAILURE);
    }

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Send the username and password
    sprintf(message, "USER username password");
    send(sockfd, message, strlen(message), 0);

    // Get the response from the server
    recv(sockfd, buffer, MAXLINE, 0);

    // Process the response
    printf("Response from server: %s\n", buffer);

    // Send the command to retrieve messages
    sprintf(message, "LIST");
    send(sockfd, message, strlen(message), 0);

    // Get the response from the server
    recv(sockfd, buffer, MAXLINE, 0);

    // Process the response
    printf("Response from server: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}