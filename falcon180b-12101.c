//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_LINE 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_LINE];
    int n;

    printf("POP3 Client\n");

    portno = 110;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("socket failed");
        exit(0);
    }

    printf("socket created");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("connect failed");
        exit(0);
    }

    printf("connected\n");

    while (1) {
        bzero(buffer, MAX_LINE);
        n = read(sockfd, buffer, MAX_LINE);
        printf("Received: %s", buffer);
        if (n < 0) {
            printf("Connection closed by server");
            exit(0);
        }
    }

    close(sockfd);

    return 0;
}