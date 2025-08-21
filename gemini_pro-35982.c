//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: Cryptic
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <strings.h>
#include <netinet/in.h>
#include <arpa/inet.h>

struct __attribute__((__packed__)) ether_header {
    uint8_t dst_mac[6];
    uint8_t src_mac[6];
    uint16_t type;
};

struct __attribute__((__packed__)) ip_header {
    uint8_t ver_ihl;
    uint8_t tos;
    uint16_t len;
    uint16_t id;
    uint16_t flags_offset;
    uint8_t ttl;
    uint8_t protocol;
    uint16_t checksum;
    struct in_addr src_ip;
    struct in_addr dst_ip;
};

struct __attribute__((__packed__)) tcp_header {
    uint16_t src_port;
    uint16_t dst_port;
    uint32_t seq_num;
    uint32_t ack_num;
    uint16_t flags;
    uint16_t window_size;
    uint16_t checksum;
    uint16_t urgent_ptr;
};

void print_ether(const uint8_t *buf, size_t size) {
    if (size < 14) {
        fprintf(stderr, "Invalid ethernet header\n");
        return;
    }
    const struct ether_header *ether = (const struct ether_header *)buf;
    fprintf(stderr, "Ether: %02x:%02x:%02x:%02x:%02x:%02x -> %02x:%02x:%02x:%02x:%02x:%02x (type=%04x)\n",
            ether->dst_mac[0], ether->dst_mac[1], ether->dst_mac[2], ether->dst_mac[3], ether->dst_mac[4], ether->dst_mac[5],
            ether->src_mac[0], ether->src_mac[1], ether->src_mac[2], ether->src_mac[3], ether->src_mac[4], ether->src_mac[5],
            ntohs(ether->type));
}

void print_ip(const uint8_t *buf, size_t size) {
    if (size < 20) {
        fprintf(stderr, "Invalid ip header\n");
        return;
    }
    const struct ip_header *ip = (const struct ip_header *)buf;
    fprintf(stderr, "IP: %s -> %s (protocol=%d, len=%d)\n", inet_ntoa(ip->src_ip), inet_ntoa(ip->dst_ip), ip->protocol, ntohs(ip->len));
}

void print_tcp(const uint8_t *buf, size_t size) {
    if (size < 20) {
        fprintf(stderr, "Invalid tcp header\n");
        return;
    }
    const struct tcp_header *tcp = (const struct tcp_header *)buf;
    fprintf(stderr, "TCP: %d -> %d (flags=%04x, seq=%u, ack=%u, win=%u)\n", ntohs(tcp->src_port), ntohs(tcp->dst_port), ntohs(tcp->flags), ntohl(tcp->seq_num), ntohl(tcp->ack_num), ntohs(tcp->window_size));
}

void got_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *buf) {
    fprintf(stderr, "Got packet\n");
    print_ether(buf, header->len);
    buf += 14;
    print_ip(buf, header->len - 14);
    buf += 20;
    print_tcp(buf, header->len - 34);
}

int main() {
    char *dev;
    pcap_t *handle;
    bpf_u_int32 mask;
    bpf_u_int32 net;
    struct bpf_program fp;
    char filter_exp[] = "tcp and port 80";
    dev = pcap_lookupdev(NULL);
    pcap_lookupnet(dev, &net, &mask, NULL);
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, NULL);
    pcap_compile(handle, &fp, filter_exp, 0, net);
    pcap_setfilter(handle, &fp);
    pcap_loop(handle, -1, got_packet, NULL);
    pcap_close(handle);
    return 0;
}