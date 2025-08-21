//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <pcap.h>

#define MAX_PKT_SIZE 65535
#define SNAPLEN 1514
#define TRUE 1
#define FALSE 0

typedef struct {
    u_char *data;
    int len;
} Packet;

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    Packet *pkt = (Packet *) args;
    pkt->len = header->len;
    pkt->data = malloc(header->len);
    if (pkt->data == NULL) {
        fprintf(stderr, "Error: out of memory\n");
        exit(1);
    }
    memcpy(pkt->data, packet, header->len);
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char *dev = "eth0";
    Packet packet;
    pcap_dumper_t *dumper;
    int ret;

    // Open device for capturing packets
    handle = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error: %s\n", errbuf);
        exit(1);
    }

    // Create a pcap dumper to save captured packets to a file
    dumper = pcap_dump_open(handle, "packets.pcap");
    if (dumper == NULL) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set the callback function for processing packets
    packet.data = NULL;
    packet.len = 0;
    ret = pcap_loop(handle, 0, packet_handler, &packet);

    // Close the pcap dumper and device
    pcap_dump_close(dumper);
    pcap_close(handle);

    return 0;
}