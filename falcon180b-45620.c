//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX 100

int main(int argc, char *argv[]) {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[MAX];

    listenfd = socket(AF_INET, SOCK_STREAM, 0);

    if (listenfd == -1) {
        printf("Error in socket creation\n");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        printf("Error in binding\n");
        exit(1);
    }

    if (listen(listenfd, 5) < 0) {
        printf("Error in listening\n");
        exit(1);
    }

    while (1) {
        cliaddr.sin_family = AF_INET;
        cliaddr.sin_addr.s_addr = INADDR_ANY;
        cliaddr.sin_port = 0;

        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, sizeof(cliaddr));

        if (connfd < 0) {
            printf("Error in accept\n");
            exit(1);
        }

        printf("Connection established with client\n");

        send(connfd, "Welcome to the server\n", strlen("Welcome to the server\n"), 0);

        while (1) {
            memset(buffer, 0, MAX);

            int bytes_received = recv(connfd, buffer, MAX, 0);

            if (bytes_received <= 0) {
                printf("Client disconnected\n");
                break;
            }

            printf("Message received: %s\n", buffer);

            send(connfd, "Message received\n", strlen("Message received\n"), 0);
        }

        close(connfd);
    }

    return 0;
}