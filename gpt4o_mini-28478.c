//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: secure
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <string.h>

#define SIZE_ETHERNET 14

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    struct udphdr *udp_header;
    struct tcphdr *tcp_header;

    // Process Ethernet header
    const struct ethernet_header {
        u_char  dest[6]; // destination eth addr
        u_char  source[6]; // source ether addr
        u_short proto; // packet protocol ID
    } *eth;

    eth = (struct ethernet_header*)(packet);
    
    // Get the IP header
    ip_header = (struct ip*)(packet + SIZE_ETHERNET);
    
    // Get the protocol type
    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            tcp_header = (struct tcphdr *)(packet + SIZE_ETHERNET + sizeof(struct ip));
            printf("TCP Packet from %s:%d -> %s:%d\n",
                   inet_ntoa(ip_header->ip_src),
                   ntohs(tcp_header->source),
                   inet_ntoa(ip_header->ip_dst),
                   ntohs(tcp_header->dest));
            break;
        case IPPROTO_UDP:
            udp_header = (struct udphdr *)(packet + SIZE_ETHERNET + sizeof(struct ip));
            printf("UDP Packet from %s:%d -> %s:%d\n",
                   inet_ntoa(ip_header->ip_src),
                   ntohs(udp_header->source),
                   inet_ntoa(ip_header->ip_dst),
                   ntohs(udp_header->dest));
            break;
        default:
            printf("Other Protocol from %s\n", inet_ntoa(ip_header->ip_src));
    }
}

int main(int argc, char *argv[]) {
    char *dev;            // Network device to sniff
    char errbuf[PCAP_ERRBUF_SIZE]; // Buffer for error messages
    pcap_t *handle;      // Packet capture handle

    // Check for proper usage
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    dev = argv[1];

    // Open the device for packet capturing
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2;
    }

    // Start the packet capturing loop
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the packet capture handle
    pcap_close(handle);
    return 0;
}