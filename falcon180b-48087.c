//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

typedef struct {
    u_char *data;
    size_t size;
} PacketData;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    PacketData *packet_data = (PacketData *) args;
    packet_data->data = (u_char *) malloc(header->caplen);
    memcpy(packet_data->data, packet, header->caplen);
    packet_data->size = header->caplen;
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char *dev;
    char filter_str[50];
    PacketData packet_data;

    // Open the device for capturing
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Error in pcap_lookupdev: %s\n", errbuf);
        exit(1);
    }

    // Create the packet capture handle
    handle = pcap_create(dev, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error in pcap_create: %s\n", errbuf);
        exit(1);
    }

    // Set the filter
    sprintf(filter_str, "tcp");
    if (pcap_compile(handle, &packet_data, filter_str, 1, 0)!= 0) {
        fprintf(stderr, "Error in pcap_compile: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Start the capture
    if (pcap_setfilter(handle, &packet_data)!= 0) {
        fprintf(stderr, "Error in pcap_setfilter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_loop(handle, -1, process_packet, &packet_data)!= 0) {
        fprintf(stderr, "Error in pcap_loop: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pcap_freecode(&packet_data);
    pcap_close(handle);

    return 0;
}