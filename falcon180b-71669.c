//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define PORT 21

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    char sendbuffer[BUFFER_SIZE];
    int n;
    int len;
    int sd;
    FILE *fp;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket");
        exit(1);
    }

    portno = PORT;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding socket");
        exit(1);
    }

    listen(sockfd, 5);

    printf("Waiting for connection...\n");

    sd = accept(sockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));
    if (sd < 0) {
        printf("Error accepting connection");
        exit(1);
    }

    printf("Connection established with %s\n", inet_ntoa(cli_addr.sin_addr));

    fp = fopen("file.txt", "r");
    if (fp == NULL) {
        printf("Error opening file");
        exit(1);
    }

    while ((fgets(sendbuffer, BUFFER_SIZE, fp))!= NULL) {
        send(sd, sendbuffer, strlen(sendbuffer), 0);
    }

    fclose(fp);
    close(sd);
    close(sockfd);

    return 0;
}