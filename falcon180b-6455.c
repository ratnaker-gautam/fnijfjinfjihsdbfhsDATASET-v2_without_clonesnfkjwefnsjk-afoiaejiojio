//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX_LINE 1024
#define SERVER_PORT "12345"
#define SERVER_ADDR "127.0.0.1"
#define SERVER_NAME "post-apocalyptic-server"

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char **argv) {

    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    char buffer[MAX_LINE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Error opening socket");
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_ADDR);
    serv_addr.sin_port = htons(atoi(SERVER_PORT));

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("Error connecting to server");
    }

    while (1) {
        bzero(buffer, MAX_LINE);
        fgets(buffer, MAX_LINE, stdin);
        send(sockfd, buffer, strlen(buffer), 0);

        bzero(buffer, MAX_LINE);
        recv(sockfd, buffer, MAX_LINE, 0);
        printf("%s", buffer);
    }

    close(sockfd);
    return 0;
}