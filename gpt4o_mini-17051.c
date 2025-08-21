//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netinet/ether.h>
#include <string.h>
#include <errno.h>

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ether_header *eth_header;
    struct ip *ip_header;
    struct tcphdr *tcp_header;
    struct udphdr *udp_header;

    // Ethernet header
    eth_header = (struct ether_header *) packet;

    // IP Header (assumes the payload is at least as long as the ethernet header)
    ip_header = (struct ip *)(packet + sizeof(struct ether_header));
    
    // Determine the protocol and print accordingly
    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            tcp_header = (struct tcphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));
            printf("Captured a TCP packet\n");
            printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
            printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
            printf("Source Port: %d\n", ntohs(tcp_header->source));
            printf("Destination Port: %d\n", ntohs(tcp_header->dest));
            break;
        
        case IPPROTO_UDP:
            udp_header = (struct udphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));
            printf("Captured a UDP packet\n");
            printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
            printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
            printf("Source Port: %d\n", ntohs(udp_header->source));
            printf("Destination Port: %d\n", ntohs(udp_header->dest));
            break;

        default:
            printf("Captured a different type of IP packet (Protocol: %d)\n", ip_header->ip_p);
            printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
            printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
            break;
    }
    
    printf("---------------------------------------------------\n");
}

int main(int argc, char *argv[]) {
    char *dev; // Device to sniff
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle; // Session handle

    // Get the device to sniff
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Error finding device: %s\n", errbuf);
        return EXIT_FAILURE;
    }
    printf("Using device: %s\n", dev);

    // Open the device for packet capture
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    // Start capturing packets with a callback to packet_handler
    printf("Starting packet capture. Press Ctrl+C to stop...\n");
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_close(handle);
    return EXIT_SUCCESS;
}