//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define MAX 1024
#define PORT 8080
#define SA struct sockaddr

void die(const char *s) {
    perror(s);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, len;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        die("socket failed");
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (SA *)&serv_addr, sizeof(serv_addr)) < 0) {
        die("bind failed");
    }

    if (listen(sockfd, 3) < 0) {
        die("listen");
    }

    while (1) {
        len = sizeof(cli_addr);
        newsockfd = accept(sockfd, (SA *)&cli_addr, &len);
        if (newsockfd < 0) {
            die("accept");
        }

        send(newsockfd, "Welcome to the server\n", strlen("Welcome to the server\n"), 0);

        while (1) {
            bzero(buffer, MAX);
            recv(newsockfd, buffer, MAX, 0);
            if (strncmp(buffer, "exit", 4) == 0) {
                send(newsockfd, "Goodbye!\n", strlen("Goodbye!\n"), 0);
                break;
            } else {
                send(newsockfd, buffer, strlen(buffer), 0);
            }
        }

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}