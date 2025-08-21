//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#include <errno.h>

#define TRUE 1
#define FALSE 0
#define MAX_PKT_SIZE 1500

struct packet {
    int src_ip;
    int dst_ip;
    int src_port;
    int dst_port;
    int protocol;
    int size;
};

int main() {
    int sock;
    struct sockaddr_in server_addr;
    struct timeval tv;
    int ret;

    sock = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (sock < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(1234);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    ret = bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    tv.tv_sec = 0;
    tv.tv_usec = 500000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (char *)&tv, sizeof(tv));

    while (TRUE) {
        struct packet pkt;
        int len;

        len = recvfrom(sock, (char *)&pkt, sizeof(pkt), 0, NULL, NULL);
        if (len <= 0) {
            printf("Error receiving packet\n");
            exit(1);
        }

        printf("Packet received: \n");
        printf("Src IP: %d\n", pkt.src_ip);
        printf("Dst IP: %d\n", pkt.dst_ip);
        printf("Src Port: %d\n", pkt.src_port);
        printf("Dst Port: %d\n", pkt.dst_port);
        printf("Protocol: %d\n", pkt.protocol);
        printf("Size: %d\n", pkt.size);
    }

    close(sock);
    return 0;
}