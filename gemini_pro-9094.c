//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <net/if.h>
#include <net/ethernet.h>
#include <netinet/in.h>
#include <netpacket/packet.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>

#define PROMISCUOUS    1
#define INET_ADDR_LEN  4

struct arp_hdr {
    uint16_t htype;
    uint16_t ptype;
    uint8_t hlen;
    uint8_t plen;
    uint16_t opcode;
    uint8_t sender_mac[6];
    uint8_t sender_ip[4];
    uint8_t target_mac[6];
    uint8_t target_ip[4];
};

struct wifi_hdr {
    uint8_t preamble[8];
    uint8_t frame_ctrl[2];
    uint8_t duration[2];
    uint8_t addr1[6];
    uint8_t addr2[6];
    uint8_t addr3[6];
    uint8_t seq[2];
    uint8_t qos[2];
    uint8_t ht[4];
    uint8_t mf;
    uint8_t more;
    uint8_t cw[2];
    uint8_t crc[4];
};

int sockfd;
int rawsock;
sig_atomic_t running = 1;

void sigint_handler(int signum) {
    running = 0;
}

void set_promisc(int sockfd, int dev_idx, int promisc) {
    struct ifreq ifr;
    strncpy(ifr.ifr_name, "eth0", sizeof(ifr.ifr_name));

    if (ioctl(sockfd, SIOCGIFFLAGS, &ifr) != 0) {
        perror("ioctl(SIOCGIFFLAGS)");
        exit(1);
    }

    if (promisc)
        ifr.ifr_flags |= IFF_PROMISC;
    else
        ifr.ifr_flags &= ~IFF_PROMISC;

    if (ioctl(sockfd, SIOCSIFFLAGS, &ifr) != 0) {
        perror("ioctl(SIOCSIFFLAGS)");
        exit(1);
    }
}

uint8_t* get_mac(const uint8_t* pkt) {
    return pkt + sizeof(struct wifi_hdr) + 4;
}

uint8_t* get_ip(const uint8_t* pkt) {
    return pkt + sizeof(struct wifi_hdr) + 6 + 8 + 2 + 4;
}

int is_arp(const uint8_t* pkt) {
    return pkt[12] == 0x08 && pkt[13] == 0x06;
}

void process_packet(const uint8_t* pkt, int len) {
    if (!is_arp(pkt))
        return;

    struct arp_hdr* arp = (struct arp_hdr*) pkt;
    if (arp->opcode == ntohs(1))
        return;

    uint8_t* mac = get_mac(pkt);
    uint8_t* ip = get_ip(pkt);

    printf("%s %s %s\n", mac, ip, arp->opcode == ntohs(2) ? "reply" : "request");
}

int main() {
    struct sockaddr_ll sll;

    sockfd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (sockfd == -1) {
        perror("socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL))");
        exit(1);
    }

    rawsock = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (rawsock == -1) {
        perror("socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL))");
        exit(1);
    }

    signal(SIGINT, sigint_handler);
    set_promisc(sockfd, 0, PROMISCUOUS);

    memset(&sll, 0, sizeof(sll));
    sll.sll_family = AF_PACKET;
    sll.sll_protocol = htons(ETH_P_ALL);
    sll.sll_ifindex = 0;
    if (bind(rawsock, (struct sockaddr*) &sll, sizeof(sll)) == -1) {
        perror("bind(rawsock, (struct sockaddr*) &sll, sizeof(sll))");
        exit(1);
    }

    while (running) {
        uint8_t buf[65536];
        int len = recvfrom(rawsock, buf, sizeof(buf), 0, NULL, NULL);
        if (len == -1) {
            perror("recvfrom(rawsock, buf, sizeof(buf), 0, NULL, NULL)");
            exit(1);
        }

        process_packet(buf, len);
    }

    close(sockfd);
    close(rawsock);

    return 0;
}