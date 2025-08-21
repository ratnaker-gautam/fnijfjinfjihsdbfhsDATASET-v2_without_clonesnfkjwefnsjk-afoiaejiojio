//Code Llama-13B DATASET v1.0 Category: Network Packet Monitoring ; Style: portable
/*
 * A portable network packet monitoring example program in C
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <errno.h>

#define BUFSIZ 1514
#define SNAPLEN 1514
#define PROMISC 1
#define TIMEOUT 1000

typedef struct packet_info {
    unsigned int len;
    unsigned int caplen;
    char *data;
} packet_info_t;

int main(int argc, char **argv) {
    char *dev;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *pcap;
    struct pcap_pkthdr hdr;
    const u_char *pkt;
    packet_info_t packet;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    dev = argv[1];

    pcap = pcap_open_live(dev, SNAPLEN, PROMISC, TIMEOUT, errbuf);
    if (!pcap) {
        fprintf(stderr, "pcap_open_live failed: %s\n", errbuf);
        return 1;
    }

    while (1) {
        pkt = pcap_next(pcap, &hdr);
        if (!pkt) {
            fprintf(stderr, "pcap_next failed: %s\n", pcap_geterr(pcap));
            return 1;
        }

        packet.len = hdr.len;
        packet.caplen = hdr.caplen;
        packet.data = (char *)pkt;

        // process the packet
        process_packet(&packet);
    }

    pcap_close(pcap);

    return 0;
}

void process_packet(packet_info_t *packet) {
    // parse the packet and extract relevant information
    // ...

    // print the packet information
    printf("Received packet: len=%u, caplen=%u\n", packet->len, packet->caplen);
    printf("Packet data: %s\n", packet->data);
}