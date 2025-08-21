//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 25

int main(int argc, char *argv[])
{
    int sockfd, rv;
    struct sockaddr_in servaddr;
    char buffer[4096];

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <hostname> <message>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SMTP_PORT);

    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    rv = connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
    if (rv < 0) {
        perror("connect");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    rv = read(sockfd, buffer, sizeof(buffer));
    if (rv < 0) {
        perror("read");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("%s", buffer);

    rv = write(sockfd, "EHLO localhost\r\n", 16);
    if (rv < 0) {
        perror("write");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    rv = read(sockfd, buffer, sizeof(buffer));
    if (rv < 0) {
        perror("read");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("%s", buffer);

    rv = write(sockfd, "MAIL FROM: <me@localhost>\r\n", 30);
    if (rv < 0) {
        perror("write");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    rv = read(sockfd, buffer, sizeof(buffer));
    if (rv < 0) {
        perror("read");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("%s", buffer);

    rv = write(sockfd, "RCPT TO: <you@localhost>\r\n", 29);
    if (rv < 0) {
        perror("write");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    rv = read(sockfd, buffer, sizeof(buffer));
    if (rv < 0) {
        perror("read");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("%s", buffer);

    rv = write(sockfd, "DATA\r\n", 6);
    if (rv < 0) {
        perror("write");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    rv = read(sockfd, buffer, sizeof(buffer));
    if (rv < 0) {
        perror("read");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("%s", buffer);

    rv = write(sockfd, argv[2], strlen(argv[2]));
    if (rv < 0) {
        perror("write");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    rv = write(sockfd, "\r\n.\r\n", 5);
    if (rv < 0) {
        perror("write");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    rv = read(sockfd, buffer, sizeof(buffer));
    if (rv < 0) {
        perror("read");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("%s", buffer);

    rv = write(sockfd, "QUIT\r\n", 6);
    if (rv < 0) {
        perror("write");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    rv = read(sockfd, buffer, sizeof(buffer));
    if (rv < 0) {
        perror("read");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("%s", buffer);

    close(sockfd);

    return 0;
}