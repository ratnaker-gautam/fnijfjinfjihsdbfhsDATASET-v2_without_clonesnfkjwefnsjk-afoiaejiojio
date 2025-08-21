//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT "8080"
#define MAX 1024

void die(const char *s) {
    perror(s);
    exit(1);
}

int main() {
    int sockfd, newsockfd, ret;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    socklen_t len;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == 0) {
        die("socket failed");
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(atoi(PORT));
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    ret = bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (ret == -1) {
        die("bind failed");
    }

    ret = listen(sockfd, 5);
    if (ret == -1) {
        die("listen");
    }

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &len);
        if (newsockfd == -1) {
            die("accept");
        }

        printf("Got a connection from %s\n", inet_ntoa(cli_addr.sin_addr));

        send(newsockfd, "Welcome to the server!", strlen("Welcome to the server!"), 0);
        close(newsockfd);
    }

    return 0;
}