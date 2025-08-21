//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: expert-level
// Packet Capturing with pcap library

#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>

#define MAX_PACKET_SIZE 65535
#define SNAPLEN 1514

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Received packet with length %d bytes\n", header->len);
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char dev[100] = "eth0"; // Network interface to capture packets from
    char filter_expr[100] = "tcp port 80"; // Filter to capture only HTTP traffic
    struct bpf_program fp;
    int ret = 0;
    int linktype = DLT_EN10MB; // Data link type (Ethernet)

    // Open the network interface
    handle = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    // Set the filter
    if (pcap_compile(handle, &fp, filter_expr, 0, 0) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set the callback function
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Start capturing packets
    ret = pcap_loop(handle, -1, process_packet, NULL);

    // Close the network interface
    pcap_freecode(&fp);
    pcap_close(handle);

    return 0;
}