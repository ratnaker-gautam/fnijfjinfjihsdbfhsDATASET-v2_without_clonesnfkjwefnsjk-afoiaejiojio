//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

#define MAX_PACKETS 1000
#define SNAP_LEN 65535

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    struct tcphdr *tcp_header;
    
    // Increase the count of packets processed
    (*(int *)args)++;
    
    // Parsing the IP header from the packet
    ip_header = (struct ip *)(packet + 14); // 14 bytes for Ethernet header
    
    // Print captured packet information
    printf("Packet #%d\n", *(int *)args);
    printf("Timestamp: %ld.%06ld\n", header->ts.tv_sec, header->ts.tv_usec);
    printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
    
    // Check if it is a TCP packet
    if (ip_header->ip_p == IPPROTO_TCP) {
        tcp_header = (struct tcphdr *)(packet + 14 + ip_header->ip_hl * 4);
        printf("  Protocol: TCP\n");
        printf("  Source Port: %u\n", ntohs(tcp_header->source));
        printf("  Destination Port: %u\n", ntohs(tcp_header->dest));
    } else {
        printf("  Protocol: Not TCP\n");
    }
    printf("----------------------------\n");
}

void initialize_pcap(const char *dev) {
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];
    int packet_count = 0;

    // Open the device for packet capturing
    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Couldn't open device %s: %s\n", dev, errbuf);
        return;
    }

    // Start processing packets
    pcap_loop(handle, MAX_PACKETS, packet_handler, (u_char *)&packet_count);

    // Close the packet capture handler
    pcap_close(handle);
    printf("Captured %d packets.\n", packet_count);
}

int main() {
    char *dev; // Device name to capture packets from
    char errbuf[PCAP_ERRBUF_SIZE];

    // Find a suitable device to capture packets from
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Couldn't find a suitable device: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    printf("Cyberpunk Packet Capture on device: %s\n", dev);
    printf("Listening for packets... Press Ctrl+C to stop.\n");

    // Start the packet capture process
    initialize_pcap(dev);

    return EXIT_SUCCESS;
}