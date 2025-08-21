//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    int sock, portno, clilen;
    struct sockaddr_in servaddr, cliaddr;
    char buf[100];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(12345);

    if (bind(sock, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(1);
    }

    listen(sock, 1);

    clilen = sizeof(cliaddr);
    sock = accept(sock, (struct sockaddr *)&cliaddr, &clilen);
    if (sock < 0) {
        perror("accept");
        exit(1);
    }

    while (1) {
        clilen = sizeof(cliaddr);
        sock = accept(sock, (struct sockaddr *)&cliaddr, &clilen);
        if (sock < 0) {
            perror("accept");
            exit(1);
        }

        bzero(buf, 100);
        strcpy(buf, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n");
        send(sock, buf, strlen(buf), 0);

        bzero(buf, 100);
        recv(sock, buf, 100, 0);
        printf("%s", buf);
        bzero(buf, 100);
        strcpy(buf, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n");
        send(sock, buf, strlen(buf), 0);
    }
}