//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define IMAP_PORT 143

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <host> <username> [<password>]\n", argv[0]);
        return 1;
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(IMAP_PORT);
    inet_pton(AF_INET, argv[1], &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        return 1;
    }

    char buf[1024];
    memset(buf, 0, sizeof(buf));
    recv(sockfd, buf, sizeof(buf), 0);
    printf("%s", buf);

    snprintf(buf, sizeof(buf), "LOGIN %s %s\r\n", argv[2], argv[3]);
    send(sockfd, buf, strlen(buf), 0);
    memset(buf, 0, sizeof(buf));
    recv(sockfd, buf, sizeof(buf), 0);
    printf("%s", buf);

    snprintf(buf, sizeof(buf), "LIST \"\"\r\n");
    send(sockfd, buf, strlen(buf), 0);
    memset(buf, 0, sizeof(buf));
    while (recv(sockfd, buf, sizeof(buf), 0) > 0) {
        printf("%s", buf);
    }

    close(sockfd);

    return 0;
}