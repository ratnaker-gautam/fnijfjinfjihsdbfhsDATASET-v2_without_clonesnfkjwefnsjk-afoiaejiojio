//Code Llama-13B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Linus Torvalds
/*
 * C Packet Capturer with pcap library example program
 *
 * This program captures packets from a network interface using the pcap library
 * and prints the captured packets to the console.
 *
 * Usage:
 *   $ ./pcap_capture <interface>
 *
 * Examples:
 *   $ ./pcap_capture eth0
 *   $ ./pcap_capture wlan0
 */

#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PCAP_BUF_SIZE 65535

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    char *interface = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];

    // Open the network interface for capturing
    pcap_t *pcap = pcap_open_live(interface, PCAP_BUF_SIZE, 0, 0, errbuf);
    if (!pcap) {
        printf("Error: %s\n", errbuf);
        return 1;
    }

    // Set the packet capture filter
    struct bpf_program filter;
    char filter_str[] = "tcp and port 80";
    if (pcap_compile(pcap, &filter, filter_str, 1, 0) == -1) {
        printf("Error compiling filter: %s\n", pcap_geterr(pcap));
        return 1;
    }
    if (pcap_setfilter(pcap, &filter) == -1) {
        printf("Error setting filter: %s\n", pcap_geterr(pcap));
        return 1;
    }

    // Capture packets
    int num_packets = 0;
    struct pcap_pkthdr *header;
    const u_char *packet;
    while ((packet = pcap_next(pcap, &header)) != NULL) {
        // Print the captured packet
        printf("Packet #%d: ", ++num_packets);
        print_packet(packet, header->caplen);
    }

    // Clean up
    pcap_close(pcap);

    return 0;
}

void print_packet(const u_char *packet, int len) {
    // Print the packet data
    for (int i = 0; i < len; i++) {
        if (i % 16 == 0) {
            printf("\n");
        }
        printf("%02X ", packet[i]);
    }
    printf("\n");
}