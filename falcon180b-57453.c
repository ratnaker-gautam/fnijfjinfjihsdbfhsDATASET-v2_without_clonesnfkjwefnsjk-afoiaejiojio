//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: minimalist
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to print packet details
void print_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet size: %d\n", header->len);
    printf("Packet data: ");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

// Function to handle captured packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet(args, header, packet);
}

int main(int argc, char *argv[]) {
    char *dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program filter;

    // Open device for capturing
    handle = pcap_open_live(dev, BUFSIZ, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    // Compile filter expression
    if (pcap_compile(handle, &filter, "tcp", 1, 0)!= 0) {
        fprintf(stderr, "Error compiling filter expression\n");
        exit(1);
    }

    // Set filter
    if (pcap_setfilter(handle, &filter)!= 0) {
        fprintf(stderr, "Error setting filter\n");
        exit(1);
    }

    // Loop to capture packets
    pcap_loop(handle, -1, packet_handler, NULL);

    return 0;
}