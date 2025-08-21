//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <pcap.h>

#define SIZE_ETHERNET 14
#define ETHER_ADDR_LEN 6
#define MAX_PACKETS 100

typedef struct ethhdr {
    u_char dest[ETHER_ADDR_LEN]; // Destination MAC
    u_char source[ETHER_ADDR_LEN]; // Source MAC
    u_short ether_type; // Protocol type
} ethhdr;

// Function to print the packet information
void print_packet_info(const struct pcap_pkthdr *header, const u_char *packet, int packet_number) {
    const ethhdr *eth = (const ethhdr *)packet;

    printf("\nPacket Number: %d\n", packet_number);
    printf("--------------------------------------------------\n");
    
    // Print Source MAC
    printf("Source MAC: ");
    for (int i = 0; i < ETHER_ADDR_LEN; i++) {
        printf("%02x%s", eth->source[i], (i < ETHER_ADDR_LEN - 1) ? ":" : "");
    }
    printf("\n");
    
    // Print Destination MAC
    printf("Destination MAC: ");
    for (int i = 0; i < ETHER_ADDR_LEN; i++) {
        printf("%02x%s", eth->dest[i], (i < ETHER_ADDR_LEN - 1) ? ":" : "");
    }
    printf("\n");
    
    // Print Ether Type
    printf("Ether Type: 0x%04x\n", ntohs(eth->ether_type));
    printf("Packet Length: %d bytes\n", header->len);
    printf("--------------------------------------------------\n");
}

// Packet capture callback function
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    static int packet_count = 0;

    packet_count++;
    print_packet_info(header, packet, packet_count);

    if (packet_count >= MAX_PACKETS) {
        pcap_breakloop((pcap_t *)args);
    }
}

int main(int argc, char **argv) {
    char *device;
    char error_buffer[PCAP_ERRBUF_SIZE];
    
    // Get the device for capturing packets
    device = pcap_lookupdev(error_buffer);
    
    if (device == NULL) {
        fprintf(stderr, "Could not find device: %s\n", error_buffer);
        return EXIT_FAILURE;
    }
    
    printf("Using device: %s\n", device);
    
    pcap_t *handle;
    
    // Open the device for capturing
    handle = pcap_open_live(device, BUFSIZ, 1, 1000, error_buffer);
    
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, error_buffer);
        return EXIT_FAILURE;
    }
    
    // Start capturing packets
    printf("Starting packet capture...\n");
    pcap_loop(handle, 0, packet_handler, (u_char *)handle);

    // Cleanup
    pcap_close(handle);
    printf("Packet capture finished. Goodbye!\n");

    return 0;
}