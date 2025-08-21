//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: immersive
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <arpa/inet.h>

#define MAX_PACKET_SIZE 65535

// Function to print the packet details
void print_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    int i;
    printf("Packet size: %d\n", header->len);
    printf("Packet data:\n");
    for (i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

// Function to handle the captured packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet(args, header, packet);
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_string[100];
    struct bpf_program filter;

    // Open the capture device
    handle = pcap_open_live("eth0", 65535, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error: %s\n", errbuf);
        exit(1);
    }

    // Compile the filter expression
    sprintf(filter_string, "tcp and dst port 80");
    if (pcap_compile(handle, &filter, filter_string, 1, 0)!= 0) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set the filter
    if (pcap_setfilter(handle, &filter)!= 0) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Start the capture loop
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close the capture device
    pcap_close(handle);

    return 0;
}