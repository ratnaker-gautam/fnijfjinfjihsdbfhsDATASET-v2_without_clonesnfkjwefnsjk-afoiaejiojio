//Code Llama-13B DATASET v1.0 Category: Website Uptime Monitor ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <signal.h>
#include <time.h>

#define MAX_URL_LEN 256
#define MAX_TIMEOUT 10

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <url>\n", argv[0]);
        return 1;
    }

    char *url = argv[1];
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(80);
    addr.sin_addr.s_addr = inet_addr(url);

    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect");
        return 1;
    }

    time_t start = time(NULL);
    char buf[MAX_URL_LEN];
    int n = 0;
    while ((n = read(sock, buf, MAX_URL_LEN)) > 0) {
        printf("Received %d bytes\n", n);
        time_t now = time(NULL);
        if (difftime(now, start) > MAX_TIMEOUT) {
            fprintf(stderr, "Timeout\n");
            break;
        }
    }

    close(sock);
    return 0;
}