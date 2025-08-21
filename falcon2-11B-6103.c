//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    int sockfd, portno, clilen, n;
    struct sockaddr_in serveraddr, cliaddr;
    char buf[1024];

    if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 ) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(8080);
    serveraddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *) &serveraddr, sizeof(serveraddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1) {
        if ((clilen = sizeof(cliaddr)) < 0) {
            perror("getpeername");
            exit(EXIT_FAILURE);
        }
        if ((clilen = sizeof(cliaddr)) < 0) {
            perror("getsockname");
            exit(EXIT_FAILURE);
        }
        if ((n = sizeof(buf)) < 0) {
            perror("recvfrom");
            exit(EXIT_FAILURE);
        }

        if ((n = recvfrom(sockfd, buf, sizeof(buf), 0, (struct sockaddr *) &cliaddr, &clilen)) < 0) {
            perror("recvfrom");
            exit(EXIT_FAILURE);
        }

        if (n > 0) {
            printf("Received from client: %s\n", buf);
        }

        if (close(sockfd) < 0) {
            perror("close");
            exit(EXIT_FAILURE);
        }
    }

    return 0;
}