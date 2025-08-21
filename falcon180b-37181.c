//Falcon-180B DATASET v1.0 Category: Networking ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <fcntl.h>

#define MAX_LINE 1024
#define PORT "12345"

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sock = -1;
    struct addrinfo hints, *servinfo = NULL, *p = NULL;
    char s[INET6_ADDRSTRLEN];
    int rv;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    if ((rv = getaddrinfo("localhost", PORT, &hints, &servinfo))!= 0) {
        error("getaddrinfo");
    }

    for (p = servinfo; p!= NULL; p = p->ai_next) {
        if ((sock = socket(p->ai_family, p->ai_socktype, p->ai_protocol)) == -1) {
            error("socket");
            continue;
        }

        if (connect(sock, p->ai_addr, p->ai_addrlen)!= -1) {
            break;
        }

        close(sock);
        sock = -1;
    }

    if (sock == -1) {
        error("connect");
    }

    char send_buf[MAX_LINE];
    char recv_buf[MAX_LINE];

    while (1) {
        memset(send_buf, 0, MAX_LINE);
        memset(recv_buf, 0, MAX_LINE);

        fgets(send_buf, MAX_LINE, stdin);
        send(sock, send_buf, strlen(send_buf), 0);

        int bytes_received = 0;
        while ((bytes_received = recv(sock, recv_buf, MAX_LINE, 0)) > 0) {
            recv_buf[bytes_received] = '\0';
            printf("%s\n", recv_buf);
        }

        if (bytes_received == 0) {
            break;
        }
    }

    close(sock);
    return 0;
}