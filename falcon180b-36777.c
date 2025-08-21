//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, clilen, ret;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[4096];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    ret = bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (ret == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    ret = listen(sockfd, BACKLOG);
    if (ret == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (TRUE) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd == -1) {
            printf("Error accepting connection\n");
            exit(1);
        }

        bzero(buffer, sizeof(buffer));
        ret = recv(newsockfd, buffer, sizeof(buffer), 0);
        if (ret == -1) {
            printf("Error receiving data\n");
            exit(1);
        }

        printf("Received data: %s", buffer);

        ret = send(newsockfd, "Data received", strlen("Data received"), 0);
        if (ret == -1) {
            printf("Error sending data\n");
            exit(1);
        }

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}