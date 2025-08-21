//Falcon-180B DATASET v1.0 Category: Firewall ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <netdb.h>

#define BUF_SIZE 1024
#define PORT 80

int main() {
    int sockfd, newsockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);
    puts("Waiting for connections...");

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept failed");
            exit(1);
        }

        puts("New connection from:");
        printf("IP: %s\n", inet_ntoa(cli_addr.sin_addr));
        printf("Port: %d\n", ntohs(cli_addr.sin_port));

        char hostname[NI_MAXHOST];
        char service[NI_MAXSERV];
        memset(hostname, 0, NI_MAXHOST);
        memset(service, 0, NI_MAXSERV);
        if (getnameinfo((struct sockaddr *)&cli_addr, sizeof(cli_addr), hostname, NI_MAXHOST, service, NI_MAXSERV, 0) == 0) {
            printf("Hostname: %s\n", hostname);
        } else {
            printf("Hostname not available\n");
        }

        close(newsockfd);
    }

    return 0;
}