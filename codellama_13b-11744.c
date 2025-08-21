//Code Llama-13B DATASET v1.0 Category: Network Ping Test ; Style: genius
/*
 * Ping Test Program
 * By: [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PING_SIZE 64
#define PING_INTERVAL 500

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <host>\n", argv[0]);
        return 1;
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(80);

    if (inet_pton(AF_INET, argv[1], &addr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid IP address: %s\n", argv[1]);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_ICMP);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    int i = 0;
    while (1) {
        char buf[PING_SIZE];
        memset(buf, 0, PING_SIZE);
        sprintf(buf, "Ping %d", i);
        sendto(sock, buf, strlen(buf), 0, (struct sockaddr *)&addr, sizeof(addr));
        printf("Sent: %s\n", buf);
        sleep(PING_INTERVAL);
        i++;
    }

    return 0;
}