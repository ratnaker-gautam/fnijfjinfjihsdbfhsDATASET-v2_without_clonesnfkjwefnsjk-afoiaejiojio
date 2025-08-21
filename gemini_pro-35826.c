//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110

int main(int argc, char **argv) {
    int sockfd;
    struct sockaddr_in servaddr;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <server> <username>\n", argv[0]);
        return EXIT_FAILURE;
    }

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(POP3_PORT);

    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        return EXIT_FAILURE;
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        return EXIT_FAILURE;
    }

    char buf[1024];
    int n;

    // Receive welcome message
    if ((n = recv(sockfd, buf, sizeof(buf), 0)) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("%s", buf);

    // Send USER command
    snprintf(buf, sizeof(buf), "USER %s\r\n", argv[2]);
    if ((n = send(sockfd, buf, strlen(buf), 0)) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive USER response
    if ((n = recv(sockfd, buf, sizeof(buf), 0)) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("%s", buf);

    // Send PASS command
    snprintf(buf, sizeof(buf), "PASS %s\r\n", argv[3]);
    if ((n = send(sockfd, buf, strlen(buf), 0)) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive PASS response
    if ((n = recv(sockfd, buf, sizeof(buf), 0)) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("%s", buf);

    // Send STAT command
    snprintf(buf, sizeof(buf), "STAT\r\n");
    if ((n = send(sockfd, buf, strlen(buf), 0)) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive STAT response
    if ((n = recv(sockfd, buf, sizeof(buf), 0)) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("%s", buf);

    // Send LIST command
    snprintf(buf, sizeof(buf), "LIST\r\n");
    if ((n = send(sockfd, buf, strlen(buf), 0)) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive LIST response
    if ((n = recv(sockfd, buf, sizeof(buf), 0)) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("%s", buf);

    // Send RETR command
    snprintf(buf, sizeof(buf), "RETR 1\r\n");
    if ((n = send(sockfd, buf, strlen(buf), 0)) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive RETR response
    if ((n = recv(sockfd, buf, sizeof(buf), 0)) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("%s", buf);

    // Send QUIT command
    snprintf(buf, sizeof(buf), "QUIT\r\n");
    if ((n = send(sockfd, buf, strlen(buf), 0)) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive QUIT response
    if ((n = recv(sockfd, buf, sizeof(buf), 0)) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("%s", buf);

    close(sockfd);

    return EXIT_SUCCESS;
}