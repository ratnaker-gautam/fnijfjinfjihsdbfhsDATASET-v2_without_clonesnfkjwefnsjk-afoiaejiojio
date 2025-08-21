//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

typedef struct {
    u_char *data;
    size_t size;
    struct pcap_pkthdr header;
} Packet;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    Packet *pkt = (Packet *)args;
    pkt->header = *header;
    pkt->data = (u_char *)malloc(header->len);
    pkt->size = header->len;
    memcpy(pkt->data, packet, header->len);
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char *dev = "eth0";
    char filter_exp[] = "tcp or udp";
    bpf_u_int32 net, mask;
    int optimize = 1;
    int packet_count = 0;
    Packet packet;

    handle = pcap_open_live(dev, 65535, 0, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &packet.header, filter_exp, 0, net) == -1) {
        fprintf(stderr, "Error: pcap_compile() failed\n");
        exit(1);
    }

    if (pcap_setfilter(handle, &packet.header) == -1) {
        fprintf(stderr, "Error: pcap_setfilter() failed\n");
        exit(1);
    }

    if (pcap_loop(handle, -1, process_packet, (u_char *)&packet) == -1) {
        fprintf(stderr, "Error: pcap_loop() failed\n");
        exit(1);
    }

    pcap_freecode(&packet.header);
    pcap_close(handle);

    return 0;
}