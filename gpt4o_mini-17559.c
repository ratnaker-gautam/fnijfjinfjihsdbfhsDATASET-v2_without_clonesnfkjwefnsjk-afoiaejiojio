//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>

// Function prototypes
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_packet_info(const struct pcap_pkthdr *header, const u_char *packet);

int main(int argc, char *argv[]) {
    // Step 1: Define the network device and pcap variable
    char *dev;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Step 2: Find a suitable device for packet capturing
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Could not find a device: %s\n", errbuf);
        return EXIT_FAILURE;
    }
    printf("Using device: %s\n", dev);

    // Step 3: Open the device for capturing packets
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Step 4: Start the packet capture loop
    pcap_loop(handle, 10, packet_handler, NULL);

    // Step 5: Close the pcap handle
    pcap_close(handle);
    return EXIT_SUCCESS;
}

// Step 6: Packet handler function
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("----- Packet Captured -----\n");
    print_packet_info(header, packet);
    printf("---------------------------\n");
}

// Step 7: Function to print packet information
void print_packet_info(const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    int ip_header_length;

    // Assuming Ethernet frame, skipping Ethernet header
    ip_header = (struct ip *)(packet + 14);
    ip_header_length = ip_header->ip_hl * 4;

    // Prints basic mathematical information
    printf("Packet Length: %d\n", header->len);
    printf("IP Version: %d\n", ip_header->ip_v);
    printf("Protocol: %d\n", ip_header->ip_p);
    printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
    printf("IP Header Length: %d bytes\n", ip_header_length);
    printf("Total Length of Packet: %d bytes\n", header->len);

    // Calculate and display some mathematical properties
    int total_bytes = header->len;
    double half_length = total_bytes / 2.0;
    double square_length = total_bytes * total_bytes;
    printf("Half of Total Length: %.2f\n", half_length);
    printf("Square of Total Length: %.2f\n", square_length);
}