//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>

#define MAX_DATA_LEN 1024
#define SNAPLEN 65535
#define TRUE 1
#define FALSE 0

// Function to print a packet's details
void print_packet(u_char *args, const struct pcap_pkthdr* header, const u_char* packet) {
    printf("Packet Length: %d\n", header->len);
    printf("Packet Data: ");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

// Callback function to process each packet
void packet_handler(u_char* args, const struct pcap_pkthdr* header, const u_char* packet) {
    // Print the packet details
    print_packet(args, header, packet);
}

// Main function to start capturing packets
int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t* handle;
    char* dev;
    struct bpf_program filter;

    // Get the default device to capture packets from
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Error: %s\n", errbuf);
        exit(1);
    }

    // Open a capture session
    handle = pcap_open_live(dev, SNAPLEN, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error: %s\n", errbuf);
        exit(1);
    }

    // Compile the filter expression
    if (pcap_compile(handle, &filter, "tcp port 80", 0, 0) == -1) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set the filter for the capture session
    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Loop to capture packets
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close the capture session
    pcap_close(handle);

    return 0;
}