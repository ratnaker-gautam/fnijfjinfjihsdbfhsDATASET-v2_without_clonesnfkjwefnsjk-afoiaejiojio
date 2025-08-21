//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX 10
#define PORT 8888

int sock;
struct sockaddr_in server;
int opt = 1;
char buffer[1024];

void error_handling(char* message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void scan_network() {
    int i = 0;
    char ip[16];

    while (i < MAX) {
        sprintf(ip, "192.168.1.%d", i);
        if (connect(sock, (struct sockaddr*)&server, sizeof(server)) == 0) {
            printf("%s is up.\n", ip);
        } else if (errno == ECONNREFUSED) {
            printf("%s is down.\n", ip);
        } else {
            error_handling("connect");
        }
        i++;
    }
}

int main() {
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        error_handling("socket");
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (struct sockaddr*)&server, sizeof(server)) == -1) {
        error_handling("bind");
    }

    if (listen(sock, MAX) == -1) {
        error_handling("listen");
    }

    printf("Server is listening on port %d.\n", PORT);

    while (1) {
        int addrlen = sizeof(server);
        int newsock = accept(sock, (struct sockaddr*)&server, &addrlen);

        if (newsock == -1) {
            error_handling("accept");
        }

        close(newsock);
    }

    return 0;
}