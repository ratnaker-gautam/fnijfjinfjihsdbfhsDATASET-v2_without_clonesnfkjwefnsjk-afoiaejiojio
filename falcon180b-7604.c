//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>

// Function to print the packet details
void print_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet size: %d\n", header->len);
    printf("Packet data: ");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

// Function to handle the captured packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet(args, header, packet);
}

int main() {
    char *dev = "eth0"; // Device to capture packets from
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle; // Packet capture handle
    struct bpf_program filter; // Filter program

    // Open the device for capturing packets
    handle = pcap_open_live(dev, BUFSIZ, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "%s\n", errbuf);
        exit(1);
    }

    // Compile the filter program
    if (pcap_compile(handle, &filter, "tcp port 80", 0, 0) == -1) {
        fprintf(stderr, "Error compiling filter program: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set the filter program for capturing packets
    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "Error setting filter program: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Loop to capture and process the packets
    while (1) {
        if (pcap_dispatch(handle, 1, packet_handler, NULL) == -1) {
            fprintf(stderr, "Error dispatching packets: %s\n", pcap_geterr(handle));
            exit(1);
        }
    }

    return 0;
}