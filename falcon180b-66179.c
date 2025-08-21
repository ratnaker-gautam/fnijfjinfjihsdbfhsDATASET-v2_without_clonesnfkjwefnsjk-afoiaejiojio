//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080
#define MAX 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, addrlen, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Socket creation failed\n");
        exit(1);
    }

    printf("Socket created\n");

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed\n");
        exit(1);
    }

    printf("Bind successful\n");

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);

    printf("Waiting for connection...\n");

    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
        printf("Accept failed\n");
        exit(1);
    }

    printf("Connection accepted\n");

    while (1) {
        bzero(buffer, MAX);
        recv(newsockfd, buffer, MAX, 0);
        printf("Received message: %s\n", buffer);

        send(newsockfd, "ACK", 4, 0);
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}