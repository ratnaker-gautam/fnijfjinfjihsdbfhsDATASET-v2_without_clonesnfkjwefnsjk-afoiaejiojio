//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX 1024

void error(char *msg) {
    perror(msg);
    exit(0);
}

int main() {
    int sockfd, newsockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error("socket failed");

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr))<0) error("bind failed");

    listen(sockfd,5);
    clilen = sizeof(cli_addr);

    puts("Server is listening");

    while(1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&clilen);

        if (newsockfd < 0) error("accept failed");

        printf("Connection from %s\n", inet_ntoa(cli_addr.sin_addr));

        send(newsockfd, "Welcome to the server\n", strlen("Welcome to the server\n"), 0);

        close(newsockfd);
    }

    return 0;
}