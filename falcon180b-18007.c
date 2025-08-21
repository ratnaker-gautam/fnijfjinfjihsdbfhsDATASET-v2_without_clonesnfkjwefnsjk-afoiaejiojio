//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>

typedef struct {
    u_char *data;
    int len;
} Packet;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    Packet *pkt = (Packet *) args;
    pkt->data = (u_char *) malloc(header->len);
    pkt->len = header->len;
    memcpy(pkt->data, packet, header->len);
}

void print_packet(Packet *pkt) {
    printf("Packet length: %d\n", pkt->len);
    printf("Packet data:\n");
    for (int i = 0; i < pkt->len; i++) {
        printf("%02X ", pkt->data[i]);
    }
    printf("\n");
}

int main() {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    pcap_dumper_t *dumper;
    Packet packet;

    handle = pcap_open_live(dev, 65535, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error: %s\n", errbuf);
        exit(1);
    }

    dumper = pcap_dump_open(handle, "output.pcap");
    if (dumper == NULL) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pcap_loop(handle, -1, process_packet, (u_char *) &packet);

    pcap_dump_close(dumper);
    pcap_close(handle);

    return 0;
}