//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <server> <username>\n", argv[0]);
        exit(1);
    }

    // Create a TCP socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Connect to the POP3 server
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
        fprintf(stderr, "inet_pton error for %s\n", argv[1]);
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(1);
    }

    // Receive the POP3 greeting
    char buf[1024];
    if (recv(sockfd, buf, sizeof(buf), 0) <= 0) {
        perror("recv");
        exit(1);
    }

    printf("%s", buf);

    // Send the USER command
    sprintf(buf, "USER %s\r\n", argv[2]);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive the USER response
    if (recv(sockfd, buf, sizeof(buf), 0) <= 0) {
        perror("recv");
        exit(1);
    }

    printf("%s", buf);

    // Send the PASS command
    sprintf(buf, "PASS ***\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive the PASS response
    if (recv(sockfd, buf, sizeof(buf), 0) <= 0) {
        perror("recv");
        exit(1);
    }

    printf("%s", buf);

    // Send the LIST command
    sprintf(buf, "LIST\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive the LIST response
    while (1) {
        if (recv(sockfd, buf, sizeof(buf), 0) <= 0) {
            perror("recv");
            exit(1);
        }

        printf("%s", buf);

        if (strcmp(buf, ".\r\n") == 0) {
            break;
        }
    }

    // Send the RETR command
    sprintf(buf, "RETR 1\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive the RETR response
    while (1) {
        if (recv(sockfd, buf, sizeof(buf), 0) <= 0) {
            perror("recv");
            exit(1);
        }

        printf("%s", buf);

        if (strcmp(buf, ".\r\n") == 0) {
            break;
        }
    }

    // Send the QUIT command
    sprintf(buf, "QUIT\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Close the socket
    close(sockfd);

    return 0;
}