//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netinet/if_ether.h>

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ethhdr *eth = (struct ethhdr *)packet;
    printf("\n=== Incoming Packet ===\n");
    printf("Ethernet Src: %02x:%02x:%02x:%02x:%02x:%02x\n",
           eth->h_source[0], eth->h_source[1], eth->h_source[2],
           eth->h_source[3], eth->h_source[4], eth->h_source[5]);
    printf("Ethernet Dst: %02x:%02x:%02x:%02x:%02x:%02x\n",
           eth->h_dest[0], eth->h_dest[1], eth->h_dest[2],
           eth->h_dest[3], eth->h_dest[4], eth->h_dest[5]);

    // Adjusting based on Ethernet Protocol
    if (ntohs(eth->h_proto) == ETH_P_IP) {
        // IP Packet
        struct iphdr *ip = (struct iphdr *)(packet + sizeof(struct ethhdr));
        struct in_addr src_ip, dst_ip;
        src_ip.s_addr = ip->saddr;
        dst_ip.s_addr = ip->daddr;
        printf("IP Src: %s\n", inet_ntoa(src_ip));
        printf("IP Dst: %s\n", inet_ntoa(dst_ip));
        
        // TCP/UDP Protocols
        if (ip->protocol == IPPROTO_TCP) {
            struct tcphdr *tcp = (struct tcphdr *)(packet + sizeof(struct ethhdr) + sizeof(struct iphdr));
            printf("TCP Src Port: %u\n", ntohs(tcp->source));
            printf("TCP Dst Port: %u\n", ntohs(tcp->dest));
        } else if (ip->protocol == IPPROTO_UDP) {
            struct udphdr *udp = (struct udphdr *)(packet + sizeof(struct ethhdr) + sizeof(struct iphdr));
            printf("UDP Src Port: %u\n", ntohs(udp->source));
            printf("UDP Dst Port: %u\n", ntohs(udp->dest));
        }
    }
    printf("========================\n");
}

void start_packet_monitoring(const char *dev) {
    char errbuf[PCAP_ERRBUF_SIZE];

    pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return;
    }

    printf("Starting packet monitoring on device: %s\n", dev);
    
    pcap_loop(handle, 0, packet_handler, NULL);
    
    pcap_close(handle);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <device>\n", argv[0]);
        return 1;
    }

    start_packet_monitoring(argv[1]);
    return 0;
}