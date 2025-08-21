//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX 100
#define PORT 8080
#define SA struct sockaddr

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, i, sd;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    portno = PORT;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (SA *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);

    while (1) {
        puts("Waiting for connections...");
        sd = accept(sockfd, (SA *)&cli_addr, &clilen);
        if (sd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        inet_ntop(AF_INET, &cli_addr.sin_addr, buffer, sizeof(buffer));
        printf("New connection from %s on port %d\n", buffer, ntohs(cli_addr.sin_port));

        send(sd, "Welcome to the server\r\n", strlen("Welcome to the server\r\n"), 0);
        close(sd);
    }

    return 0;
}