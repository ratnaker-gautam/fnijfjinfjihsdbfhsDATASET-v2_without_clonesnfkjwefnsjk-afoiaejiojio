//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>

#define MAX 1024
#define PORT 25

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, i, len, n;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;
    char *message;
    FILE *fp;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(0);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    portno = PORT;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    listen(sockfd, 5);

    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
        printf("Error on accept\n");
        exit(0);
    }

    printf("Connection established with %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    while (1) {
        bzero(buffer, MAX);
        n = read(newsockfd, buffer, MAX);
        if (n < 0) {
            printf("Error reading from socket\n");
            exit(0);
        }

        message = malloc(n + 1);
        strcpy(message, buffer);

        fp = fopen("message.txt", "w");
        fprintf(fp, "%s", message);
        fclose(fp);

        printf("Received message: %s\n", message);
        send(newsockfd, message, strlen(message), 0);
    }

    close(newsockfd);
    close(sockfd);
    return 0;
}