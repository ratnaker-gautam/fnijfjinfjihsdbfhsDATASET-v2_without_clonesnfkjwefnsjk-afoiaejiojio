//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define FTP_PORT 21

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <hostname> <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(FTP_PORT);
    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid hostname: %s\n", argv[1]);
        exit(EXIT_FAILURE);
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    char buf[1024];
    int n;

    n = read(sockfd, buf, sizeof(buf));
    if (n < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    printf("%s", buf);

    sprintf(buf, "USER anonymous\n");
    n = send(sockfd, buf, strlen(buf), 0);
    if (n < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    n = read(sockfd, buf, sizeof(buf));
    if (n < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    printf("%s", buf);

    sprintf(buf, "PASS guest@example.com\n");
    n = send(sockfd, buf, strlen(buf), 0);
    if (n < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    n = read(sockfd, buf, sizeof(buf));
    if (n < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    printf("%s", buf);

    sprintf(buf, "TYPE I\n");
    n = send(sockfd, buf, strlen(buf), 0);
    if (n < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    n = read(sockfd, buf, sizeof(buf));
    if (n < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    printf("%s", buf);

    sprintf(buf, "RETR %s\n", argv[2]);
    n = send(sockfd, buf, strlen(buf), 0);
    if (n < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    n = read(sockfd, buf, sizeof(buf));
    if (n < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    printf("%s", buf);

    FILE *fp = fopen(argv[2], "wb");
    if (fp == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    while ((n = read(sockfd, buf, sizeof(buf))) > 0) {
        fwrite(buf, n, 1, fp);
    }

    if (n < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    fclose(fp);

    sprintf(buf, "QUIT\n");
    n = send(sockfd, buf, strlen(buf), 0);
    if (n < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    n = read(sockfd, buf, sizeof(buf));
    if (n < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    printf("%s", buf);

    close(sockfd);

    return 0;
}