//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <time.h>
#include <string.h>

#define MAX_PACKET_SIZE 65536

// Callback function to handle captured packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct tm *tm_info;
    char timeString[26];

    // Convert timestamp to local time
    tm_info = localtime(&header->ts.tv_sec);
    strftime(timeString, 26, "%Y-%m-%d %H:%M:%S", tm_info);
    
    // Print packet timestamp and size
    printf("Time: %s.%06ld | Packet Size: %d bytes\n",
           timeString, header->ts.tv_usec, header->len);
    
    // Example: Print first 16 bytes of the packet
    printf("Data: ");
    for (int i = 0; i < 16 && i < header->len; i++) {
        printf("%02x ", packet[i]);
    }
    printf("\n");
}

// Function to start packet capturing
void start_packet_capture(char *dev) {
    pcap_t *handle;                // Packet capture handle
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer

    // Open the device for capturing packets
    handle = pcap_open_live(dev, MAX_PACKET_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        exit(EXIT_FAILURE);
    }

    // Start capturing packets asynchronously
    printf("Starting packet capture on device: %s\n", dev);
    if (pcap_loop(handle, 0, packet_handler, NULL) < 0) {
        fprintf(stderr, "Error in pcap_loop: %s\n", pcap_geterr(handle));
        exit(EXIT_FAILURE);
    }

    // Clean up
    pcap_close(handle);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <network_device>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Start packet capture on the specified device
    start_packet_capture(argv[1]);

    return 0;
}