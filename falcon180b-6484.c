//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX 100
#define PORT 8080
#define SA struct sockaddr

int main() {
    int sockfd, newsockfd, portno, clilen, i, n;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;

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

        newsockfd = accept(sockfd, (SA *)&cli_addr, &clilen);

        if (newsockfd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection from IP: %s Port: %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        send(newsockfd, "Welcome to the server", strlen("Welcome to the server"), 0);

        while (1) {
            n = recv(newsockfd, buffer, MAX, 0);

            if (n < 0) {
                perror("recv");
                exit(EXIT_FAILURE);
            }

            if (n == 0) {
                printf("Client disconnected\n");
                break;
            }

            buffer[n] = '\0';
            printf("Received message: %s\n", buffer);

            if (strcmp(buffer, "exit") == 0) {
                break;
            }
        }

        close(newsockfd);
    }

    return 0;
}