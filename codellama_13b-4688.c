//Code Llama-13B DATASET v1.0 Category: Network Ping Test ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/time.h>
#include <unistd.h>

#define MAX_PING_SIZE 64
#define MAX_PING_TIMEOUT 5

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <host>\n", argv[0]);
        return 1;
    }

    struct sockaddr_in dest;
    struct timeval tv;
    char buf[MAX_PING_SIZE];
    int s, n, len;

    dest.sin_family = AF_INET;
    dest.sin_port = 0;
    if (inet_aton(argv[1], &dest.sin_addr) == 0) {
        printf("Invalid host: %s\n", argv[1]);
        return 1;
    }

    s = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (s < 0) {
        perror("socket");
        return 1;
    }

    tv.tv_sec = MAX_PING_TIMEOUT;
    tv.tv_usec = 0;
    if (setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0) {
        perror("setsockopt");
        return 1;
    }

    if (connect(s, (struct sockaddr *)&dest, sizeof(dest)) < 0) {
        perror("connect");
        return 1;
    }

    for (int i = 0; i < 3; i++) {
        n = send(s, buf, MAX_PING_SIZE, 0);
        if (n < 0) {
            perror("send");
            return 1;
        }
        len = sizeof(struct sockaddr_in);
        if (recvfrom(s, buf, MAX_PING_SIZE, 0, (struct sockaddr *)&dest, &len) < 0) {
            perror("recvfrom");
            return 1;
        }
        printf("Reply from %s: bytes=%d time=%.3f ms\n", inet_ntoa(dest.sin_addr), n, (float)tv.tv_sec * 1000 + (float)tv.tv_usec / 1000);
    }

    close(s);

    return 0;
}