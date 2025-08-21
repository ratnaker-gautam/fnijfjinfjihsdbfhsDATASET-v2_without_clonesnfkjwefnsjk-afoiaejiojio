//MISTRAL-7B DATASET v1.0 Category: Socket programming ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAXLINE 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in serveraddr, clientaddr;
    char buffer[MAXLINE];

    if (argc != 1) {
        fprintf(stderr, "Usage: %s\n", argv[0]);
        exit(1);
    }

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = INADDR_ANY;
    serveraddr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serveraddr, sizeof(serveraddr)) < 0) {
        perror("bind");
        exit(1);
    }

    listen(sockfd, 5);
    clientlen = sizeof(clientaddr);

    while (1) {
        printf("Waiting for incoming connection...\n");
        newsockfd = accept(sockfd, (struct sockaddr *) &clientaddr, &clientlen);
        if (newsockfd < 0) {
            perror("accept");
            continue;
        }

        printf("Connection accepted from %s:%d\n",
               inet_ntoa(clientaddr.sin_addr),
               ntohs(clientaddr.sin_port));

        memset(buffer, 0, MAXLINE);
        recv(newsockfd, buffer, MAXLINE, 0);
        printf("Received message: %s\n", buffer);

        strcpy(buffer, "Echo: ");
        strcat(buffer, buffer);
        send(newsockfd, buffer, strlen(buffer), 0);

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}