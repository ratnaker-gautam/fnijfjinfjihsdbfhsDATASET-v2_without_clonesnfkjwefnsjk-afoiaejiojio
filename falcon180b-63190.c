//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>

#define BUF_SIZE 1024 // Maximum buffer size to hold packet data

// Function to print packet information
void print_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet Length: %d bytes\n", header->len);
    printf("Packet Data:\n");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

// Function to handle packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet(args, header, packet);
}

int main() {
    // Open the network interface for packet capture
    char *device = "eth0"; // Replace with the name of the network interface
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle = pcap_open_live(device, BUF_SIZE, 1, 0, errbuf);

    if (handle == NULL) {
        printf("Error opening network interface: %s\n", errbuf);
        exit(1);
    }

    // Set the packet filter to capture all packets
    char filter_str[50] = "tcp or udp or icmp"; // Set the filter to capture TCP, UDP and ICMP packets
    struct bpf_program filter;
    if (pcap_compile(handle, &filter, filter_str, 1, 0) == -1) {
        printf("Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Apply the filter
    if (pcap_setfilter(handle, &filter) == -1) {
        printf("Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Start packet capture
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close the network interface
    pcap_close(handle);

    return 0;
}