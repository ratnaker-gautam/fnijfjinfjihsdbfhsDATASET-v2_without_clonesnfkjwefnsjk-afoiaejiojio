//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: innovative
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/ether.h>
#include <string.h>

#define MAX_PACKET_LENGTH 65536

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct iphdr *ip_header = (struct iphdr *)(packet + sizeof(struct ethhdr));
    struct sockaddr_in source, dest;

    // Capture IP addresses
    source.sin_addr.s_addr = ip_header->saddr;
    dest.sin_addr.s_addr = ip_header->daddr;

    // Print packet information
    printf("Packet Length: %d bytes\n", header->len);
    printf("Source IP: %s\n", inet_ntoa(source.sin_addr));
    printf("Destination IP: %s\n", inet_ntoa(dest.sin_addr));
    printf("\n");
}

void start_packet_capture(const char *dev) {
    pcap_t *handle;
    char errbuff[PCAP_ERRBUF_SIZE];

    // Open device for packet capture
    handle = pcap_open_live(dev, MAX_PACKET_LENGTH, 1, 1000, errbuff);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuff);
        return;
    }

    // Capture packets and process them with packet_handler
    pcap_loop(handle, 10, packet_handler, NULL); // Capture 10 packets

    // Close the pcap handle
    pcap_close(handle);
}

char *get_device_name() {
    char *dev;
    char errbuff[PCAP_ERRBUF_SIZE];

    dev = pcap_lookupdev(errbuff); // Get the default device
    if (dev == NULL) {
        fprintf(stderr, "Could not find device: %s\n", errbuff);
        return NULL;
    }

    return dev;
}

int main() {
    // Retrieve device name
    char *dev = get_device_name();
    if (dev == NULL) {
        return EXIT_FAILURE;
    }

    printf("Using device: %s\n", dev);
    printf("Starting packet capture...\n");

    // Start monitoring packets on the device
    start_packet_capture(dev);

    printf("Packet capture completed. Exiting...\n");
    return EXIT_SUCCESS;
}