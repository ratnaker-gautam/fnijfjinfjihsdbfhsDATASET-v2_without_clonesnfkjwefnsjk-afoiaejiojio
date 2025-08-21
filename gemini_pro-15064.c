//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: accurate
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>

/* Ethernet packet header */
struct ethhdr {
    u_char  ether_dhost[6];    /* destination MAC address */
    u_char  ether_shost[6];    /* source MAC address */
    u_short ether_type;         /* IP, ARP, RARP, etc */
};

/* IP packet header */
struct iphdr {
    u_int8_t    ip_vhl;         /* version << 4 | header length >> 2 */
    u_int8_t    ip_tos;         /* type of service */
    u_int16_t   ip_len;         /* total length */
    u_int16_t   ip_id;          /* identification */
    u_int16_t   ip_off;         /* fragment offset field */
    u_int8_t    ip_ttl;         /* time to live */
    u_int8_t    ip_p;           /* protocol */
    u_int16_t   ip_sum;         /* checksum */
    struct in_addr ip_src, ip_dst;  /* source and dest address */
};

/* TCP packet header */
struct tcphdr {
    u_short th_sport;    /* source port */
    u_short th_dport;    /* destination port */
    u_int32_t th_seq;     /* sequence number */
    u_int32_t th_ack;     /* acknowledgement number */
    u_int8_t  th_offx2;   /* data offset, rsvd */
    u_int8_t  th_flags;
    u_int16_t th_win;     /* window */
    u_int16_t th_sum;     /* checksum */
    u_int16_t th_urp;     /* urgent pointer */
};

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ethhdr *eth = (struct ethhdr *)packet;
    struct iphdr *ip = (struct iphdr *)(packet + sizeof(struct ethhdr));
    struct tcphdr *tcp = (struct tcphdr *)(packet + sizeof(struct ethhdr) + sizeof(struct iphdr));

    printf("Packet length: %d\n", header->len);
    printf("Ethernet: source %02x:%02x:%02x:%02x:%02x:%02x, destination %02x:%02x:%02x:%02x:%02x:%02x\n",
        eth->ether_shost[0], eth->ether_shost[1], eth->ether_shost[2], eth->ether_shost[3], eth->ether_shost[4], eth->ether_shost[5],
        eth->ether_dhost[0], eth->ether_dhost[1], eth->ether_dhost[2], eth->ether_dhost[3], eth->ether_dhost[4], eth->ether_dhost[5]);
    printf("IP: %s -> %s\n", inet_ntoa(ip->ip_src), inet_ntoa(ip->ip_dst));
    printf("TCP: %d -> %d\n", ntohs(tcp->th_sport), ntohs(tcp->th_dport));
}

int main() {
    char *dev = pcap_lookupdev(NULL);
    if (dev == NULL) {
        perror("pcap_lookupdev");
        return -1;
    }

    pcap_t *handle = pcap_open_live(dev, 65535, 1, 1000, NULL);
    if (handle == NULL) {
        perror("pcap_open_live");
        return -1;
    }

    pcap_loop(handle, -1, process_packet, NULL);

    pcap_close(handle);
    return 0;
}