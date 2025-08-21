//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <errno.h>

#define MAX 100
#define PORT 8080
#define SA struct sockaddr

int main(int argc, char *argv[]) {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    int opt = 1;
    char buffer[MAX];

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        printf("Socket creation failed\n");
        exit(1);
    }

    setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (SA *)&servaddr, sizeof(servaddr)) < 0) {
        printf("Bind failed\n");
        exit(1);
    }

    if (listen(listenfd, 5) < 0) {
        printf("Listen failed\n");
        exit(1);
    }

    while (1) {
        connfd = accept(listenfd, (SA *)&cliaddr, sizeof(cliaddr));
        if (connfd < 0) {
            printf("Accept failed\n");
            exit(1);
        }

        printf("Connection established with %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        while (1) {
            memset(buffer, 0, sizeof(buffer));
            if (recv(connfd, buffer, MAX, 0) <= 0) {
                printf("Disconnected\n");
                close(connfd);
                break;
            }

            printf("Received: %s\n", buffer);

            if (send(connfd, buffer, strlen(buffer), 0) <= 0) {
                printf("Send failed\n");
                close(connfd);
                break;
            }
        }
    }

    close(listenfd);
    return 0;
}