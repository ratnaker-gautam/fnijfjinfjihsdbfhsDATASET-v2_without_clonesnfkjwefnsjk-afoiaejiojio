//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_PACKET_SIZE 1024
#define SNAPLEN 1024
#define TRUE 1
#define FALSE 0

typedef struct {
    u_char *data;
    int len;
} Packet;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    Packet pkt;
    pkt.data = (u_char *)packet;
    pkt.len = header->len;

    // Do something with the packet
    printf("Packet received with length %d\n", pkt.len);
}

int main(int argc, char *argv[]) {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    pcap_dumper_t *dumper;
    char filename[50];

    if (argc!= 3) {
        fprintf(stderr, "Usage: %s <interface> <file>\n", argv[0]);
        exit(1);
    }

    dev = argv[1];
    sprintf(filename, "packets_%s.pcap", dev);

    handle = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening interface: %s\n", errbuf);
        exit(1);
    }

    dumper = pcap_dump_open(handle, filename);
    if (dumper == NULL) {
        fprintf(stderr, "Error opening dump file: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pcap_loop(handle, -1, process_packet, NULL);

    pcap_dump_close(dumper);
    pcap_close(handle);

    return 0;
}