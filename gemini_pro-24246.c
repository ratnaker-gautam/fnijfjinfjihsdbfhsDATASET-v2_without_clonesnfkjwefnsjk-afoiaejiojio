//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: peaceful
#include <arpa/inet.h>
#include <linux/if_packet.h>
#include <net/ethernet.h>
#include <netinet/udp.h>
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define DEVICE "eth0"
#define ETHER_TYPE ETH_P_IP

int main(int argc, char *argv[]) {
    char *device = DEVICE;
    struct sockaddr_ll sll;
    int sock_raw;
    int sock_packet;
    char buf[BUFSIZ];
    int len;

    sock_raw = socket(PF_PACKET, SOCK_RAW, htons(ETHER_TYPE));
    if (sock_raw < 0) {
        perror("socket");
        return -1;
    }

    sock_packet = socket(PF_PACKET, SOCK_DGRAM, htons(ETHER_TYPE));
    if (sock_packet < 0) {
        perror("socket");
        return -1;
    }

    memset(&sll, 0, sizeof(sll));
    sll.sll_family = AF_PACKET;
    sll.sll_protocol = htons(ETHER_TYPE);
    sll.sll_ifindex = if_nametoindex(device);
    if (sll.sll_ifindex == 0) {
        perror("if_nametoindex");
        return -1;
    }

    while (1) {
        len = recvfrom(sock_raw, buf, sizeof(buf), 0, (struct sockaddr *)&sll, sizeof(sll));
        if (len < 0) {
            perror("recvfrom");
            continue;
        }

        printf("Received a packet (%d bytes): ", len);

        for (int i = 0; i < len; i++) {
            printf("%02x ", buf[i]);
        }
        printf("\n");
    }

    close(sock_raw);
    close(sock_packet);

    return 0;
}