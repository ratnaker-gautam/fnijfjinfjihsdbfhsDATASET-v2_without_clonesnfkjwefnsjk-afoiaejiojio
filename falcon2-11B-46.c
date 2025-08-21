//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s host\n", argv[0]);
        exit(1);
    }

    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    int addrlen = sizeof(servaddr);

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        perror("socket");
        exit(1);
    }

    memset((char *)&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(listenfd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    for (;;) {
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, (socklen_t*)&addrlen);
        if (connfd < 0) {
            perror("accept");
            exit(1);
        }

        char buffer[1024];
        int bytes_read;

        printf("Connected to %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));
        printf("Enter a message: ");
        fgets(buffer, sizeof(buffer), stdin);

        bytes_read = write(connfd, buffer, strlen(buffer));
        if (bytes_read < 0) {
            perror("write");
            exit(1);
        }

        printf("Message sent to %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        close(connfd);
    }

    return 0;
}