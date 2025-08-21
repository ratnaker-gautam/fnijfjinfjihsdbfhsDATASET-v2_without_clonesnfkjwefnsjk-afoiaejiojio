//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

int main(int argc, char *argv[]) {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    char buffer[1024];
    int addrlen = sizeof(cli_addr);
    int connfd;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        connfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);
        if (connfd < 0) {
            printf("Error accepting connection\n");
            exit(1);
        }

        send(connfd, "Welcome to the server\n", strlen("Welcome to the server\n"), 0);

        while (1) {
            memset(buffer, 0, sizeof(buffer));
            read(connfd, buffer, sizeof(buffer));

            if (strcmp(buffer, "exit") == 0) {
                send(connfd, "Goodbye\n", strlen("Goodbye\n"), 0);
                close(connfd);
                break;
            }

            send(connfd, buffer, strlen(buffer), 0);
        }
    }

    close(sockfd);
    return 0;
}