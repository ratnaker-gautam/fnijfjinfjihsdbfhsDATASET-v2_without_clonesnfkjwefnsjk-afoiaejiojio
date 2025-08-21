//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define MAX 1000
#define PORT 8080

void error(char *message) {
    perror(message);
    exit(1);
}

int main() {
    int sockfd, newsockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == 0)
        error("socket failed");

    memset(&serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error("bind failed");

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);
    puts("Waiting for connection...");

    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0)
        error("accept failed");

    puts("Connection established");

    while (1) {
        memset(buffer, 0, MAX);
        int n = recv(newsockfd, buffer, MAX, 0);
        if (n <= 0) {
            puts("Disconnected");
            break;
        }
        send(newsockfd, buffer, n, 0);
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}