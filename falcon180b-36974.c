//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 5

void error(char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int sockfd, new_socket;
    int opt = 1;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    socklen_t clilen;
    int sin_size;
    char *message = "Hello, world!";

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("socket failed");
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt))) {
        error("setsockopt");
    }

    bzero((char *)&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("bind failed");
    }

    if (listen(sockfd, BACKLOG) < 0) {
        error("listen");
    }

    while (1) {
        clilen = sizeof(cli_addr);
        if ((new_socket = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen)) < 0) {
            error("accept");
        }

        printf("Connection from %s\n", inet_ntoa(cli_addr.sin_addr));

        send(new_socket, message, strlen(message), 0);
        close(new_socket);
    }

    return 0;
}