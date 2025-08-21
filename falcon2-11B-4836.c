//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_BUF 1024

int main(int argc, char *argv[]) {
    struct sockaddr_in server;
    int sockfd, n, addrlen;
    char recv_buf[MAX_BUF];
    char send_buf[MAX_BUF];
    char hostname[256];
    char ip[16];

    gethostname(hostname, sizeof(hostname));

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    inet_aton(hostname, &server.sin_addr);
    server.sin_port = htons(33434);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *) &server, sizeof(server)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    if (sendto(sockfd, "hello world\n", 12, 0, (struct sockaddr *) &server, sizeof(server)) < 0) {
        perror("sendto");
        exit(EXIT_FAILURE);
    }

    n = recv(sockfd, recv_buf, MAX_BUF, 0);
    if (n < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    printf("%s\n", recv_buf);
    return 0;
}