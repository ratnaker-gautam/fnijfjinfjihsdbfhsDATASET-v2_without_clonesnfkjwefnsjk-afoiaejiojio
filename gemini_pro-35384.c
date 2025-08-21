//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in servaddr;
    char buf[1024];

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <server IP> <username>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) == -1) {
        perror("inet_pton");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(1);
    }

    // Receive the welcome message
    memset(buf, 0, sizeof(buf));
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        exit(1);
    }

    // Send the username
    sprintf(buf, "USER %s\r\n", argv[2]);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive the response
    memset(buf, 0, sizeof(buf));
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        exit(1);
    }

    // Send the password
    sprintf(buf, "PASS %s\r\n", argv[3]);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive the response
    memset(buf, 0, sizeof(buf));
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        exit(1);
    }

    // List the messages
    sprintf(buf, "LIST\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive the response
    memset(buf, 0, sizeof(buf));
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        exit(1);
    }

    // Print the list of messages
    printf("%s", buf);

    // Close the socket
    close(sockfd);

    return 0;
}