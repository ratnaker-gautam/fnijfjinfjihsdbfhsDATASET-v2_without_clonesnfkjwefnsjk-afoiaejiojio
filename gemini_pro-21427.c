//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <string.h>
#include <unistd.h>

#define PORT 21
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in servaddr;
    char buffer[BUFFER_SIZE];
    char *host, *filename;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <host> <filename>\n", argv[0]);
        return 1;
    }

    host = argv[1];
    filename = argv[2];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, host, &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        return 1;
    }

    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
        perror("read");
        return 1;
    }

    printf("%s", buffer);

    snprintf(buffer, BUFFER_SIZE, "USER anonymous\r\n");
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("write");
        return 1;
    }

    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
        perror("read");
        return 1;
    }

    printf("%s", buffer);

    snprintf(buffer, BUFFER_SIZE, "PASS anonymous@example.com\r\n");
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("write");
        return 1;
    }

    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
        perror("read");
        return 1;
    }

    printf("%s", buffer);

    snprintf(buffer, BUFFER_SIZE, "TYPE I\r\n");
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("write");
        return 1;
    }

    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
        perror("read");
        return 1;
    }

    printf("%s", buffer);

    snprintf(buffer, BUFFER_SIZE, "RETR %s\r\n", filename);
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("write");
        return 1;
    }

    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
        perror("read");
        return 1;
    }

    printf("%s", buffer);

    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    while ((n = read(sockfd, buffer, BUFFER_SIZE)) > 0) {
        fwrite(buffer, 1, n, fp);
    }

    fclose(fp);

    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
        perror("read");
        return 1;
    }

    printf("%s", buffer);

    snprintf(buffer, BUFFER_SIZE, "QUIT\r\n");
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("write");
        return 1;
    }

    close(sockfd);

    return 0;
}