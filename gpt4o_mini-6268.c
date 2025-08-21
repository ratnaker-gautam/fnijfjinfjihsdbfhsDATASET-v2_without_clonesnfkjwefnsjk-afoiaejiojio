//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pcap.h>

// Define a structure to hold packet data
typedef struct {
    struct pcap_pkthdr header; // Metadata
    const u_char *data;        // Actual packet data
} Packet;

// Callback function to process each packet
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    Packet *pkt = (Packet *)args;
    pkt->header = *header;
    pkt->data = packet;

    printf("Received packet at: %s", ctime((const time_t *)&header->ts.tv_sec));
    printf("Packet length: %d bytes\n", header->len);
    printf("Protocol: %d\n", packet[23]); // Access IP protocol field for a rough estimation

    // Print first 16 bytes of the packet
    printf("Packet Data:\n");
    for (int i = 0; i < 16 && i < header->len; i++) {
        printf("%02x ", packet[i]);
    }
    printf("\n----------------------------------------\n");
}

int main(int argc, char *argv[]) {
    char *dev;                   // Device name
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle;             // Handle for the packet capture
    int packet_limit = 10;      // Number of packets to capture

    // Check for proper command-line argument usage
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    dev = argv[1]; // Set device name from the command line

    // Open the device for packet capture
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Print device information
    printf("Listening on device: %s\n", dev);
    printf("Press Ctrl+C to exit...\n");

    // Capture packets in a loop
    Packet pkt;
    pcap_loop(handle, packet_limit, packet_handler, (u_char *)&pkt); // Capture up to packet_limit packets

    // Cleanup
    pcap_close(handle);
    printf("Capture finished.\n");
    return EXIT_SUCCESS;
}