//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>

// Define maximum packet length
#define MAX_PACKET_SIZE 65536

// Function to handle captured packets
void packet_handler(unsigned char *args, const struct pcap_pkthdr *header, const unsigned char *packet) {
    printf("\nCaptured Packet Size: %d bytes\n", header->len);
    
    // Printing timestamp when the packet was captured
    printf("Captured at: %s", ctime((const time_t *)&header->ts.tv_sec));

    // Printing the first 16 bytes of the packet in hexadecimal format
    printf("Packet Data (first 16 bytes): ");
    for (int i = 0; i < 16; i++) {
        printf("%02x ", packet[i]);
    }
    printf("\n");

    // You can perform further analysis on the packet here!
}

// Main function
int main(int argc, char *argv[]) {
    pcap_if_t *alldevs, *device;
    pcap_t *handle;
    char error_buffer[PCAP_ERRBUF_SIZE];

    // Ensure user has provided a device
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <device>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the pcap interface and listen on the specified device
    if ((handle = pcap_open_live(argv[1], MAX_PACKET_SIZE, 1, 1000, error_buffer)) == NULL) {
        fprintf(stderr, "Unable to open device %s: %s\n", argv[1], error_buffer);
        return EXIT_FAILURE;
    }

    printf("Listening on device: %s...\n", argv[1]);
    printf("Press Ctrl+C to stop monitoring.\n");

    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_close(handle);
    printf("Packet monitoring stopped.\n");

    return EXIT_SUCCESS;
}