//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BUFF_SIZE 1024
#define PORT 8080
#define MAX 100

struct sockaddr_in server_addr, client_addr;
int sockfd, newsockfd, addrlen;
char buffer[BUFF_SIZE];
int main(int argc, char *argv[])
{
    int opt = 1;
    int listenfd, connfd;
    struct sockaddr_in serv_addr, cli_addr;
    int addrlen = sizeof(cli_addr);

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listenfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        connfd = accept(listenfd, (struct sockaddr *)&cli_addr, &addrlen);
        if (connfd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection with %s\n", inet_ntoa(cli_addr.sin_addr));

        send(connfd, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n", strlen("HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n"), 0);

        close(connfd);
    }

    return 0;
}