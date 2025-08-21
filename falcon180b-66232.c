//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BACKLOG 10

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char **argv) {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;

    if (argc!= 2) {
        fprintf(stderr, "usage: %s <ip-address>\n", argv[0]);
        exit(1);
    }

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        error("socket failed");
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(argv[1]);
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        error("bind failed");
    }

    if (listen(listenfd, BACKLOG) == -1) {
        error("listen");
    }

    while (1) {
        printf("Waiting for connection...\n");
        socklen_t clilen = sizeof(cliaddr);
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &clilen);
        if (connfd == -1) {
            error("accept");
        }

        char buffer[1024];
        int n;

        while ((n = read(connfd, buffer, sizeof(buffer))) > 0) {
            buffer[n] = '\0';
            printf("Received message: %s\n", buffer);
        }

        close(connfd);
    }

    return 0;
}