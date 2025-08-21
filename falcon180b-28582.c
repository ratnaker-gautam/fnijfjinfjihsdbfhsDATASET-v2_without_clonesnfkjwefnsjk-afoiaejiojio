//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Alan Turing
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_PACKET_SIZE 65535
#define SNAPLEN 65535
#define TRUE 1
#define FALSE 0

typedef struct {
    u_char *data;
    int size;
} Packet;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    Packet *pkt = (Packet *) args;
    memcpy(pkt->data, packet, header->caplen);
    pkt->size = header->caplen;
}

int main(int argc, char **argv) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char *dev;
    struct bpf_program fp;
    int optimize = 0;
    int net = 1;
    int linktype = DLT_EN10MB;
    int snaplen = SNAPLEN;
    int promisc = 0;
    int to_ms = 1000;
    int timeout = 0;
    Packet packet;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <dev>\n", argv[0]);
        exit(1);
    }

    dev = argv[1];

    handle = pcap_open_live(dev, snaplen, promisc, to_ms, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device %s: %s\n", dev, errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &fp, "ip", optimize, net) == -1) {
        fprintf(stderr, "Error compiling filter\n");
        exit(1);
    }

    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Error setting filter\n");
        exit(1);
    }

    packet.data = malloc(MAX_PACKET_SIZE);
    packet.size = 0;

    pcap_loop(handle, -1, process_packet, (u_char *) &packet);

    pcap_close(handle);
    free(packet.data);
    exit(0);
}