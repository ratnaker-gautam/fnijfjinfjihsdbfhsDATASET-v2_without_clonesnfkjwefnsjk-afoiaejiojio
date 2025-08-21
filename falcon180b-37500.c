//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char *host = "8.8.8.8";
    char *port = "80";
    int ret;
    char buf[BUF_SIZE];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(port));
    ret = inet_pton(AF_INET, host, &server_addr.sin_addr);
    if (ret == 0) {
        perror("inet_pton");
        exit(1);
    }

    ret = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret == -1) {
        perror("connect");
        exit(1);
    }

    while (1) {
        memset(buf, 0, BUF_SIZE);
        ret = recv(sock, buf, BUF_SIZE, 0);
        if (ret <= 0) {
            break;
        }
        printf("%s", buf);
    }

    close(sock);
    return 0;
}