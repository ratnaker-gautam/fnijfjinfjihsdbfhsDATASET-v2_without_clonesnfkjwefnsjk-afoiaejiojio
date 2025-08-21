//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>

#define MAX_PKT_SIZE 65535
#define SNAPLEN 65535

// Function to display packet data in a readable format
void display_packet(u_char *packet, int size) {
    int i = 0;
    while (i < size) {
        printf("%02X ", packet[i]);
        i++;
        if (i % 16 == 0) {
            printf("\n");
        }
    }
}

// Function to process each packet
void packet_handler(u_char *packet, const struct pcap_pkthdr *header, void *userdata) {
    display_packet(packet, header->len);
}

// Main function to start packet capture and processing
int main(int argc, char *argv[]) {
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];
    char filter_str[100];
    struct bpf_program filter;

    if (argc < 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    // Open the network interface for capture
    handle = pcap_open_live(argv[1], SNAPLEN, 1, 1000, errbuf);
    if (handle == NULL) {
        printf("Error opening interface: %s\n", errbuf);
        return 1;
    }

    // Compile the filter expression
    sprintf(filter_str, "tcp and port 80");
    if (pcap_compile(handle, &filter, filter_str, 0, 0) == -1) {
        printf("Error compiling filter: %s\n", pcap_geterr(handle));
        return 1;
    }

    // Set the filter for the capture
    if (pcap_setfilter(handle, &filter) == -1) {
        printf("Error setting filter: %s\n", pcap_geterr(handle));
        return 1;
    }

    // Loop through each packet and process it
    while (pcap_loop(handle, -1, packet_handler, NULL) == 0) {
        // Continue looping
    }

    // Close the capture handle
    pcap_freecode(&filter);
    pcap_close(handle);

    return 0;
}