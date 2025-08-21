//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>

#define MAX_PACKET_SIZE 65535
#define SNAPLEN 65535
#define PCAP_ERRBUF_SIZE 256

typedef struct {
    u_char *data;
    int len;
} packet_t;

static void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    packet_t *pkt = (packet_t *) args;

    if (pkt->data == NULL) {
        pkt->data = malloc(header->caplen);
        pkt->len = header->caplen;
    } else {
        pkt->data = realloc(pkt->data, header->caplen);
        pkt->len = header->caplen;
    }

    memcpy(pkt->data, packet, header->caplen);
}

int main(int argc, char *argv[]) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle = NULL;
    const u_char *packet;
    struct pcap_pkthdr header;
    packet_t pkt = { NULL, 0 };

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    handle = pcap_open_live(argv[1], SNAPLEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening interface: %s\n", errbuf);
        return 1;
    }

    pcap_loop(handle, -1, packet_handler, (u_char *) &pkt);

    pcap_close(handle);

    return 0;
}