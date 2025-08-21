//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pcap.h>

#define BUFSIZE 1024
#define ETH_HDR_LEN 14

void process_packet(const struct pcap_pkthdr *header, const u_char *packet) {
    struct tm *tm_info;
    char timeString[30];

    // Extract the timestamp
    tm_info = localtime(&(header->ts.tv_sec));
    strftime(timeString, sizeof(timeString), "%Y-%m-%d %H:%M:%S", tm_info);
    
    // Print packet header info
    printf("Packet capture time: %s.%06ld\n", timeString, header->ts.tv_usec);
    printf("Packet length: %d bytes\n", header->len);
    
    // Print first 16 bytes of packet data
    printf("Packet data: ");
    for (int i = 0; i < 16; i++) {
        if (i < header->len) {
            printf("%02x ", packet[i]);
        } else {
            printf("-- ");
        }
    }
    printf("\n\n");
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    process_packet(header, packet);
}

int main(int argc, char *argv[]) {
    char *dev;               // Device to capture
    char errbuf[PCAP_ERRBUF_SIZE];  // Error buffer
    pcap_t *handle;         // Packet capture handle
        
    // Check if a device is specified
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <device>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    dev = argv[1];
    
    // Open the device for packet capturing
    handle = pcap_open_live(dev, BUFSIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }
    
    // Capture packets indefinitely
    printf("Listening on device %s... Press Ctrl+C to stop.\n", dev);
    pcap_loop(handle, 0, packet_handler, NULL);
    
    // Cleanup
    pcap_close(handle);
    return EXIT_SUCCESS;
}