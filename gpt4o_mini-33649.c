//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <string.h>

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14); // IP header usually starts after Ethernet header (14 bytes)
    int ip_header_length = ip_header->ip_hl * 4; // Calculate IP header length
    
    printf("Packet captured:\n");
    printf("   Source IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf("   Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
    printf("   Protocol: ");
    
    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            printf("TCP\n");
            break;
        case IPPROTO_UDP:
            printf("UDP\n");
            break;
        case IPPROTO_ICMP:
            printf("ICMP\n");
            break;
        default:
            printf("Other\n");
    }

    printf("   Packet length: %d bytes\n\n", header->len);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    char *dev = argv[1]; // Network interface
    char errbuf[PCAP_ERRBUF_SIZE]; // Buffer for error messages

    // Open the capture interface
    pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2;
    }

    // Start capturing packets
    printf("Listening on %s...\n", dev);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Clean up
    pcap_close(handle);
    return 0;
}