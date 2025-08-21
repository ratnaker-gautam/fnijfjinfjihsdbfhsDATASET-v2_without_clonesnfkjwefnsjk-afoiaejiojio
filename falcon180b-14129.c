//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <errno.h>

#define MAX_PACKET_SIZE 65535
#define SNAPLEN 65535

typedef struct {
    u_char *data;
    size_t size;
} PacketData;

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    PacketData *packet_data = (PacketData *) args;
    packet_data->data = (u_char *) malloc(header->caplen);
    memcpy(packet_data->data, packet, header->caplen);
    packet_data->size = header->caplen;
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char dev[1024];
    struct bpf_program fp;
    int net = 1, mask = 0xffff;
    char filter_exp[] = "tcp or udp";
    int optimize = 1;
    int datalink = -1;
    int snaplen = SNAPLEN;
    int promisc = 1;
    int timeout = 1000;
    int packet_count = 0;
    PacketData packet_data;

    if (pcap_lookupnet(dev, &net, &mask, errbuf) == -1) {
        fprintf(stderr, "Error looking up network: %s\n", errbuf);
        exit(1);
    }

    if ((handle = pcap_open_live(dev, snaplen, promisc, timeout, errbuf)) == NULL) {
        fprintf(stderr, "Error opening live capture: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &fp, filter_exp, 1, datalink) == -1) {
        fprintf(stderr, "Error compiling filter expression: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    while (pcap_dispatch(handle, 1, packet_handler, (u_char *) &packet_data) >= 0) {
        packet_count++;
    }

    pcap_freecode(&fp);
    pcap_close(handle);

    printf("Captured %d packets.\n", packet_count);

    return 0;
}