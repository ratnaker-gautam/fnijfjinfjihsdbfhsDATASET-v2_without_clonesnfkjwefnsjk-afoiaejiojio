//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <errno.h>

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in seraddr, cliaddr;
    socklen_t clilen;
    char buffer[1024];
    int len;
    int opt = 1;
    char *ip = "127.0.0.1";
    int max_clients = 5;
    int master_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (master_socket == -1) {
        perror("socket failed");
        exit(1);
    }

    if (setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(1);
    }

    seraddr.sin_family = AF_INET;
    seraddr.sin_addr.s_addr = htonl(INADDR_ANY);
    seraddr.sin_port = htons(8080);

    if (bind(master_socket, (struct sockaddr *)&seraddr, sizeof(seraddr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(master_socket, max_clients);

    while (1) {
        clilen = sizeof(cliaddr);
        newsockfd = accept(master_socket, (struct sockaddr *)&cliaddr, &clilen);

        if (newsockfd < 0) {
            perror("accept");
            exit(1);
        }

        printf("New connection from %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        send(newsockfd, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        close(newsockfd);
    }

    return 0;
}