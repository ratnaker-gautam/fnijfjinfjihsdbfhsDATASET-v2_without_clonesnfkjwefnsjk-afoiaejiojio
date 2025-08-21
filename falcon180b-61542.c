//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <pcap.h>

// Function to print packet data
void print_packet_data(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet Data:\n");
    printf("Packet Length: %d\n", header->len);
    printf("Packet Data:\n");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n\n");
}

// Function to handle packet capture
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet_data(args, header, packet);
}

int main() {
    char *dev = "eth0"; // Network interface to capture packets on
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer for pcap functions
    pcap_t *handle; // Packet capture handle
    struct bpf_program filter; // Packet filter program

    // Open network interface for packet capture
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        printf("Error opening network interface: %s\n", errbuf);
        exit(1);
    }

    // Compile packet filter program
    if (pcap_compile(handle, &filter, "tcp port 80", 1, 0)!= 0) {
        printf("Error compiling packet filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set packet filter program for packet capture
    if (pcap_setfilter(handle, &filter)!= 0) {
        printf("Error setting packet filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Loop to capture and print packets
    while (1) {
        pcap_loop(handle, -1, packet_handler, NULL);
    }

    return 0;
}