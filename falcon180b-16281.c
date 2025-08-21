//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/time.h>

#define MAX 100

int main() {
    int sockfd, newsockfd, portno, clilen, i, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    portno = 8080;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);
    puts("Waiting for connections...");

    while (1) {
        sd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);

        if (sd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection with %s\n", inet_ntoa(cli_addr.sin_addr));

        send(sd, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n", 73, 0);

        close(sd);
    }

    return 0;
}