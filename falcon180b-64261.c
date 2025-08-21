//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: systematic
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_PACKET_SIZE 65535
#define SNAP_LEN 65535
#define TRUE 1
#define FALSE 0

typedef struct {
    u_char *data;
    int len;
} PACKET;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    PACKET *pkt = (PACKET *) args;
    pkt->data = (u_char *) malloc(header->len);
    if (pkt->data == NULL) {
        printf("Error: Failed to allocate memory for packet data.\n");
        exit(1);
    }
    memcpy(pkt->data, packet, header->len);
    pkt->len = header->len;
}

int main(int argc, char **argv) {
    char *dev = NULL;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *pcap = NULL;
    pcap_dumper_t *pcap_dumper = NULL;
    char filename[100];
    int count = 0;
    int i;
    PACKET pkt;

    if (argc!= 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        exit(1);
    }

    dev = argv[1];

    // Open the capture device
    pcap = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (pcap == NULL) {
        printf("Error: %s\n", errbuf);
        exit(1);
    }

    // Create a dump file
    sprintf(filename, "capture_%d.pcap", count++);
    pcap_dumper = pcap_dump_open(pcap, filename);
    if (pcap_dumper == NULL) {
        printf("Error: Failed to create dump file.\n");
        exit(1);
    }

    // Start capturing packets
    pcap_loop(pcap, -1, process_packet, &pkt);

    // Close the capture device and dump file
    pcap_freecode(&pcap_dumper);
    pcap_dump_close(pcap_dumper);
    pcap_close(pcap);

    return 0;
}