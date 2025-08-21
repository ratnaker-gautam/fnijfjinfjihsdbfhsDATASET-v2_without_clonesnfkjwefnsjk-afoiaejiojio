//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 143
#define MAX_LINE_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <server_address> <username>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        close(sockfd);
        return EXIT_FAILURE;
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        close(sockfd);
        return EXIT_FAILURE;
    }

    char buf[MAX_LINE_SIZE];
    int n;
    memset(buf, 0, MAX_LINE_SIZE);
    if ((n = read(sockfd, buf, MAX_LINE_SIZE - 1)) <= 0) {
        perror("read");
        close(sockfd);
        return EXIT_FAILURE;
    }

    printf("Server: %s", buf);

    memset(buf, 0, MAX_LINE_SIZE);
    sprintf(buf, "A001 LOGIN %s\r\n", argv[2]);
    if ((n = write(sockfd, buf, strlen(buf))) < 0) {
        perror("write");
        close(sockfd);
        return EXIT_FAILURE;
    }

    memset(buf, 0, MAX_LINE_SIZE);
    if ((n = read(sockfd, buf, MAX_LINE_SIZE - 1)) <= 0) {
        perror("read");
        close(sockfd);
        return EXIT_FAILURE;
    }

    printf("Server: %s", buf);

    close(sockfd);

    return EXIT_SUCCESS;
}