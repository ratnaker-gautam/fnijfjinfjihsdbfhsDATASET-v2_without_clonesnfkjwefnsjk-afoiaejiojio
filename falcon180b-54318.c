//Falcon-180B DATASET v1.0 Category: Networking ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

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
    if (sockfd < 0)
        error("socket failed");

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error("bind failed");

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0)
            error("accept failed");

        printf("Got a connection from %s\n", inet_ntoa(cli_addr.sin_addr));

        send(newsockfd, "Welcome to the surreal world of networking!", strlen("Welcome to the surreal world of networking!"), 0);

        while (1) {
            bzero(buffer, MAX);
            int n = recv(newsockfd, buffer, MAX, 0);
            if (n <= 0)
                break;

            printf("Received: %s\n", buffer);

            if (strcmp(buffer, "exit") == 0) {
                printf("Connection closed\n");
                break;
            }
        }

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}