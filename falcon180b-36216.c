//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

int main(int argc, char *argv[]) {
    int sock, newsock;
    struct sockaddr_in server, client;
    int opt = 1;
    int addrlen = sizeof(client);
    char buffer[1024];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = htonl(INADDR_ANY);
    server.sin_port = htons(12345);

    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        memset(&client, 0, sizeof(client));
        newsock = accept(sock, (struct sockaddr *)&client, (socklen_t*)&addrlen);
        if (newsock < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        send(newsock, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);
        while (1) {
            memset(buffer, 0, sizeof(buffer));
            if (recv(newsock, buffer, sizeof(buffer), 0) <= 0) {
                break;
            }
            send(newsock, buffer, strlen(buffer), 0);
        }
        close(newsock);
    }

    return 0;
}