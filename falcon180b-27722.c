//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    int newsockfd;
    int addrlen;
    struct sockaddr_in serv_addr;
    struct sockaddr_in cli_addr;
    char buffer[BUF_SIZE];
    int max_clients = 3;
    int num_clients = 0;
    int client_sockets[10];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, BACKLOG);
    printf("Server is listening on port %d\n", PORT);

    while (TRUE) {
        addrlen = sizeof(cli_addr);
        if ((newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        if (num_clients >= max_clients) {
            send(newsockfd, "Server is full. Please try later.\n", strlen("Server is full. Please try later.\n"), 0);
            close(newsockfd);
        } else {
            client_sockets[num_clients] = newsockfd;
            num_clients++;
            printf("Connection from %s on socket %d\n", inet_ntoa(cli_addr.sin_addr), newsockfd);
        }
    }

    return 0;
}