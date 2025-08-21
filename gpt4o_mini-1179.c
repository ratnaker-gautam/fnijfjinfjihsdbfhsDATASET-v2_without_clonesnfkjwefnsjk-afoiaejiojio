//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netinet/ether.h>

#define BUFFER_SIZE 65536

// Function to process TCP packets
void process_tcp(const struct ip *ip_header, const struct tcphdr *tcp_header) {
    printf("TCP Packet:\n");
    printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
    printf("Source Port: %d\n", ntohs(tcp_header->source));
    printf("Destination Port: %d\n", ntohs(tcp_header->dest));
    printf("Flags: %d\n", tcp_header->fin | tcp_header->syn | tcp_header->rst | tcp_header->psh | tcp_header->ack | tcp_header->urg);
    printf("\n");
}

// Function to process UDP packets
void process_udp(const struct ip *ip_header, const struct udphdr *udp_header) {
    printf("UDP Packet:\n");
    printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
    printf("Source Port: %d\n", ntohs(udp_header->source));
    printf("Destination Port: %d\n", ntohs(udp_header->dest));
    printf("\n");
}

// Packet capturing callback
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    const struct ether_header *eth_header = (struct ether_header *)packet;
    const struct ip *ip_header = (struct ip *)(packet + sizeof(struct ether_header));

    // Only consider IP packets
    if (ntohs(eth_header->ether_type) != ETHERTYPE_IP) {
        return;
    }

    // Determine the protocol and process accordingly
    switch (ip_header->ip_p) {
    case IPPROTO_TCP:
        process_tcp(ip_header, (struct tcphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip)));
        break;
    case IPPROTO_UDP:
        process_udp(ip_header, (struct udphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip)));
        break;
    default:
        printf("Unknown Protocol: %d\n", ip_header->ip_p);
    }
}

// Main function
int main(int argc, char *argv[]) {
    char *dev;                // Device to capture from
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle;          // Packet capture handle

    // Find a suitable device
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Couldn't find default device: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    // Open the device for live capture
    handle = pcap_open_live(dev, BUFFER_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Couldn't open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    printf("Listening on device %s...\n", dev);

    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_close(handle);
    return EXIT_SUCCESS;
}