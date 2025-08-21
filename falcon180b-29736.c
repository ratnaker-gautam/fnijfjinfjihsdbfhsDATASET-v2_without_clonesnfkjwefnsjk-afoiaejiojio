//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAX 100

int main(int argc, char *argv[]) {

    int sockfd, newsockfd, portno, clilen, i;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("socket failed");
        exit(0);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    portno = 8080;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed");
        exit(0);
    }

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);
    puts("Waiting for connection...");

    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&clilen);
    if (newsockfd < 0) {
        printf("accept failed");
        exit(0);
    }

    for(i=0;i<5;i++) {
        send(newsockfd, "Surrealism", strlen("Surrealism"), 0);
        sleep(1);
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}