//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define MAX 100

int main(int argc, char *argv[]) {

    int sockfd, newsockfd, portno, clilen, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    portno = 8080;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);

    while (1) {
        puts("Waiting for connection...");

        sd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);

        if (sd < 0) {
            perror("accept failed");
            exit(1);
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        send(sd, "Welcome to the server!", strlen("Welcome to the server!"), 0);

        while (1) {
            bzero(buffer, MAX);
            fgets(buffer, MAX, stdin);
            send(sd, buffer, strlen(buffer), 0);

            if (strcmp(buffer, "bye") == 0) {
                printf("Connection closed by client\n");
                close(sd);
                break;
            }
        }
    }

    close(sockfd);
    return 0;
}