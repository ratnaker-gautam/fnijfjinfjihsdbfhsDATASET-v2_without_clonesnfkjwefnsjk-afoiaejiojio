//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <string.h>

#define MAX_PACKETS 1000

typedef struct {
    unsigned int tcp_count;
    unsigned int udp_count;
    unsigned int total_count;
} packet_stats;

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    packet_stats *stats = (packet_stats *)args;
    struct iphdr *ip_header = (struct iphdr *)(packet + 14); // Ethernet header length is 14 bytes

    stats->total_count++;

    switch (ip_header->protocol) {
        case IPPROTO_TCP:
            stats->tcp_count++;
            break;
        case IPPROTO_UDP:
            stats->udp_count++;
            break;
        default:
            break;
    }
}

void print_stats(packet_stats *stats) {
    printf("Packet Statistics:\n");
    printf("Total Packets: %u\n", stats->total_count);
    printf("TCP Packets: %u\n", stats->tcp_count);
    printf("UDP Packets: %u\n", stats->udp_count);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    pcap_t *handle;
    char error_buffer[PCAP_ERRBUF_SIZE];
    packet_stats stats = {0};

    handle = pcap_open_live(argv[1], BUFSIZ, 1, 1000, error_buffer);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", argv[1], error_buffer);
        return EXIT_FAILURE;
    }

    printf("Listening on %s...\n", argv[1]);

    pcap_loop(handle, MAX_PACKETS, packet_handler, (u_char *)&stats);

    printf("Finished capturing packets.\n");
    
    print_stats(&stats);

    pcap_close(handle);
    return EXIT_SUCCESS;
}