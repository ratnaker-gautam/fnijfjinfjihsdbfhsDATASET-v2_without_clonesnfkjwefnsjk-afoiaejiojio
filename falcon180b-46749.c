//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define SNAPLEN 65535
#define TRUE 1
#define FALSE 0

typedef struct {
    u_char *data;
    int len;
} Packet;

void handle_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    Packet *pkt = (Packet *)args;
    pkt->data = (u_char *)malloc(header->caplen);
    if (pkt->data == NULL) {
        printf("Error allocating memory for packet data\n");
        return;
    }
    pkt->len = header->caplen;
    memcpy(pkt->data, packet, header->caplen);
}

int main() {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    Packet packet;
    char filter_exp[] = "tcp port 80";

    handle = pcap_open_live(dev, SNAPLEN, 1, 100, errbuf);
    if (handle == NULL) {
        printf("Error opening network interface: %s\n", errbuf);
        return 1;
    }

    if (pcap_compile(handle, &packet, filter_exp, 0, 0)!= 0) {
        printf("Error compiling filter expression: %s\n", pcap_geterr(handle));
        return 1;
    }

    if (pcap_setfilter(handle, &packet)!= 0) {
        printf("Error setting filter: %s\n", pcap_geterr(handle));
        return 1;
    }

    pcap_loop(handle, -1, handle_packet, (u_char *)&packet);

    pcap_freecode(&packet);
    pcap_close(handle);

    return 0;
}