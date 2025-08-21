//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

// Function to print packet information
void print_packet(const u_char *packet, struct pcap_pkthdr header) {
    printf("Packet capture length: %d\n", header.len);
    printf("Packet actual length: %d\n", header.caplen);
    printf("Packet data:\n");

    for (int i = 0; i < header.caplen; i++) {
        printf("%02x ", packet[i]);
        if ((i + 1) % 16 == 0) {
            printf("\n");
        }
    }
    printf("\n\n");
}

// Callback function to capture packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet(packet, *header);
}

int main(int argc, char *argv[]) {
    // Error handling variable
    char errbuf[PCAP_ERRBUF_SIZE];

    // Default device
    char *dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Could not find a device: %s\n", errbuf);
        return EXIT_FAILURE;
    }
    
    printf("Using device: %s\n", dev);

    // Open the device for packet capturing
    pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Start capturing packets
    printf("Starting packet capture...\n");

    // Capture packets in an infinite loop
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the handle
    pcap_close(handle);
    return EXIT_SUCCESS;
}