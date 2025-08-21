//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <errno.h>
#include <time.h>

#define MAX_PACKET_SIZE 65535
#define SNAPLEN 65535
#define PCAP_FILTER "tcp"

typedef struct {
    u_char *data;
    int size;
} packet_t;

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    packet_t *pkt = (packet_t *) args;
    pkt->data = (u_char *) malloc(header->caplen);
    pkt->size = header->caplen;
    memcpy(pkt->data, packet, header->caplen);
}

int main() {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    pcap_dumper_t *dumpfile;
    packet_t pkt;
    int res;

    handle = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device %s: %s\n", dev, errbuf);
        exit(1);
    }

    pkt.data = NULL;
    pkt.size = 0;

    dumpfile = pcap_dump_open(handle, "capture.pcap");
    if (dumpfile == NULL) {
        fprintf(stderr, "Error opening dump file: %s\n", pcap_geterr(handle));
        exit(1);
    }

    res = pcap_loop(handle, -1, packet_handler, (u_char *) &pkt);
    if (res < 0) {
        fprintf(stderr, "Error capturing packets: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pcap_dump_close(dumpfile);
    pcap_close(handle);

    return 0;
}