//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>

#define SNAP_LEN 1518 // bytes to capture per packet
#define PROMISCUOUS_MODE 1
#define TIMEOUT 1000 // in milliseconds

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    const struct ip *ip_header;
    struct in_addr src, dst;

    // Define the start of the IP header
    ip_header = (struct ip *)(packet + 14); // Skip the Ethernet header

    // Get the source and destination IP addresses
    src = ip_header->ip_src;
    dst = ip_header->ip_dst;

    // Print out the results
    printf("Captured Packet:\n");
    printf("Source IP: %s\n", inet_ntoa(src));
    printf("Destination IP: %s\n", inet_ntoa(dst));
    printf("Packet Length: %d bytes\n", header->len);
    printf("-----------------------------------\n");
}

int main(int argc, char *argv[]) {
    char *interface = NULL;
    char error_buffer[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Find a suitable device
    interface = pcap_lookupdev(error_buffer);
    if (interface == NULL) {
        fprintf(stderr, "Error finding network device: %s\n", error_buffer);
        return EXIT_FAILURE;
    }

    printf("Using device: %s\n", interface);

    // Open the device for live capture
    handle = pcap_open_live(interface, SNAP_LEN, PROMISCUOUS_MODE, TIMEOUT, error_buffer);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device %s: %s\n", interface, error_buffer);
        return EXIT_FAILURE;
    }

    // Capture packets
    printf("Starting packet capture...\n");
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the session
    pcap_close(handle);
    return EXIT_SUCCESS;
}