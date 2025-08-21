//Falcon2-11B DATASET v1.0 Category: Building a IMAP Client ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 143
#define MAX_MESSAGE_SIZE 1000

int main() {
    int socketfd, status, n;
    struct sockaddr_in serveraddr;
    char buffer[MAX_MESSAGE_SIZE];
    char response[MAX_MESSAGE_SIZE];

    socketfd = socket(AF_INET, SOCK_STREAM, 0);
    if (socketfd < 0) {
        perror("Socket creation failed");
        return 1;
    }

    bzero(&serveraddr, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = inet_addr("mail.example.com");
    serveraddr.sin_port = htons(PORT);

    if (connect(socketfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("Connection failed");
        return 1;
    }

    printf("Connected to IMAP server.\n");

    // Send login command
    sprintf(buffer, "LOGIN username password");
    status = send(socketfd, buffer, strlen(buffer), 0);
    if (status < 0) {
        perror("Failed to send login command");
        return 1;
    }

    // Receive and print response
    bzero(response, MAX_MESSAGE_SIZE);
    status = recv(socketfd, response, MAX_MESSAGE_SIZE, 0);
    if (status < 0) {
        perror("Failed to receive response");
        return 1;
    }

    printf("Response: %s\n", response);

    // Send SELECT command
    sprintf(buffer, "SELECT INBOX");
    status = send(socketfd, buffer, strlen(buffer), 0);
    if (status < 0) {
        perror("Failed to send SELECT command");
        return 1;
    }

    // Receive and print response
    bzero(response, MAX_MESSAGE_SIZE);
    status = recv(socketfd, response, MAX_MESSAGE_SIZE, 0);
    if (status < 0) {
        perror("Failed to receive response");
        return 1;
    }

    printf("Response: %s\n", response);

    // Send EXAMINE command
    sprintf(buffer, "EXAMINE %d", MAX_MESSAGE_SIZE);
    status = send(socketfd, buffer, strlen(buffer), 0);
    if (status < 0) {
        perror("Failed to send EXAMINE command");
        return 1;
    }

    // Receive and print response
    bzero(response, MAX_MESSAGE_SIZE);
    status = recv(socketfd, response, MAX_MESSAGE_SIZE, 0);
    if (status < 0) {
        perror("Failed to receive response");
        return 1;
    }

    printf("Response: %s\n", response);

    // Send FETCH command
    sprintf(buffer, "FETCH 1 (FLAGS BODY[HEADER.FIELDS (FROM TO)])");
    status = send(socketfd, buffer, strlen(buffer), 0);
    if (status < 0) {
        perror("Failed to send FETCH command");
        return 1;
    }

    // Receive and print response
    bzero(response, MAX_MESSAGE_SIZE);
    status = recv(socketfd, response, MAX_MESSAGE_SIZE, 0);
    if (status < 0) {
        perror("Failed to receive response");
        return 1;
    }

    printf("Response: %s\n", response);

    // Close the connection
    close(socketfd);

    return 0;
}