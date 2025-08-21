//MISTRAL-7B DATASET v1.0 Category: Email Client ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8025
#define MAX_BUFFER 1024
#define SERVER_ADDRESS "127.0.0.1"

int main(void) {
    int sockfd, newsockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_BUFFER];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr));
    listen(sockfd, 5);

    printf("Waiting for incoming connections...\n");

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);

        printf("Connection from %s:%d.\n",
               inet_ntoa(cli_addr.sin_addr),
               ntohs(cli_addr.sin_port));

        read(newsockfd, buffer, MAX_BUFFER);
        printf("Message received: %s\n", buffer);

        bzero(buffer, MAX_BUFFER);

        // Process email here
        char reply[MAX_BUFFER];
        snprintf(reply, MAX_BUFFER, "You have received an email: %s", buffer);

        write(newsockfd, reply, strlen(reply));
        close(newsockfd);
    }

    return 0;
}