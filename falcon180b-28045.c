//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <pcap.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define MAX_PACKET_SIZE 65535
#define SNAPLEN 65535
#define TRUE 1
#define FALSE 0

typedef struct packet_stats {
    unsigned int num_packets;
    unsigned int total_size;
    unsigned int min_size;
    unsigned int max_size;
    float avg_size;
} packet_stats_t;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    packet_stats_t *stats = (packet_stats_t *) args;
    stats->num_packets++;
    stats->total_size += header->caplen;

    if (stats->min_size == 0 || header->caplen < stats->min_size) {
        stats->min_size = header->caplen;
    }

    if (stats->max_size == 0 || header->caplen > stats->max_size) {
        stats->max_size = header->caplen;
    }
}

void print_stats(packet_stats_t *stats) {
    float avg_size = (float) stats->total_size / stats->num_packets;
    printf("Total packets: %u\n", stats->num_packets);
    printf("Total size: %u bytes\n", stats->total_size);
    printf("Average size: %.2f bytes\n", avg_size);
    printf("Minimum size: %u bytes\n", stats->min_size);
    printf("Maximum size: %u bytes\n", stats->max_size);
}

int main(int argc, char **argv) {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    packet_stats_t stats = {0};

    if (pcap_lookupnet(dev, &stats.min_size, &stats.max_size, errbuf) == -1) {
        fprintf(stderr, "Error looking up network settings: %s\n", errbuf);
        return 1;
    }

    handle = pcap_open_live(dev, SNAPLEN, 1, 0, errbuf);

    if (handle == NULL) {
        fprintf(stderr, "Error opening capture device: %s\n", errbuf);
        return 1;
    }

    pcap_loop(handle, -1, process_packet, (u_char *) &stats);

    pcap_close(handle);
    print_stats(&stats);

    return 0;
}