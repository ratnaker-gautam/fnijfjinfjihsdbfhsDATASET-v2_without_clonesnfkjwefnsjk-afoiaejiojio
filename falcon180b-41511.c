//Falcon-180B DATASET v1.0 Category: Networking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 10
#define BUFLEN 1024

int main() {
    int sockfd, newsockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFLEN];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, BACKLOG);
    clilen = sizeof(cli_addr);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("New connection from: ");
        printf("IP = %s\n", inet_ntoa(cli_addr.sin_addr));
        printf("Port = %d\n", ntohs(cli_addr.sin_port));

        send(newsockfd, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        while (1) {
            bzero(buffer, BUFLEN);
            n = recv(newsockfd, buffer, BUFLEN, 0);
            if (n <= 0) {
                printf("Connection closed by client.\n");
                close(newsockfd);
                break;
            }

            printf("Received message: %s\n", buffer);
            send(newsockfd, buffer, n, 0);
        }
    }

    return 0;
}