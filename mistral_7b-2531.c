//MISTRAL-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pcap.h>

#define PKT_SIZE 1514
#define SNAP_LEN PKT_SIZE
#define TIME_INTERVAL 10000000 // 10 seconds
#define MAX_PKTS 1000

// Struct for storing packet statistics
typedef struct {
    int total_pkts;
    int total_bytes;
    int total_lost;
} stats;

stats packet_stats;
pcap_t *handle;

void print_stats(void) {
    float avg_size, throughput;

    if (packet_stats.total_pkts == 0) {
        printf("No packets captured yet.\n");
        return;
    }

    avg_size = (float) packet_stats.total_bytes / packet_stats.total_pkts;
    throughput = ((float) packet_stats.total_bytes * 8) / (TIME_INTERVAL * 1000);

    printf("\nPacket Statistics:\n");
    printf("--------------------\n");
    printf("Total Packets: %d\n", packet_stats.total_pkts);
    printf("Total Bytes: %d\n", packet_stats.total_bytes);
    printf("Average Packet Size: %.2f bytes\n", avg_size);
    printf("Packet Loss Rate: %.2f%%\n", (float) packet_stats.total_lost / packet_stats.total_pkts * 100);
    printf("Throughput: %.2f Mbps\n", throughput / 1024 / 1024);
    printf("\n");

    memset(&packet_stats, 0, sizeof(stats));
}

int packet_handler(uint8_t *packet, const struct pcap_pkthdr *header, int data_len) {
    if (header->len < 0) {
        packet_stats.total_lost++;
        return 0;
    }

    packet_stats.total_pkts++;
    packet_stats.total_bytes += header->len;

    return 0;
}

int main(int argc, char **argv) {
    char errbuf[PCAP_ERRBUF_SIZE];
    char *interface;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    interface = argv[1];

    handle = pcap_open_live(interface, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening interface %s: %s\n", interface, errbuf);
        return 1;
    }

    pcap_loop(handle, -1, packet_handler, NULL);

    print_stats();

    pcap_close(handle);

    return 0;
}