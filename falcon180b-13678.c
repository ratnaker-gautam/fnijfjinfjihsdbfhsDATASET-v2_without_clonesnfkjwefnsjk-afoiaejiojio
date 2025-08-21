//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <ctype.h>

// Function to print out the captured packet
void print_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet Length: %d\n", header->len);
    printf("Packet Data: ");
    for (int i = 0; i < header->len; i++) {
        if (isprint(packet[i])) {
            printf("%c", packet[i]);
        } else {
            printf(". ");
        }
    }
    printf("\n");
}

// Function to handle the captured packet
void got_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet(args, header, packet);
}

int main() {
    char *dev = "eth0";
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];
    struct bpf_program filter;

    // Open the device for capturing
    handle = pcap_open_live(dev, 65535, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    // Compile the filter expression
    if (pcap_compile(handle, &filter, "tcp or udp", 0, 0) == -1) {
        fprintf(stderr, "Error compiling filter expression: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set the filter for the device
    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Loop to capture packets
    pcap_loop(handle, -1, got_packet, NULL);

    // Close the device and exit
    pcap_close(handle);
    return 0;
}