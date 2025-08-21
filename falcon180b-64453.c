//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX 100

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in servernode, clientnode;
    int addrlen = sizeof(clientnode);
    char buffer[MAX];
    int bytes;
    char *message = "Welcome to the server!";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    portno = 8080;

    memset(&servernode, 0, sizeof(servernode));
    servernode.sin_family = AF_INET;
    servernode.sin_addr.s_addr = INADDR_ANY;
    servernode.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&servernode, sizeof(servernode)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1) {
        printf("Waiting for connection...\n");
        newsockfd = accept(sockfd, (struct sockaddr *)&clientnode, addrlen);
        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        bytes = send(newsockfd, message, strlen(message), 0);
        if (bytes < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }

        printf("Message sent successfully!\n");
        close(newsockfd);
    }

    return 0;
}