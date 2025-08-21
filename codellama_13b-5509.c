//Code Llama-13B DATASET v1.0 Category: Network Ping Test ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_MSG_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s host port\n", argv[0]);
        return 1;
    }

    char *host = argv[1];
    char *port = argv[2];

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    struct addrinfo hints = {0};
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    struct addrinfo *servinfo = NULL;
    if (getaddrinfo(host, port, &hints, &servinfo) != 0) {
        perror("getaddrinfo");
        return 1;
    }

    struct addrinfo *p;
    for (p = servinfo; p != NULL; p = p->ai_next) {
        if (connect(sock, p->ai_addr, p->ai_addrlen) == 0) {
            break;
        }
    }

    if (p == NULL) {
        perror("connect");
        return 1;
    }

    char msg[MAX_MSG_SIZE];
    while (fgets(msg, MAX_MSG_SIZE, stdin) != NULL) {
        if (send(sock, msg, strlen(msg), 0) < 0) {
            perror("send");
            break;
        }
    }

    close(sock);
    freeaddrinfo(servinfo);

    return 0;
}