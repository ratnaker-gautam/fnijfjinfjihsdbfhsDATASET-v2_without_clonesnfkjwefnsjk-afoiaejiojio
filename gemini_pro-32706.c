//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <errno.h>

#define IMAP_PORT 143
#define IMAP_BUFFER_SIZE 4096

int main(int argc, char **argv)
{
    int sockfd, ret;
    struct sockaddr_in servaddr;
    char buffer[IMAP_BUFFER_SIZE];

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <hostname> <username>\n", argv[0]);
        return EXIT_FAILURE;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(IMAP_PORT);
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        return EXIT_FAILURE;
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    ret = read(sockfd, buffer, IMAP_BUFFER_SIZE);
    if (ret == -1) {
        perror("read");
        return EXIT_FAILURE;
    }

    printf("%s", buffer);

    snprintf(buffer, IMAP_BUFFER_SIZE, "A001 LOGIN %s\r\n", argv[2]);
    ret = write(sockfd, buffer, strlen(buffer));
    if (ret == -1) {
        perror("write");
        return EXIT_FAILURE;
    }

    ret = read(sockfd, buffer, IMAP_BUFFER_SIZE);
    if (ret == -1) {
        perror("read");
        return EXIT_FAILURE;
    }

    printf("%s", buffer);

    close(sockfd);
    return EXIT_SUCCESS;
}