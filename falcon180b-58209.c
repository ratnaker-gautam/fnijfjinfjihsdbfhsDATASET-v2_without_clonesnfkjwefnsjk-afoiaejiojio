//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define TRUE 1
#define FALSE 0
#define MAX_SIZE 1024
#define PORT 8080

typedef struct {
    char ip[INET_ADDRSTRLEN];
    int port;
    int protocol;
    int tos;
    int ttl;
    int id;
    int flags;
    int offset;
    int tcp_flags;
} packet_t;

void print_packet(packet_t* pkt) {
    printf("IP: %s\n", pkt->ip);
    printf("Port: %d\n", pkt->port);
    printf("Protocol: %d\n", pkt->protocol);
    printf("TOS: %d\n", pkt->tos);
    printf("TTL: %d\n", pkt->ttl);
    printf("ID: %d\n", pkt->id);
    printf("Flags: %d\n", pkt->flags);
    printf("Offset: %d\n", pkt->offset);
    printf("TCP Flags: %d\n", pkt->tcp_flags);
}

int main() {
    int sock = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    char buffer[MAX_SIZE];
    while(TRUE) {
        int bytes_received = recvfrom(sock, buffer, MAX_SIZE, 0, NULL, NULL);
        if (bytes_received <= 0) {
            printf("Error receiving packet\n");
            exit(1);
        }

        packet_t* pkt = (packet_t*)buffer;
        print_packet(pkt);
    }

    close(sock);
    return 0;
}