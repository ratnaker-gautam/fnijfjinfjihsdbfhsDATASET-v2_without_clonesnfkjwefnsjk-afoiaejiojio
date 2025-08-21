//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <time.h>

#define SNAPLEN 65535
#define PCAP_ERRBUF_SIZE 256

struct packet_stats {
    int num_packets;
    int num_bytes;
};

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct packet_stats *stats = (struct packet_stats *) args;

    stats->num_packets++;
    stats->num_bytes += header->len;
}

int main(int argc, char *argv[]) {
    char errbuf[PCAP_ERRBUF_SIZE];
    char *dev = "eth0"; // Network interface to capture packets on
    pcap_t *handle;
    struct bpf_program fp;
    struct packet_stats stats = { 0 };

    handle = pcap_open_live(dev, SNAPLEN, 0, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening capture device: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &fp, "tcp", 0, PCAP_NETMASK_UNKNOWN)!= 0) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &fp)!= 0) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    while (pcap_dispatch(handle, -1, process_packet, &stats) >= 0) {
        // Process each packet
    }

    pcap_close(handle);
    return 0;
}