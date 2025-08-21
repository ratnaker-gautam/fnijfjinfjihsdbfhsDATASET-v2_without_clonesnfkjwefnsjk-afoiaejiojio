//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: shape shifting
#include <stdio.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <string.h>
#include <stdlib.h>

#define SIZE_ETHERNET 14

typedef struct {
    u_char *data;
    struct pcap_pkthdr header;
} packet_buffer_t;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    struct udphdr *udp_header;
    struct tcphdr *tcp_header;
    const struct ether_header *eth_header;

    int size_ip, size_tcp, size_udp;
    eth_header = (struct ether_header *)packet;

    // Shift into IP header
    ip_header = (struct ip *)(packet + SIZE_ETHERNET);
    size_ip = ip_header->ip_hl * 4;

    // Check protocol type
    if (ip_header->ip_p == IPPROTO_TCP) {
        tcp_header = (struct tcphdr *)(packet + SIZE_ETHERNET + size_ip);
        size_tcp = tcp_header->doff * 4;

        printf("TCP Packet: Src IP %s, Src Port %d, Dst IP %s, Dst Port %d\n",
               inet_ntoa(ip_header->ip_src), ntohs(tcp_header->source),
               inet_ntoa(ip_header->ip_dst), ntohs(tcp_header->dest));
    } else if (ip_header->ip_p == IPPROTO_UDP) {
        udp_header = (struct udphdr *)(packet + SIZE_ETHERNET + size_ip);
        size_udp = sizeof(struct udphdr);

        printf("UDP Packet: Src IP %s, Src Port %d, Dst IP %s, Dst Port %d\n",
               inet_ntoa(ip_header->ip_src), ntohs(udp_header->source),
               inet_ntoa(ip_header->ip_dst), ntohs(udp_header->dest));
    } else {
        printf("Other Packet: Src IP %s, Protocol %d\n", 
               inet_ntoa(ip_header->ip_src), ip_header->ip_p);
    }
}

void start_monitoring(char *dev) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Couldn't open device %s: %s\n", dev, errbuf);
        return;
    }

    pcap_loop(handle, 0, process_packet, NULL);
    pcap_close(handle);
}

int main(int argc, char *argv[]) {
    char *dev = NULL;
    char errbuf[PCAP_ERRBUF_SIZE];

    if (argc == 2) {
        dev = argv[1];
    } else {
        dev = pcap_lookupdev(errbuf);
        if (dev == NULL) {
            fprintf(stderr, "Couldn't find a device: %s\n", errbuf);
            return 1;
        }
    }

    printf("Using device: %s\n", dev);
    start_monitoring(dev);

    return 0;
}