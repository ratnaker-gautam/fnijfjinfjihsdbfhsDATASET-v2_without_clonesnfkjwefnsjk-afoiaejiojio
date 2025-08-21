//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <errno.h>

#define MAX_PKT_SIZE 65536 // Maximum packet size
#define SNAPLEN 65535 // Snapshot length

// Function to print packet details
void print_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet size: %d bytes\n", header->len);
    printf("Payload: ");
    for (int i = 0; i < header->len; i++) {
        if (isprint(packet[i])) {
            printf("%c", packet[i]);
        } else {
            printf(".");
        }
    }
    printf("\n");
}

// Callback function for packet processing
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet(args, header, packet);
}

int main() {
    // Open the device for capturing packets
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle = pcap_open_live("eth0", SNAPLEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    // Compile and set the filter
    char filter_program[] = "tcp or udp";
    struct bpf_program fp;
    if (pcap_compile(handle, &fp, filter_program, 1, 0) == -1) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Loop to capture and process packets
    pcap_loop(handle, -1, packet_handler, NULL);

    return 0;
}