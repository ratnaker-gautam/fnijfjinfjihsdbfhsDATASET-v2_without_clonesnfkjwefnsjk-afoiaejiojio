//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <net/ethernet.h>
#include <pcap.h>

void process_packet(const u_char *packet, struct pcap_pkthdr header) {
    struct ether_header *eth_header = (struct ether_header *)packet; // Ethernet header pointer
    struct ip *ip_header = (struct ip *)(packet + sizeof(struct ether_header)); // IP header pointer

    // Print source and destination IP addresses
    printf("Ethernet Frame:\n");
    printf("Source MAC: %s\n", ether_ntoa((struct ether_addr *)eth_header->ether_shost));
    printf("Destination MAC: %s\n", ether_ntoa((struct ether_addr *)eth_header->ether_dhost));
    
    printf("IP Packet:\n");
    printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));

    // Print protocol type
    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            printf("Protocol: TCP\n");
            struct tcphdr *tcp_header = (struct tcphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));
            printf("Source Port: %u\n", ntohs(tcp_header->th_sport));
            printf("Destination Port: %u\n", ntohs(tcp_header->th_dport));
            break;
        case IPPROTO_UDP:
            printf("Protocol: UDP\n");
            struct udphdr *udp_header = (struct udphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));
            printf("Source Port: %u\n", ntohs(udp_header->uh_sport));
            printf("Destination Port: %u\n", ntohs(udp_header->uh_dport));
            break;
        default:
            printf("Protocol: Other (IP Protocol Number: %d)\n", ip_header->ip_p);
            break;
    }

    printf("Packet Length: %d bytes\n", header.len);
    printf("---------------------------------------------\n");
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    process_packet(packet, *header);
}

int main(int argc, char *argv[]) {
    char *dev;                     // Network device
    char errbuf[PCAP_ERRBUF_SIZE]; // Buffer for error messages
    pcap_t *handle;                // Packet capture handle

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <network_device>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    dev = argv[1]; // Network device from command line argument

    // Open the capturing device
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Start the packet capture loop
    printf("Starting packet capture on device: %s...\n", dev);
    pcap_loop(handle, 0, packet_handler, NULL);

    pcap_close(handle); // Close the capture handle
    
    return 0;
}