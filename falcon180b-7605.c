//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_PACKET_SIZE 65536
#define SNAPLEN 65535

typedef struct {
    u_char *data;
    size_t size;
} packet_t;

void got_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    packet_t *pkt = (packet_t *) args;
    pkt->data = (u_char *) malloc(header->caplen);
    pkt->size = header->caplen;
    memcpy(pkt->data, packet, header->caplen);
}

int main() {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program filter;
    char filter_str[] = "tcp or udp";
    int ret = 0;
    packet_t pkt;

    handle = pcap_open_live(dev, SNAPLEN, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error opening device: %s\n", errbuf);
        exit(1);
    }

    pcap_compile(handle, &filter, filter_str, 0, 0);
    pcap_setfilter(handle, &filter);

    pkt.data = NULL;
    pkt.size = 0;

    while ((ret = pcap_loop(handle, -1, got_packet, (u_char *) &pkt)) >= 0) {
        if (pkt.data!= NULL) {
            printf("Packet data: %s\n", pkt.data);
            free(pkt.data);
        }
    }

    pcap_freecode(&filter);
    pcap_close(handle);

    return 0;
}