//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <strings.h>

#define SERVER_IP "mail.example.com"
#define SERVER_PORT 110
#define BUF_SIZE 1024

int main() {
    int sockfd, n;
    struct sockaddr_in serveraddr;
    char buffer[BUF_SIZE];

    // Step 1: Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Step 2: Set up the server address
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(SERVER_PORT);
    serveraddr.sin_addr.s_addr = inet_addr(SERVER_IP);

    // Step 3: Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("Error connecting to server");
        exit(EXIT_FAILURE);
    }

    // Step 4: Login to the server
    printf("Logging in...\n");
    n = send(sockfd, "USER <username>\r\n", strlen("USER <username>\r\n"), 0);
    if (n < 0) {
        perror("Error sending login command");
        exit(EXIT_FAILURE);
    }

    n = recv(sockfd, buffer, BUF_SIZE, 0);
    if (n < 0) {
        perror("Error receiving login response");
        exit(EXIT_FAILURE);
    }

    printf("Login successful! Response: %s\n", buffer);

    // Step 5: Check for new emails
    printf("Checking for new emails...\n");
    n = send(sockfd, "STAT\r\n", strlen("STAT\r\n"), 0);
    if (n < 0) {
        perror("Error sending STAT command");
        exit(EXIT_FAILURE);
    }

    n = recv(sockfd, buffer, BUF_SIZE, 0);
    if (n < 0) {
        perror("Error receiving STAT response");
        exit(EXIT_FAILURE);
    }

    printf("New emails found! Response: %s\n", buffer);

    // Step 6: Download new emails
    printf("Downloading new emails...\n");
    n = send(sockfd, "RETR 1\r\n", strlen("RETR 1\r\n"), 0);
    if (n < 0) {
        perror("Error sending RETR command");
        exit(EXIT_FAILURE);
    }

    n = recv(sockfd, buffer, BUF_SIZE, 0);
    if (n < 0) {
        perror("Error receiving RETR response");
        exit(EXIT_FAILURE);
    }

    printf("New emails downloaded! Response: %s\n", buffer);

    // Step 7: Quit the server
    printf("Quitting...\n");
    n = send(sockfd, "QUIT\r\n", strlen("QUIT\r\n"), 0);
    if (n < 0) {
        perror("Error sending QUIT command");
        exit(EXIT_FAILURE);
    }

    n = recv(sockfd, buffer, BUF_SIZE, 0);
    if (n < 0) {
        perror("Error receiving QUIT response");
        exit(EXIT_FAILURE);
    }

    printf("Quitting successful! Response: %s\n", buffer);

    close(sockfd);
    return 0;
}