//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT 25
#define MAX_LINE_LENGTH 512

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <server> <from> <to>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Connect to the server
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        return EXIT_FAILURE;
    }
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Receive the greeting
    char line[MAX_LINE_LENGTH];
    if (recv(sockfd, line, MAX_LINE_LENGTH, 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s\n", line);

    // Send the HELO command
    snprintf(line, MAX_LINE_LENGTH, "HELO %s\r\n", "localhost");
    if (send(sockfd, line, strlen(line), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }
    if (recv(sockfd, line, MAX_LINE_LENGTH, 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s\n", line);

    // Send the MAIL FROM command
    snprintf(line, MAX_LINE_LENGTH, "MAIL FROM:<%s>\r\n", argv[2]);
    if (send(sockfd, line, strlen(line), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }
    if (recv(sockfd, line, MAX_LINE_LENGTH, 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s\n", line);

    // Send the RCPT TO command
    snprintf(line, MAX_LINE_LENGTH, "RCPT TO:<%s>\r\n", argv[3]);
    if (send(sockfd, line, strlen(line), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }
    if (recv(sockfd, line, MAX_LINE_LENGTH, 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s\n", line);

    // Send the DATA command
    if (send(sockfd, "DATA\r\n", strlen("DATA\r\n"), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }
    if (recv(sockfd, line, MAX_LINE_LENGTH, 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s\n", line);

    // Send the message body
    char message[MAX_LINE_LENGTH];
    while (fgets(message, MAX_LINE_LENGTH, stdin)) {
        if (send(sockfd, message, strlen(message), 0) == -1) {
            perror("send");
            return EXIT_FAILURE;
        }
    }
    if (send(sockfd, "\r\n.\r\n", strlen("\r\n.\r\n"), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }
    if (recv(sockfd, line, MAX_LINE_LENGTH, 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s\n", line);

    // Send the QUIT command
    if (send(sockfd, "QUIT\r\n", strlen("QUIT\r\n"), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }
    if (recv(sockfd, line, MAX_LINE_LENGTH, 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s\n", line);

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}