//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_BUFF_SIZE 1024

int main(int argc, char *argv[]) {
    struct sockaddr_in serverAddr;
    int sockfd, numBytesRead, n;
    char buffer[MAX_BUFF_SIZE];

    // Initialize server address
    bzero((char *)&serverAddr, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);

    if (inet_pton(AF_INET, argv[1], &serverAddr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid IP address: %s\n", argv[1]);
        exit(1);
    }

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    // Send the ping request
    n = sprintf(buffer, "PING %s\r\n\r\n", argv[1]);
    if (send(sockfd, buffer, n, 0) < 0) {
        perror("Error sending ping request");
        exit(1);
    }

    // Receive the pong response
    while ((numBytesRead = recv(sockfd, buffer, MAX_BUFF_SIZE, 0)) > 0) {
        printf("PONG: %s\n", buffer);
    }

    // Clean up
    close(sockfd);
    return 0;
}