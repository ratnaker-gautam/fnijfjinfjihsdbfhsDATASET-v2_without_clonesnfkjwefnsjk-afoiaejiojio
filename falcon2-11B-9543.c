//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>

#define PORT 8080
#define MAXLINE 1024

void error(const char *msg)
{
    perror(msg);
    exit(0);
}

int main(int argc, char *argv[])
{
    int sockfd, new_socket, clilen;
    struct sockaddr_in serv_addr, cli_addr;

    if (argc!= 2) {
        fprintf(stderr, "Usage %s <hostname>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("ERROR opening socket");

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
        error("ERROR on binding");

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);
    new_socket = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (new_socket < 0)
        error("ERROR on accepting");

    printf("Connected by %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    char buffer[MAXLINE];
    while (1) {
        bzero(buffer, MAXLINE);
        clilen = read(new_socket, buffer, MAXLINE);
        if (clilen <= 0)
            break;

        printf("%s\n", buffer);

        send(new_socket, "OK\n", strlen("OK\n"), 0);
    }

    close(new_socket);
    close(sockfd);

    return 0;
}