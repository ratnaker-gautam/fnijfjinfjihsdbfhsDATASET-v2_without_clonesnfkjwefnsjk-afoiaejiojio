//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX 65535
#define PORT_NUMBER 80

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int sock;
    struct sockaddr_in server;
    int opt = 1;
    int addrlen = sizeof(server);
    int max = MAX;
    int port = PORT_NUMBER;

    sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (sock == -1)
        error("socket failed");

    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)))
        error("setsockopt");

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(port);

    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0)
        error("bind failed");

    listen(sock, max);

    printf("Port Scanner is running on port %d\n", port);

    while (1) {
        int addrlen = sizeof(server);
        int new_sock = accept(sock, (struct sockaddr *)&server, &addrlen);

        if (new_sock < 0) {
            printf("Connection failed\n");
            continue;
        }

        printf("New connection on port %d\n", ntohs(server.sin_port));
    }

    close(sock);
    return 0;
}