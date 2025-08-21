//Falcon2-11B DATASET v1.0 Category: Building a IMAP Client ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/time.h>
#include <time.h>
#include <errno.h>

#define PORT 993
#define SERVER_NAME "imap.example.com"

int main() {
    struct addrinfo *result, *rp;
    int status;
    int sockfd;
    int rv;
    char *command = NULL;
    struct timeval timeout;
    int recv_len;
    int send_len;
    char buffer[1024];

    timeout.tv_sec = 60;
    timeout.tv_usec = 0;

    result = NULL;
    status = getaddrinfo(SERVER_NAME, NULL, NULL, &result);
    if (status!= 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(status));
        exit(1);
    }

    for (rp = result; rp!= NULL; rp = rp->ai_next) {
        sockfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (sockfd < 0) {
            perror("socket");
            continue;
        }

        rv = connect(sockfd, rp->ai_addr, rp->ai_addrlen);
        if (rv < 0) {
            perror("connect");
            close(sockfd);
            continue;
        }

        break;
    }

    if (rp == NULL) {
        fprintf(stderr, "Failed to connect\n");
        exit(1);
    }

    memset(buffer, 0, sizeof(buffer));

    command = "LOGIN \"username\" \"password\"\r\n";
    send_len = strlen(command);

    rv = send(sockfd, command, send_len, 0);
    if (rv < 0) {
        perror("send");
        exit(1);
    }

    rv = recv(sockfd, buffer, sizeof(buffer), 0);
    if (rv < 0) {
        perror("recv");
        exit(1);
    }

    printf("Received: %s\n", buffer);

    command = "SELECT INBOX\r\n";
    send_len = strlen(command);

    rv = send(sockfd, command, send_len, 0);
    if (rv < 0) {
        perror("send");
        exit(1);
    }

    rv = recv(sockfd, buffer, sizeof(buffer), 0);
    if (rv < 0) {
        perror("recv");
        exit(1);
    }

    printf("Received: %s\n", buffer);

    command = "CLOSE\r\n";
    send_len = strlen(command);

    rv = send(sockfd, command, send_len, 0);
    if (rv < 0) {
        perror("send");
        exit(1);
    }

    close(sockfd);
    return 0;
}