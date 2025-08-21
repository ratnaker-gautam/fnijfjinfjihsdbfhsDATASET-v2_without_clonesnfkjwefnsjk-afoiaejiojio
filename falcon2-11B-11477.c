//Falcon2-11B DATASET v1.0 Category: Building a IMAP Client ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAXLINE 1024

int main() {
    int sockfd, portno;
    struct sockaddr_in serv_addr;
    char buffer[MAXLINE], line[MAXLINE];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    portno = 993; // IMAP port number

    memset((char *)&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        if ((n = sizeof(struct sockaddr_in)) <= recvfrom(sockfd, buffer, MAXLINE, 0, NULL, NULL)) {
            printf("ERROR receiving from socket\n");
            exit(1);
        }

        if (strcmp(buffer, "LOGIN") == 0) {
            printf("LOGIN\n");
            sprintf(buffer, "LOGIN %s %s\r\n", "user", "password");
            sendto(sockfd, buffer, strlen(buffer), 0, NULL, NULL);
        } else if (strcmp(buffer, "NOOP") == 0) {
            printf("NOOP\n");
            sprintf(buffer, "NOOP\r\n");
            sendto(sockfd, buffer, strlen(buffer), 0, NULL, NULL);
        } else if (strcmp(buffer, "SELECT") == 0) {
            printf("SELECT \"INBOX\"\n");
            sprintf(buffer, "SELECT \"INBOX\"\r\n");
            sendto(sockfd, buffer, strlen(buffer), 0, NULL, NULL);
        } else if (strcmp(buffer, "QUIT") == 0) {
            printf("QUIT\n");
            sprintf(buffer, "QUIT\r\n");
            sendto(sockfd, buffer, strlen(buffer), 0, NULL, NULL);
            close(sockfd);
            exit(0);
        } else {
            printf("UNKNOWN COMMAND %s\n", buffer);
        }
    }

    return 0;
}