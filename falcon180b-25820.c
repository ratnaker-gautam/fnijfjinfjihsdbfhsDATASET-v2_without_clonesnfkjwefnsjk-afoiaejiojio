//Falcon-180B DATASET v1.0 Category: Networking ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX 100

int main() {
    int sockfd, newsockfd, portno, clilen, i;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket");
        exit(0);
    }

    portno = 8080;
    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    listen(sockfd, 5);

    clilen = sizeof(cli_addr);
    puts("Waiting for connections...");

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            printf("Error accepting");
            exit(0);
        }

        printf("Connection accepted\n");

        while (1) {
            bzero(buffer, MAX);
            fgets(buffer, MAX, stdin);
            send(newsockfd, buffer, strlen(buffer), 0);

            bzero(buffer, MAX);
            recv(newsockfd, buffer, MAX, 0);
            printf("Client: %s", buffer);

            if (strcmp(buffer, "exit") == 0) {
                break;
            }
        }

        close(newsockfd);
    }

    return 0;
}