//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char **argv) {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    memset((char *)&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    listen(sockfd, 3);

    while (1) {
        portno = htons(serv_addr.sin_port);

        cli_addr.sin_family = AF_INET;
        cli_addr.sin_port = portno;
        cli_addr.sin_addr.s_addr = INADDR_ANY;

        bzero(buffer, 1024);

        if ((n = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&portno)) < 0) {
            perror("accept");
            exit(1);
        }

        printf("Connection from %s\n", inet_ntoa(cli_addr.sin_addr));

        while ((n = recv(sockfd, buffer, sizeof(buffer), 0)) > 0) {
            printf("Received %s\n", buffer);
            send(sockfd, buffer, n, 0);
        }

        close(sockfd);
        exit(0);
    }
}