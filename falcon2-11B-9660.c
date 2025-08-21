//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_CONN 5

int main() {
    int listenfd, connfd, chars_read;
    struct sockaddr_in address;
    struct sockaddr_in remote;
    int addrlen = sizeof(address);

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        perror("Error opening socket");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(2000);

    bind(listenfd, (struct sockaddr*)&address, sizeof(address));

    listen(listenfd, MAX_CONN);

    while (1) {
        connfd = accept(listenfd, (struct sockaddr*)&remote, &addrlen);
        if (connfd < 0) {
            perror("Error accepting connection");
            exit(EXIT_FAILURE);
        }

        printf("Client connected: %s:%d\n", inet_ntoa(remote.sin_addr), ntohs(remote.sin_port));

        char buffer[256];
        memset(buffer, 0, sizeof(buffer));

        while (1) {
            chars_read = recv(connfd, buffer, sizeof(buffer), 0);
            if (chars_read < 0) {
                perror("Error reading from client");
                exit(EXIT_FAILURE);
            }

            printf("Client message: %s\n", buffer);
            if (strcmp(buffer, "quit") == 0) {
                break;
            }

            send(connfd, buffer, strlen(buffer), 0);
        }

        close(connfd);
    }

    close(listenfd);
    return 0;
}