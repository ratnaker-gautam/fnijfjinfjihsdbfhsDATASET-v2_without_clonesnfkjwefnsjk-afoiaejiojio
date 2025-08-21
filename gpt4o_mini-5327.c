//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <pcap.h>

// Structure to hold packet data
struct packet_data {
    struct pcap_pkthdr header;
    const u_char *data;
};

// Function to print packet information
void print_packet_info(const struct pcap_pkthdr *header, const u_char *data) {
    printf("Packet Length: %d bytes\n", header->len);
    printf("Captured Length: %d bytes\n", header->caplen);
    printf("Timestamp: %ld.%ld\n", header->ts.tv_sec, header->ts.tv_usec);
    
    // Print first 16 bytes of the packet in hex format
    printf("Packet Data: ");
    for (int i = 0; i < 16 && i < header->caplen; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n\n");
}

// Callback function for packet capture
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct packet_data *data = (struct packet_data *)args;
    data->header = *header;
    data->data = packet;

    print_packet_info(&data->header, data->data);
}

int main(int argc, char *argv[]) {
    char *dev;                      // Device name
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle;                // Packet capture handle

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    dev = argv[1];

    // Open the device for capturing packets
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2;
    }

    // Initialize a packet_data structure for packet handling
    struct packet_data data;

    // Start capturing packets
    printf("Listening on interface %s... Press CTRL+C to stop.\n", dev);
    pcap_loop(handle, 0, packet_handler, (u_char *)&data);

    // Clean up and close the pcap handle
    pcap_close(handle);
    printf("Capture stopped. Exiting program.\n");
    return 0;
}