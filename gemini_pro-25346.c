//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_LINE 1024
#define SMTP_PORT 25

int main(int argc, char *argv[]) {
    int sockfd, n;
    char buf[MAX_LINE];
    struct sockaddr_in servaddr;

    if (argc != 4) {
        fprintf(stderr, "Usage: %s <server> <from> <to>\n", argv[0]);
        exit(1);
    }

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
        fprintf(stderr, "inet_pton error for %s\n", argv[1]);
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(1);
    }

    if (recv(sockfd, buf, MAX_LINE, 0) == -1) {
        perror("recv");
        exit(1);
    }
    printf("%s", buf);

    snprintf(buf, sizeof(buf), "HELO %s\r\n", argv[1]);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        exit(1);
    }

    if (recv(sockfd, buf, MAX_LINE, 0) == -1) {
        perror("recv");
        exit(1);
    }
    printf("%s", buf);

    snprintf(buf, sizeof(buf), "MAIL FROM:<%s>\r\n", argv[2]);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        exit(1);
    }

    if (recv(sockfd, buf, MAX_LINE, 0) == -1) {
        perror("recv");
        exit(1);
    }
    printf("%s", buf);

    snprintf(buf, sizeof(buf), "RCPT TO:<%s>\r\n", argv[3]);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        exit(1);
    }

    if (recv(sockfd, buf, MAX_LINE, 0) == -1) {
        perror("recv");
        exit(1);
    }
    printf("%s", buf);

    snprintf(buf, sizeof(buf), "DATA\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        exit(1);
    }

    if (recv(sockfd, buf, MAX_LINE, 0) == -1) {
        perror("recv");
        exit(1);
    }
    printf("%s", buf);

    snprintf(buf, sizeof(buf), "Subject: Test Email\r\n\r\nThis is a test email.\r\n.\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        exit(1);
    }

    if (recv(sockfd, buf, MAX_LINE, 0) == -1) {
        perror("recv");
        exit(1);
    }
    printf("%s", buf);

    snprintf(buf, sizeof(buf), "QUIT\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        exit(1);
    }

    if (recv(sockfd, buf, MAX_LINE, 0) == -1) {
        perror("recv");
        exit(1);
    }
    printf("%s", buf);

    close(sockfd);

    return 0;
}