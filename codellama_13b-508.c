//Code Llama-13B DATASET v1.0 Category: Network Ping Test ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PING_SIZE 32
#define PING_DEST "8.8.8.8"

int main(int argc, char *argv[]) {
    int sock;
    char buffer[PING_SIZE];
    struct sockaddr_in addr;
    struct timeval tv;
    int seq = 0;
    int i;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <destination>\n", argv[0]);
        return 1;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(80);
    addr.sin_addr.s_addr = inet_addr(argv[1]);

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        return 1;
    }

    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    while (1) {
        if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
            perror("connect");
            return 1;
        }

        for (i = 0; i < PING_SIZE; i++) {
            buffer[i] = 'A' + (i % 26);
        }

        if (send(sock, buffer, PING_SIZE, 0) < 0) {
            perror("send");
            return 1;
        }

        printf("Ping %s: %d bytes sent\n", argv[1], PING_SIZE);

        if (recv(sock, buffer, PING_SIZE, 0) < 0) {
            perror("recv");
            return 1;
        }

        printf("Pong %s: %d bytes received\n", argv[1], PING_SIZE);

        close(sock);

        sleep(1);
    }

    return 0;
}