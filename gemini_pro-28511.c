//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: recursive
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_PACKET_SIZE 65535

/* Function to capture and print packets */
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    static int count = 1;  // Packet counter

    // Print packet information
    printf("Packet #%d:\n", count++);
    printf("  Timestamp: %u.%06u\n", header->ts.tv_sec, header->ts.tv_usec);
    printf("  Length: %d bytes\n", header->len);
    printf("  Data:\n");

    // Print packet data
    for (int i = 0; i < header->len; i++) {
        printf("    %02X ", packet[i]);
        if ((i + 1) % 16 == 0) {
            printf("\n");
        }
    }
    printf("\n\n");

    // Recursively capture and print packets (up to a maximum of 100 packets)
    if (count < 100) {
        pcap_dispatch(args, 1, packet_handler, NULL);
    }
}

int main(int argc, char **argv) {
    // Check arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Get a packet capture handle
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle = pcap_open_live(argv[1], MAX_PACKET_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening live capture: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    // Start capturing packets
    printf("Capturing packets on %s...\n", argv[1]);
    pcap_dispatch(handle, 0, packet_handler, NULL);

    // Close the capture handle
    pcap_close(handle);

    return EXIT_SUCCESS;
}