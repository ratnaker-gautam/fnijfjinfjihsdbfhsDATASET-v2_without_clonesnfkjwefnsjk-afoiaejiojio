//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

#define SNAP_LEN 65535 // Length of packets to capture
#define PROMISCUOUS 1   // Enable promiscuous mode
#define TIMEOUT 1000    // Timeout in milliseconds

// Packet handler function
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet captured: Length: %d bytes\n", header->len);
    fprintf(stderr, "Packet data: ");
    for (int i = 0; i < header->len; i++) {
        printf("%02x ", packet[i]);
        if ((i + 1) % 16 == 0) {
            printf("\n");
        }
    }
    printf("\n\n");
}

int main(int argc, char *argv[]) {
    char *dev;             // Device to capture from
    char errbuf[PCAP_ERRBUF_SIZE]; // Buffer for error messages
    pcap_t *handle;       // Packet capture handle

    // Check for correct usage
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    dev = argv[1];

    // Open the capture device
    handle = pcap_open_live(dev, SNAP_LEN, PROMISCUOUS, TIMEOUT, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Start capturing packets
    printf("Starting packet capture on %s...\n", dev);
    if (pcap_loop(handle, 0, packet_handler, NULL) < 0) {
        fprintf(stderr, "Error capturing packets: %s\n", pcap_geterr(handle));
        pcap_close(handle);
        return EXIT_FAILURE;
    }

    // Cleanup
    pcap_close(handle);
    printf("Capture finished. Resources cleaned up.\n");
    return EXIT_SUCCESS;
}