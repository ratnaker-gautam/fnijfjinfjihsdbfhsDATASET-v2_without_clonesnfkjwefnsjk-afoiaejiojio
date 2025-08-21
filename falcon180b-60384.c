//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX 100

int main() {
    int sockfd, newsockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("socket failed\n");
        exit(0);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed\n");
        exit(0);
    }

    listen(sockfd, 5);
    printf("server started\n");

    clilen = sizeof(cli_addr);
    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr*)&cli_addr, &clilen);
        if (newsockfd < 0) {
            printf("accept failed\n");
            exit(0);
        }
        printf("client connected\n");

        while (1) {
            bzero(buffer, MAX);
            n = read(newsockfd, buffer, MAX);
            if (n < 0) {
                printf("read failed\n");
                exit(0);
            } else if (n == 0) {
                printf("client disconnected\n");
                close(newsockfd);
                break;
            }

            printf("message received: %s\n", buffer);

            send(newsockfd, buffer, strlen(buffer), 0);
        }
    }
    return 0;
}