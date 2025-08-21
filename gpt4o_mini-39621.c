//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>

#define SNAP_LEN 1518  // max number of bytes to capture
#define SIZE_OF_ETHERNET_HEADER 14

// Callback function to handle captured packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet Size: %d bytes\n", header->len);
    printf("Captured Packet Length: %d bytes\n", header->caplen);
    printf("Payload:\n");

    // Print packet bytes in hex format
    for (int i = 0; i < header->caplen; ++i) {
        if (i % 16 == 0) {
            if (i != 0) {
                printf("\n");
            }
            printf("0x%04x: ", i);
        }
        printf("%02x ", packet[i]);
    }
    printf("\n\n");
}

// Setup the packet capture
void setup_capture(const char *device) {
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];
    
    // Open the device for packet capture
    handle = pcap_open_live(device, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        exit(EXIT_FAILURE);
    }
    
    // Start capturing packets
    printf("Listening on %s...\n", device);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the pcap handle
    pcap_close(handle);
}

int main(int argc, char *argv[]) {
    char *device;

    // Find a device to capture on
    device = pcap_lookupdev(NULL);
    if (device == NULL) {
        fprintf(stderr, "Could not find a device: %s\n", pcap_geterr(device));
        return EXIT_FAILURE;
    }

    printf("Using device: %s\n", device);
    
    // Setup the packet capture
    setup_capture(device);
    
    return 0;
}