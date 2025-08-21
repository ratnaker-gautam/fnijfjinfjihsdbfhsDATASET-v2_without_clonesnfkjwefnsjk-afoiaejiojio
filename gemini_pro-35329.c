//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT 25

int main(int argc, char **argv)
{
    if (argc < 4) {
        printf("Usage: %s <server> <from> <to>\n", argv[0]);
        return 1;
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        return 1;
    }

    char buf[1024];
    recv(sockfd, buf, sizeof(buf), 0);
    printf("%s", buf);

    snprintf(buf, sizeof(buf), "EHLO %s\r\n", argv[1]);
    send(sockfd, buf, strlen(buf), 0);
    recv(sockfd, buf, sizeof(buf), 0);
    printf("%s", buf);

    snprintf(buf, sizeof(buf), "MAIL FROM:<%s>\r\n", argv[2]);
    send(sockfd, buf, strlen(buf), 0);
    recv(sockfd, buf, sizeof(buf), 0);
    printf("%s", buf);

    snprintf(buf, sizeof(buf), "RCPT TO:<%s>\r\n", argv[3]);
    send(sockfd, buf, strlen(buf), 0);
    recv(sockfd, buf, sizeof(buf), 0);
    printf("%s", buf);

    snprintf(buf, sizeof(buf), "DATA\r\n");
    send(sockfd, buf, strlen(buf), 0);
    recv(sockfd, buf, sizeof(buf), 0);
    printf("%s", buf);

    snprintf(buf, sizeof(buf), "Subject: %s\r\n\r\n", argv[4]);
    send(sockfd, buf, strlen(buf), 0);

    for (int i = 5; i < argc; i++) {
        snprintf(buf, sizeof(buf), "%s\r\n", argv[i]);
        send(sockfd, buf, strlen(buf), 0);
    }

    snprintf(buf, sizeof(buf), ".\r\n");
    send(sockfd, buf, strlen(buf), 0);
    recv(sockfd, buf, sizeof(buf), 0);
    printf("%s", buf);

    snprintf(buf, sizeof(buf), "QUIT\r\n");
    send(sockfd, buf, strlen(buf), 0);
    recv(sockfd, buf, sizeof(buf), 0);
    printf("%s", buf);

    close(sockfd);
    return 0;
}