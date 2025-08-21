//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <arpa/inet.h>
#include <string.h>

#define SNAP_LEN 1518 // Max number of bytes to capture
#define DHCP_PORT 67   // Port used for DHCP

// Packet statistics structure
typedef struct {
    int total_packets;
    int tcp_packets;
    int udp_packets;
    int icmp_packets;
    int dhcp_packets;
} PacketStats;

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    PacketStats *stats = (PacketStats *)args;
    stats->total_packets++;

    // Ethernet header length
    struct ip *ip_header = (struct ip *)(packet + 14); // Skip Ethernet header
    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            stats->tcp_packets++;
            break;
        case IPPROTO_UDP:
            // Check if the packet is from DHCP
            struct udphdr *udp_header = (struct udphdr *)(packet + 14 + ip_header->ip_hl * 4);
            if (ntohs(udp_header->dest) == DHCP_PORT || ntohs(udp_header->source) == DHCP_PORT) {
                stats->dhcp_packets++;
            }
            stats->udp_packets++;
            break;
        case IPPROTO_ICMP:
            stats->icmp_packets++;
            break;
        default:
            break;
    }
}

void print_stats(PacketStats *stats) {
    printf("\nPacket Statistics:\n");
    printf("Total Packets: %d\n", stats->total_packets);
    printf("TCP Packets: %d\n", stats->tcp_packets);
    printf("UDP Packets: %d\n", stats->udp_packets);
    printf("ICMP Packets: %d\n", stats->icmp_packets);
    printf("DHCP Packets: %d\n", stats->dhcp_packets);
}

int main(int argc, char *argv[]) {
    char *dev;             // Device to capture packets from
    char errbuf[PCAP_ERRBUF_SIZE];
    
    // Packet statistics initialization
    PacketStats stats = {0, 0, 0, 0, 0};

    // Find a device to capture packets from
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Couldn't find default device: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    // Open the device for capturing
    pcap_t *handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Couldn't open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Start the packet capture loop
    printf("Listening on %s... Press Ctrl+C to stop.\n", dev);
    pcap_loop(handle, 0, packet_handler, (u_char *)&stats);

    // Print the statistics when finished
    print_stats(&stats);

    // Cleanup
    pcap_close(handle);
    return EXIT_SUCCESS;
}