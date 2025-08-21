//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX 100

int main() {
    int sockfd, newsockfd, portno, clilen, i;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t len;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("socket failed\n");
        exit(0);
    }

    portno = 8080;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed\n");
        exit(0);
    }

    listen(sockfd, 5);

    printf("Server is listening on port %d\n", portno);

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            printf("accept failed\n");
            exit(0);
        }

        printf("Connection with client established\n");

        while (1) {
            memset(buffer, '\0', MAX);
            i = recv(newsockfd, buffer, MAX, 0);
            if (i < 0) {
                printf("recv failed\n");
                exit(0);
            }

            if (strcmp(buffer, "exit") == 0) {
                close(newsockfd);
                printf("Connection with client closed\n");
                break;
            }

            send(newsockfd, buffer, strlen(buffer), 0);
        }
    }

    return 0;
}