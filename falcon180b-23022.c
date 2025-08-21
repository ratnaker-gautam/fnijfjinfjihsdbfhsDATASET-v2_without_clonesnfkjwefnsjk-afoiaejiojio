//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>

#define MAX_DATA_LEN 1024
#define TRUE 1
#define FALSE 0

// Function to print the details of a packet
void print_packet_details(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet Length: %d\n", header->len);
    printf("Packet Data:\n");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
        if (i % 16 == 15) {
            printf("\n");
        }
    }
    printf("\n");
}

// Function to handle packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet Received\n");
    print_packet_details(args, header, packet);
}

// Main function
int main() {
    char *dev = "eth0"; // Network interface to monitor
    char errbuf[PCAP_ERRBUF_SIZE]; // Buffer to store pcap errors
    pcap_t *handle; // pcap handle
    const u_char *packet; // Packet data
    struct pcap_pkthdr header; // Packet header

    // Open the network interface for capturing packets
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        printf("Error opening network interface: %s\n", errbuf);
        exit(1);
    }

    // Set the callback function to handle packets
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close the pcap handle
    pcap_close(handle);

    return 0;
}