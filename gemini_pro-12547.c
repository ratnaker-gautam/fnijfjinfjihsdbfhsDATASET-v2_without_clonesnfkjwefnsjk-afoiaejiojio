//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP_PORT 110

int main(int argc, char **argv) {
    int sockfd;
    struct sockaddr_in servaddr;
    char *host;
    char *user;
    char *pass;
    char buf[1024];
    int n;

    if (argc != 4) {
        fprintf(stderr, "Usage: %s <host> <user> <pass>\n", argv[0]);
        return 1;
    }

    host = argv[1];
    user = argv[2];
    pass = argv[3];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(host);
    servaddr.sin_port = htons(POP_PORT);

    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        return 1;
    }

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return 1;
    }

    printf("%s", buf);

    snprintf(buf, sizeof(buf), "USER %s\r\n", user);
    n = send(sockfd, buf, strlen(buf), 0);
    if (n == -1) {
        perror("send");
        return 1;
    }

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return 1;
    }

    printf("%s", buf);

    snprintf(buf, sizeof(buf), "PASS %s\r\n", pass);
    n = send(sockfd, buf, strlen(buf), 0);
    if (n == -1) {
        perror("send");
        return 1;
    }

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return 1;
    }

    printf("%s", buf);

    snprintf(buf, sizeof(buf), "LIST\r\n");
    n = send(sockfd, buf, strlen(buf), 0);
    if (n == -1) {
        perror("send");
        return 1;
    }

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return 1;
    }

    printf("%s", buf);

    close(sockfd);

    return 0;
}