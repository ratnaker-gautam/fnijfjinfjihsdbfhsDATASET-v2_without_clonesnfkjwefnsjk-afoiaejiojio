//MISTRAL-7B DATASET v1.0 Category: Email Client ; Style: minimalist
#include <arpa/inet.h>
#include <netdb.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 10024
#define MAX_BUFFER 1024

int main() {
    int sockfd, newsockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_BUFFER];
    ssize_t n;
    bool connected = false;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);

    printf("Waiting for incoming connection...\n");
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);

    if (newsockfd < 0) {
        perror("ERROR on accept");
        exit(EXIT_FAILURE);
    }

    printf("Connection from %s:%d\n",
           inet_ntoa(cli_addr.sin_addr),
           ntohs(cli_addr.sin_port));

    connected = true;

    while (true) {
        bzero(buffer, MAX_BUFFER);
        n = recv(newsockfd, buffer, MAX_BUFFER, 0);

        if (n < 0) {
            perror("ERROR while receiving");
            exit(EXIT_FAILURE);
        }

        printf("Received message: %s", buffer);

        bzero(buffer, MAX_BUFFER);

        fgets(buffer, MAX_BUFFER, stdin);

        if (strncmp(buffer, "QUIT\n", 4) == 0) {
            send(newsockfd, buffer, strlen(buffer), 0);
            close(newsockfd);
            close(sockfd);
            exit(EXIT_SUCCESS);
        }

        send(newsockfd, buffer, strlen(buffer), 0);
    }

    return EXIT_SUCCESS;
}