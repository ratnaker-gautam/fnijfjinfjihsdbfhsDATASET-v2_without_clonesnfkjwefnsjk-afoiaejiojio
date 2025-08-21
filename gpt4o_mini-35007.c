//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: irregular
#include <pcap.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define SNAP_LEN 1518 // Maximum bytes to capture
#define ERRBUF_SIZE 256

// Function declarations
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void list_devices(pcap_if_t *alldevs);
void capture_packets(const char *device);

// Main function - Entry point of the program
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <device>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    capture_packets(argv[1]);

    return 0;
}

// Function to capture packets from the specified device
void capture_packets(const char *device) {
    pcap_t *handle; // Session handle
    char errbuf[ERRBUF_SIZE]; // Error buffer

    // Open the capture device
    handle = pcap_open_live(device, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        exit(EXIT_FAILURE);
    }

    // Start packet processing loop
    pcap_loop(handle, 10, packet_handler, NULL);

    // Close the session
    pcap_close(handle);
}

// Packet handler function
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Captured a packet with length of [%d]\n", header->len);
    // You can add more analysis logic here
}

// Function to list network devices
void list_devices(pcap_if_t *alldevs) {
    pcap_if_t *d; // Pointer to list of devices
    int i = 0;

    // Traverse through the device list
    for (d = alldevs; d != NULL; d = d->next) {
        printf("%d. %s\n", ++i, d->name);
        if (d->description) {
            printf("   (%s)\n", d->description);
        } else {
            printf("   (No description available)\n");
        }
    }
}

// Function to find and display all network interfaces
void find_network_interfaces() {
    pcap_if_t *alldevs; // List of all devices
    char errbuf[ERRBUF_SIZE]; // Error buffer

    // Retrieve the device list
    if (pcap_findalldevs(&alldevs, errbuf) == -1) {
        fprintf(stderr, "Error in pcap_findalldevs: %s\n", errbuf);
        exit(EXIT_FAILURE);
    }

    printf("Available Network Devices:\n");
    list_devices(alldevs);
    
    // Free device list
    pcap_freealldevs(alldevs);
}