//Falcon-180B DATASET v1.0 Category: Firewall ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_LINE 1024

int main(int argc, char *argv[]) {
    int sock, newsock;
    struct sockaddr_in server, client;
    int opt = 1;
    int addrlen = sizeof(client);
    char buffer[MAX_LINE];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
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
        memset(buffer, 0, MAX_LINE);
        newsock = accept(sock, (struct sockaddr *)&client, &addrlen);

        if (newsock < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        send(newsock, "Welcome to the firewall!\n", strlen("Welcome to the firewall!\n"), 0);

        while (recv(newsock, buffer, MAX_LINE, 0) > 0) {
            send(newsock, buffer, strlen(buffer), 0);
        }

        close(newsock);
    }

    return 0;
}