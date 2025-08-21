//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(void) {
    int sock;
    struct sockaddr_in addr;
    char buf[1024];
    char *host;
    int port;

    host = "127.0.0.1";
    port = 80;

    sock = socket(PF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(host);
    addr.sin_port = htons(port);

    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect");
        exit(1);
    }

    memset(buf, 0, sizeof(buf));
    sprintf(buf, "GET / HTTP/1.1\r\nHost: %s\r\n\r\n", host);

    if (write(sock, buf, strlen(buf)) < 0) {
        perror("write");
        exit(1);
    }

    memset(buf, 0, sizeof(buf));
    if (read(sock, buf, sizeof(buf)) < 0) {
        perror("read");
        exit(1);
    }

    printf("%s\n", buf);

    close(sock);

    return 0;
}