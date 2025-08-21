//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>

#define MAX_PACKET_SIZE 1024
#define MAX_SNAPLEN 65535

typedef struct {
    u_char *data;
    size_t size;
} packet_t;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    packet_t *pkt = (packet_t *) args;
    pkt->data = (u_char *) malloc(header->caplen);
    pkt->size = header->caplen;
    memcpy(pkt->data, packet, header->caplen);
}

int main(int argc, char **argv) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char *dev = "eth0";
    char *filter = "tcp port 80";
    packet_t pkt;
    pcap_handler callback = process_packet;

    handle = pcap_create(dev, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening %s: %s\n", dev, errbuf);
        exit(1);
    }

    pkt.data = NULL;
    pkt.size = 0;

    if (pcap_setfilter(handle, filter)!= 0) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_loop(handle, -1, callback, &pkt)!= 0) {
        fprintf(stderr, "Error capturing packets: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pcap_freecode(&callback);
    pcap_close(handle);
    return 0;
}