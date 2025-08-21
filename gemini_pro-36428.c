//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <errno.h>
#include <ctype.h>

#define MAX_LINE 1024

int main(int argc, char **argv) {
    int sockfd;
    struct sockaddr_in servaddr;
    char line[MAX_LINE];
    char *host = "pop.mailserver.com";
    int port = 110;
    char *user = "username";
    char *pass = "password";

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);
    if (inet_pton(AF_INET, host, &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Receive the welcome message from the server
    if (recv(sockfd, line, MAX_LINE, 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s\n", line);

    // Send the USER command
    snprintf(line, MAX_LINE, "USER %s\r\n", user);
    if (send(sockfd, line, strlen(line), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the USER response from the server
    if (recv(sockfd, line, MAX_LINE, 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s\n", line);

    // Send the PASS command
    snprintf(line, MAX_LINE, "PASS %s\r\n", pass);
    if (send(sockfd, line, strlen(line), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the PASS response from the server
    if (recv(sockfd, line, MAX_LINE, 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s\n", line);

    // List the messages
    snprintf(line, MAX_LINE, "LIST\r\n");
    if (send(sockfd, line, strlen(line), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the LIST response from the server
    while (recv(sockfd, line, MAX_LINE, 0) > 0) {
        printf("%s\n", line);
    }

    // Quit the server
    snprintf(line, MAX_LINE, "QUIT\r\n");
    if (send(sockfd, line, strlen(line), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    close(sockfd);

    return 0;
}