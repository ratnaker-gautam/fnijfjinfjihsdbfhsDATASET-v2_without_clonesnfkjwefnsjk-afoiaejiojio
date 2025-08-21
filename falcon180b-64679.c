//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_LINE 1024

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, portno, clilen, i, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_LINE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    portno = PORT;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sockfd, BACKLOG);

    clilen = sizeof(cli_addr);
    puts("Waiting for connections...");

    while (TRUE) {
        sd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (sd < 0) {
            perror("accept");
            exit(1);
        }
        printf("New connection on socket %d\n", sd);

        if (fork() == 0) {
            close(sockfd);
            dup2(sd, 0);
            dup2(sd, 1);
            dup2(sd, 2);
            if (execlp("sh", "sh", (char *)NULL) < 0) {
                perror("execlp");
            }
            exit(1);
        } else {
            close(sd);
        }
    }

    return 0;
}