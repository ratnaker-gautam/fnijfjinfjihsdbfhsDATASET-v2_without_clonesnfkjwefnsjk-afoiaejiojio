//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>

#define MAX_PACKET_SIZE 2048

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14); // Skip Ethernet header (14 bytes)
    struct udphdr *udp_header;
    
    // Check if IP header is present
    if (ip_header->ip_p == IPPROTO_UDP) {
        udp_header = (struct udphdr *)(packet + 14 + (ip_header->ip_hl * 4)); // Calculate UDP header offset
        printf("Captured Packet:\n");
        printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
        printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
        printf("Source Port: %u\n", ntohs(udp_header->source));
        printf("Destination Port: %u\n", ntohs(udp_header->dest));
        printf("Packet Length: %d bytes\n", header->len);
        printf("---------------------------------------------------\n");
    }
}

int main(int argc, char *argv[]) {
    char *dev; // Network device to capture packets
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle; // Handle for pcap session

    // Check command-line arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    dev = argv[1];

    // Open the device for packet capture
    handle = pcap_open_live(dev, MAX_PACKET_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    printf("Starting packet capture on device: %s\n", dev);
    pcap_loop(handle, 0, packet_handler, NULL); // Start capturing packets indefinitely

    // Close the pcap session
    pcap_close(handle);
    return EXIT_SUCCESS;
}