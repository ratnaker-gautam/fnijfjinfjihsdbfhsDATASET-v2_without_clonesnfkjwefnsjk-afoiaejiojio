//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <arpa/inet.h>
#include <string.h>
#include <time.h>

#define MAX_PACKET_COUNT 1000

struct packet_stats {
    int tcp_count;
    int udp_count;
    int total_count;
    long total_size;
};

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14); // Skip Ethernet header
    struct packet_stats *stats = (struct packet_stats *)args;

    // Increment total packet count
    stats->total_count++;
    stats->total_size += header->len;

    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            stats->tcp_count++;
            break;
        case IPPROTO_UDP:
            stats->udp_count++;
            break;
        default:
            break; // Ignore other protocols
    }
}

void print_stats(struct packet_stats *stats, double duration) {
    printf("----- Packet Capture Statistics -----\n");
    printf("Total packets captured: %d\n", stats->total_count);
    printf("Total TCP packets: %d\n", stats->tcp_count);
    printf("Total UDP packets: %d\n", stats->udp_count);
    printf("Total bytes captured: %ld\n", stats->total_size);
    printf("Duration of capture: %.2f seconds\n", duration);
    printf("Average packet size: %.2f bytes\n", stats->total_count ? (double)stats->total_size / stats->total_count : 0);
    printf("-------------------------------------\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    char *dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    
    // Open the network interface for packet capturing
    pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 1;
    }

    struct packet_stats stats = {0, 0, 0, 0};
    time_t start_time = time(NULL);

    // Start the packet capture loop
    pcap_loop(handle, MAX_PACKET_COUNT, packet_handler, (u_char *)&stats);

    // Stop packet capture
    pcap_breakloop(handle);
    time_t end_time = time(NULL);
    double duration = difftime(end_time, start_time);

    // Print the packet statistics
    print_stats(&stats, duration);

    // Cleanup
    pcap_close(handle);
    return 0;
}