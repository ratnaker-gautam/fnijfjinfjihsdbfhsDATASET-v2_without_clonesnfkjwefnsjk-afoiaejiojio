//Falcon-180B DATASET v1.0 Category: Email Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX 1000
#define PORT 8080
#define SA struct sockaddr

int main(int argc, char *argv[]) {

    FILE *fp;
    char ch;
    int i = 0;
    char input[MAX];

    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error: Unable to open input file\n");
        exit(1);
    }

    while ((ch = fgetc(fp))!= EOF) {
        input[i++] = ch;
    }

    input[i] = '\0';

    fclose(fp);

    int sockfd, newsockfd, portno, clilen, len;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error: Unable to create socket\n");
        exit(1);
    }

    portno = PORT;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (SA *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error: Unable to bind socket\n");
        exit(1);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);

    while (1) {
        newsockfd = accept(sockfd, (SA *)&cli_addr, &clilen);

        if (newsockfd < 0) {
            printf("Error: Unable to accept connection\n");
            exit(1);
        }

        printf("Connection established with client\n");

        send(newsockfd, input, strlen(input), 0);

        close(newsockfd);
    }

    return 0;
}