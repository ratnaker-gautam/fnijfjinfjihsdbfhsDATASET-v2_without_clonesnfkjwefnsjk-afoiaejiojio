//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
    struct sockaddr_in server_addr;
    int sockfd, len;
    char buf[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(143);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return EXIT_FAILURE;
    }

    len = recv(sockfd, buf, sizeof(buf), 0);
    if (len < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("%s", buf);

    strcpy(buf, "A001 LOGIN username password\r\n");
    len = send(sockfd, buf, strlen(buf), 0);
    if (len < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    len = recv(sockfd, buf, sizeof(buf), 0);
    if (len < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("%s", buf);

    strcpy(buf, "A002 SELECT inbox\r\n");
    len = send(sockfd, buf, strlen(buf), 0);
    if (len < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    len = recv(sockfd, buf, sizeof(buf), 0);
    if (len < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("%s", buf);

    strcpy(buf, "A003 FETCH 1 BODY[TEXT]\r\n");
    len = send(sockfd, buf, strlen(buf), 0);
    if (len < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    len = recv(sockfd, buf, sizeof(buf), 0);
    if (len < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("%s", buf);

    strcpy(buf, "A004 LOGOUT\r\n");
    len = send(sockfd, buf, strlen(buf), 0);
    if (len < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    len = recv(sockfd, buf, sizeof(buf), 0);
    if (len < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("%s", buf);

    close(sockfd);

    return EXIT_SUCCESS;
}