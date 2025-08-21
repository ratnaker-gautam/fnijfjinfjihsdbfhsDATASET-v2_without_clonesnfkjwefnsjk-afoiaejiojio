//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <netinet/tcp.h>

#define MAX_PKT_SIZE 1024
#define PORT 5555
#define IP "127.0.0.1"

int main() {
    int sock = -1;
    int opt = 1;
    int ret;
    struct sockaddr_in server_addr;
    char buffer[MAX_PKT_SIZE];

    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        printf("socket creation failed\n");
        exit(1);
    }

    ret = setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    if (ret == -1) {
        printf("setsockopt failed\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, IP, &server_addr.sin_addr);

    while (1) {
        memset(buffer, 0, MAX_PKT_SIZE);
        int len = recvfrom(sock, buffer, MAX_PKT_SIZE, 0, NULL, NULL);
        if (len > 0) {
            printf("Received packet of length %d\n", len);
        }
    }

    close(sock);
    return 0;
}