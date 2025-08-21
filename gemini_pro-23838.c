//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <linux/if_ether.h>
#include <net/ethernet.h>
#include <linux/if_packet.h>

#define BUF_SIZE 65536

int main() {
    int sock, n;
    struct sockaddr_ll saddr;
    char buf[BUF_SIZE];
    struct ethhdr *eth;

    sock = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    memset(&saddr, 0, sizeof(saddr));
    saddr.sll_family = AF_PACKET;
    saddr.sll_ifindex = if_nametoindex("eth0");
    saddr.sll_protocol = htons(ETH_P_ALL);

    while (1) {
        n = recvfrom(sock, buf, BUF_SIZE, 0, (struct sockaddr *) &saddr, sizeof(saddr));
        if (n == -1) {
            perror("recvfrom");
            exit(1);
        }

        eth = (struct ethhdr *) buf;
        printf("Received packet from %02x:%02x:%02x:%02x:%02x:%02x\n", eth->h_dest[0], eth->h_dest[1], eth->h_dest[2], eth->h_dest[3], eth->h_dest[4], eth->h_dest[5]);
        printf("Packet type: %04x\n", ntohs(eth->h_proto));
        printf("Packet length: %d\n", n);
        printf("Packet data:\n");
        for (int i = 0; i < n; i++) {
            printf("%02x ", buf[i]);
        }
        printf("\n");
    }

    close(sock);
    return 0;
}