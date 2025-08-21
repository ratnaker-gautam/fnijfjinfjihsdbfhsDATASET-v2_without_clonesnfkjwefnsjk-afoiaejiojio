//MISTRAL-7B DATASET v1.0 Category: Chat server ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 5555
#define MAXLINE 80

int main() {
    int sockfd, newsockfd, portno, clilen;
    char buffer[MAXLINE];
    struct sockaddr_in serv_addr, cli_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = PORT;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr));
    listen(sockfd, 5);

    printf("Waiting for incoming connections...\n");

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);

        bzero(buffer, MAXLINE);
        read(newsockfd, buffer, MAXLINE);
        printf("Received message: %s\n", buffer);

        // Mathematical operations
        int num1 = atoi(strtok(buffer, " "));
        int num2 = atoi(strtok(NULL, " "));
        int result = num1 + num2;

        char message[MAXLINE];
        sprintf(message, "Server: %d + %d = %d\n", num1, num2, result);
        write(newsockfd, message, strlen(message));

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}