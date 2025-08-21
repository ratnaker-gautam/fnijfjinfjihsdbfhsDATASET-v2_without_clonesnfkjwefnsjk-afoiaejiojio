//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: relaxed
#include <stdio.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <string.h>
#include <stdlib.h>

#define SNAP_LEN 1518 // Max bytes to capture (14 + 1500 + 4)
#define PROMISCUOUS 1 // Set promiscuous mode
#define TIMEOUT 1000  // Timeout in milliseconds

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    struct tcphdr *tcp_header;
    
    // Point to the IP header within the packet
    ip_header = (struct ip *)(packet + 14); // Skip Ethernet header
    printf("Captured packet:\n");
    printf("From: %s\n", inet_ntoa(ip_header->ip_src));
    printf("To: %s\n", inet_ntoa(ip_header->ip_dst));

    // Check protocol type
    if (ip_header->ip_p == IPPROTO_TCP) {
        tcp_header = (struct tcphdr *)(packet + 14 + (ip_header->ip_hl * 4));
        printf("TCP Packet - Src Port: %d, Dst Port: %d\n",
               ntohs(tcp_header->source), ntohs(tcp_header->dest));
    } else if (ip_header->ip_p == IPPROTO_UDP) {
        printf("UDP Packet\n");
    } else {
        printf("Other Protocol: %d\n", ip_header->ip_p);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    char *dev; // Device to capture from
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer for pcap
    pcap_t *handle; // Session handle

    // Check for device argument
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    dev = argv[1];

    // Open the device for capturing
    handle = pcap_open_live(dev, SNAP_LEN, PROMISCUOUS, TIMEOUT, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Cannot open device %s: %s\n", dev, errbuf);
        return 2;
    }

    // Start capturing packets
    printf("Listening on %s...\n", dev);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_close(handle);
    return 0;
}