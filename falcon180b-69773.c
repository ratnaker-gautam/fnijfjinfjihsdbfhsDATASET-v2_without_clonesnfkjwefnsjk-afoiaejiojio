//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>

#define SNAPLEN 65535
#define DATALEN 65535

// Function to print a packet's details
void print_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet Length: %d\n", header->len);
    printf("Packet Data:\n");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
        if ((i + 1) % 16 == 0)
            printf("\n");
    }
}

// Function to handle packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet(args, header, packet);
}

// Main function
int main() {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program filter;

    // Open device for capturing
    handle = pcap_open_live(dev, SNAPLEN, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error opening device: %s\n", errbuf);
        exit(1);
    }

    // Compile and set filter
    if (pcap_compile(handle, &filter, "tcp", 0, PCAP_NETMASK_UNKNOWN)!= 0) {
        printf("Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }
    if (pcap_setfilter(handle, &filter)!= 0) {
        printf("Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Start capturing packets
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close device
    pcap_close(handle);

    return 0;
}