//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <netdb.h>
#include <unistd.h>

#define BUFSIZE 1024

int main(int argc, char **argv) {
    int sockfd, portno, n;
    int maxfd;
    fd_set masterfds, readfds;
    char *ip;
    struct sockaddr_in servaddr;
    struct hostent *server;

    FD_ZERO(&masterfds);
    FD_ZERO(&readfds);

    if (argc!= 3) {
        printf("usage: %s <IP address> <port number>\n", argv[0]);
        exit(0);
    }

    ip = argv[1];
    portno = atoi(argv[2]);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("socket failed\n");
        exit(0);
    }

    server = gethostbyname(ip);
    if (server == NULL) {
        printf("host not found\n");
        exit(0);
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    bcopy((char *)server->h_addr, (char *)&servaddr.sin_addr.s_addr, server->h_length);
    servaddr.sin_port = htons(portno);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        printf("connect failed\n");
        exit(0);
    }

    FD_SET(sockfd, &masterfds);
    maxfd = sockfd;

    while (1) {
        readfds = masterfds;
        if (select(maxfd + 1, &readfds, NULL, NULL, NULL) < 0) {
            printf("select failed\n");
            exit(0);
        }

        for (n = 0; n <= maxfd; n++) {
            if (FD_ISSET(n, &readfds)) {
                if (n == sockfd) {
                    char buffer[BUFSIZE];
                    int bytes_received;

                    bytes_received = recv(sockfd, buffer, BUFSIZE, 0);
                    if (bytes_received <= 0) {
                        printf("disconnected\n");
                        close(sockfd);
                        exit(0);
                    }

                    printf("%s", buffer);
                } else {
                    printf("error on socket %d\n", n);
                    close(n);
                    FD_CLR(n, &masterfds);
                }
            }
        }
    }

    return 0;
}