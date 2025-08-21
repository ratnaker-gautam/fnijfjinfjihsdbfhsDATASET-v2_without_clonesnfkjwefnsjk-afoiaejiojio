//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: creative
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TRUE 1
#define FALSE 0
#define MAX_PKT_SIZE 65535

// Function to print the captured packet data in a readable format
void print_packet_data(u_char *packet, int size) {
    int i = 0;
    while (i < size) {
        printf("%02X ", packet[i]);
        i++;
        if (i % 16 == 0) {
            printf("\n");
        }
    }
}

// Function to process each captured packet
void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet size: %d\n", header->len);
    print_packet_data(packet, header->len);
}

// Function to handle any errors that occur during packet capture
void handle_error(char *error_msg) {
    fprintf(stderr, "Error: %s\n", error_msg);
    exit(1);
}

int main() {
    char *dev = "eth0"; // Network device to capture packets on
    char errbuf[PCAP_ERRBUF_SIZE]; // Buffer to store any errors that occur
    pcap_t *handle; // Packet capture handle
    const u_char *packet; // Pointer to the captured packet data
    struct pcap_pkthdr header; // Packet header structure

    // Open the network device for packet capture
    handle = pcap_open_live(dev, BUFSIZ, 1, 0, errbuf);

    if (handle == NULL) {
        handle_error(errbuf);
    }

    // Set the callback function to process each captured packet
    pcap_loop(handle, -1, process_packet, NULL);

    // Close the packet capture handle
    pcap_close(handle);

    return 0;
}