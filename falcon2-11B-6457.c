//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error in socket creation");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = 8080;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error in binding");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);
    printf("Waiting for connection...\n");
    for (;;) {
        socklen_t clilen = sizeof(struct sockaddr_in);
        int newsockfd = accept(sockfd, (struct sockaddr *) &serv_addr, &clilen);
        if (newsockfd < 0) {
            perror("Error in accept");
            exit(EXIT_FAILURE);
        }
        printf("Connected to new client\n");
        while ((n = recv(newsockfd, buffer, sizeof(buffer), 0)) > 0) {
            printf("Received %d bytes from client: %s\n", n, buffer);
            send(newsockfd, buffer, n, 0);
        }
        close(newsockfd);
    }

    close(sockfd);
    return 0;
}