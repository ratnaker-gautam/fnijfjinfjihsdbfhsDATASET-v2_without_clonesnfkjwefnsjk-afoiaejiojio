//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: statistical
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>

#define SNAP_LEN 1518

// Structure to hold packet statistics
typedef struct {
    int total_packets;
    int ip_packets;
    int udp_packets;
    int tcp_packets;
} PacketStats;

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    PacketStats *stats = (PacketStats *)args;

    // Increment total packet count
    stats->total_packets++;

    // Parse the Ethernet header (first 14 bytes)
    const struct ip *ip_header = (struct ip *)(packet + 14); // Skip Ethernet header
    if (ip_header->ip_v == 4) { // Check if it's an IP packet
        stats->ip_packets++;

        // Check protocol type for UDP and TCP
        switch (ip_header->ip_p) {
            case IPPROTO_UDP:
                stats->udp_packets++;
                break;
            case IPPROTO_TCP:
                stats->tcp_packets++;
                break;
            default:
                break;
        }
    }
}

void print_statistics(PacketStats stats) {
    printf("Packet Capture Statistics:\n");
    printf("---------------------------\n");
    printf("Total packets captured: %d\n", stats.total_packets);
    printf("Total IP packets: %d\n", stats.ip_packets);
    printf("Total UDP packets: %d\n", stats.udp_packets);
    printf("Total TCP packets: %d\n", stats.tcp_packets);
}

int main(int argc, char *argv[]) {
    char *dev, errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    PacketStats stats = {0};

    // Get the device to capture on
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Couldn't find default device: %s\n", errbuf);
        return 1;
    }

    // Open the device for capturing
    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Couldn't open device %s: %s\n", dev, errbuf);
        return 1;
    }

    printf("Capturing packets on device: %s\n", dev);
    
    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, (u_char *)&stats);

    // Print the statistics after capture
    print_statistics(stats);

    // Close the session
    pcap_close(handle);
    return 0;
}