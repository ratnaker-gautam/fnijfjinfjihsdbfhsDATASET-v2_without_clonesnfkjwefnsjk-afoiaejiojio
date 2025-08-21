//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>

typedef struct {
    u_char *data;
    size_t len;
} Packet;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    Packet *pkt = (Packet *)args;
    pkt->data = (u_char *)malloc(header->len);
    pkt->len = header->len;
    memcpy(pkt->data, packet, header->len);
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_str[] = "tcp port 80";
    struct bpf_program fp;
    Packet packet;

    handle = pcap_open_live("eth0", 65535, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error in pcap_open_live: %s\n", errbuf);
        return 1;
    }

    if (pcap_compile(handle, &fp, filter_str, 0, 0) == -1) {
        printf("Error in pcap_compile: %s\n", pcap_geterr(handle));
        return 1;
    }

    if (pcap_setfilter(handle, &fp) == -1) {
        printf("Error in pcap_setfilter: %s\n", pcap_geterr(handle));
        return 1;
    }

    packet.data = NULL;
    packet.len = 0;

    while (pcap_loop(handle, -1, process_packet, (u_char *)&packet) >= 0) {
        printf("Received packet with length %d\n", packet.len);
        free(packet.data);
        packet.data = NULL;
        packet.len = 0;
    }

    pcap_freecode(&fp);
    pcap_close(handle);

    return 0;
}