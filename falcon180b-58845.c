//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: romantic
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

pcap_t *handle;
char errbuf[PCAP_ERRBUF_SIZE];

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet received: %d bytes\n", header->len);
    printf("Data: ");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    char *dev;
    char filter_str[100];
    pcap_t *pcap;
    char *pcap_filter = NULL;
    bpf_u_int32 netp, maskp;
    char source_ip[20];
    char dest_ip[20];

    // Set default device
    dev = "eth0";

    // Check if device is provided as argument
    if (argc > 1) {
        dev = argv[1];
    }

    // Open device for capturing
    pcap = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (pcap == NULL) {
        fprintf(stderr, "Error: %s\n", errbuf);
        exit(1);
    }

    // Set filter to capture only TCP packets
    sprintf(filter_str, "tcp");
    pcap_compile(pcap, &pcap_filter, filter_str, 0, netp);
    pcap_setfilter(pcap, pcap_filter);

    // Loop to capture packets
    while (pcap_loop(pcap, -1, process_packet, NULL)!= -1) {
        // Do nothing
    }

    // Close device
    pcap_freecode(&pcap_filter);
    pcap_close(pcap);

    return 0;
}