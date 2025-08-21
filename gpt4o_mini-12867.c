//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <string.h>

// Function prototypes
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <network_interface>\n", argv[0]);
        return 1;
    }

    char *dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the network device for packet capture
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Couldn't open device %s: %s\n", dev, errbuf);
        return 2;
    }

    printf("Listening on %s...\n", dev);

    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the capture handle
    pcap_close(handle);
    return 0;
}

// Packet handler callback function
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    char source[INET_ADDRSTRLEN];
    char destination[INET_ADDRSTRLEN];

    // Check if packet is large enough to contain an IP header
    if (header->len < sizeof(struct ip)) {
        fprintf(stderr, "Packet too small to contain IP header\n");
        return;
    }

    // Parse the IP header
    ip_header = (struct ip *)(packet + 14); // Skip the Ethernet header (14 bytes)
    inet_ntop(AF_INET, &(ip_header->ip_src), source, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), destination, INET_ADDRSTRLEN);

    printf("Packet captured:\n");
    printf("   Source IP: %s\n", source);
    printf("   Destination IP: %s\n", destination);
    printf("   Protocol: ");
    
    // Identify the protocol information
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
            printf("Other (Protocol: %d)\n", ip_header->ip_p);
            break;
    }
    
    printf("   Packet Length: %d bytes\n", header->len);
    printf("-----------------------------------\n");
}