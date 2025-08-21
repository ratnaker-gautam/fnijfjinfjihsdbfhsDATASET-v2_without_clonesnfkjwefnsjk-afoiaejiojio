//MISTRAL-7B DATASET v1.0 Category: Email Client ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8888
#define MAX_BUFFER 2048
#define SERVER_ADDRESS "127.0.0.1"

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char const *argv[]) {
    int sockfd, newsockfd, portno, clilen;
    char buffer[MAX_BUFFER];
    struct sockaddr_in serv_addr, cli_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("ERROR opening socket");

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
        error("ERROR on binding");

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &clilen);
        if (newsockfd < 0)
            error("ERROR on accept");

        bzero(buffer, MAX_BUFFER);
        read(newsockfd, buffer, MAX_BUFFER);
        printf("Received message: %s", buffer);

        bzero(buffer, MAX_BUFFER);
        printf("Enter your email message: ");
        fgets(buffer, MAX_BUFFER, stdin);

        send(newsockfd, buffer, strlen(buffer), 0);
        close(newsockfd);
    }

    close(sockfd);
    return 0;
}