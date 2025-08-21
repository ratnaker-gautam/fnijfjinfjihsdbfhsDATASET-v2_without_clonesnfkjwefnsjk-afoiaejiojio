//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <string.h>

#define MAX_PACKETS 100

// Structure to hold packet statistics
typedef struct {
    int total_count;
    int tcp_count;
    int udp_count;
    int icmp_count;
    int total_size;
} PacketStats;

// Function to calculate packet statistics
void print_packet_stats(PacketStats *stats) {
    printf("\n--- Packet Capture Statistics ---\n");
    printf("Total Packets: %d\n", stats->total_count);
    printf("TCP Packets: %d\n", stats->tcp_count);
    printf("UDP Packets: %d\n", stats->udp_count);
    printf("ICMP Packets: %d\n", stats->icmp_count);
    printf("Total Size of Packets: %d bytes\n", stats->total_size);
    printf("-----------------------------------\n");
}

// Callback function to handle captured packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    PacketStats *stats = (PacketStats *)args;
    stats->total_count++;
    stats->total_size += header->len;

    // Determine the protocol type
    struct ip *ip_header = (struct ip *)(packet + 14); // Ethernet header is 14 bytes
    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            stats->tcp_count++;
            break;
        case IPPROTO_UDP:
            stats->udp_count++;
            break;
        case IPPROTO_ICMP:
            stats->icmp_count++;
            break;
        default:
            break;
    }

    // Print a log of the captured packet
    printf("Captured a packet: Length = %d bytes\n", header->len);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *device = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the device for capturing
    handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        return EXIT_FAILURE;
    }

    // Initialize packet statistics
    PacketStats stats = {0, 0, 0, 0, 0};

    // Start capturing packets
    pcap_loop(handle, MAX_PACKETS, packet_handler, (u_char *)&stats);

    // After capturing, print out the statistics
    print_packet_stats(&stats);

    // Close the pcap handle
    pcap_close(handle);
    return EXIT_SUCCESS;
}