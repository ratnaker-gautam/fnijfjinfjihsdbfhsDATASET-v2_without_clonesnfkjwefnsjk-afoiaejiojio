//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int port = 80;

void handler(int signum) {
    printf("Signal handler called with signal %d\n", signum);
    exit(1);
}

int main(int argc, char *argv[]) {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = handler;
    sigaction(SIGTERM, &sa, NULL);
    sigaction(SIGINT, &sa, NULL);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(sock, 1) == -1) {
        perror("listen");
        exit(1);
    }

    char buf[1024];
    socklen_t len = sizeof(buf);

    while (1) {
        int client = accept(sock, (struct sockaddr*)&addr, &len);
        if (client == -1) {
            perror("accept");
            exit(1);
        }

        send(client, "HTTP/1.1 403 Forbidden\r\n", 27, 0);
        close(client);
    }

    return 0;
}