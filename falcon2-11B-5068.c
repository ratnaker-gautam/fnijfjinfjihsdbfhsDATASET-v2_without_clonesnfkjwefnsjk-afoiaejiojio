//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main(int argc, char **argv) {
    int sockfd;
    struct sockaddr_in serv_addr;
    int optval = 1;
    char buffer[1024];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <IP_ADDRESS>\n", argv[0]);
        return 1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(80);
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        fprintf(stderr, "ERROR opening socket\n");
        return 1;
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) < 0) {
        fprintf(stderr, "ERROR setting socket option\n");
        return 1;
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        fprintf(stderr, "ERROR connecting to server\n");
        return 1;
    }

    if (send(sockfd, "GET / HTTP/1.1\r\nHost: example.com\r\n\r\n", 64, 0) < 0) {
        fprintf(stderr, "ERROR sending request\n");
        return 1;
    }

    if (recv(sockfd, buffer, 1024, 0) < 0) {
        fprintf(stderr, "ERROR receiving response\n");
        return 1;
    }

    printf("Received: %s\n", buffer);

    close(sockfd);

    return 0;
}