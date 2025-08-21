//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <string.h>

// Callback function to process captured packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    char source_ip[INET_ADDRSTRLEN];
    char dest_ip[INET_ADDRSTRLEN];

    // Parse the IP header (it starts just after the Ethernet header)
    ip_header = (struct ip*)(packet + 14); // 14 bytes for Ethernet header

    // Convert IP addresses from binary to text
    inet_ntop(AF_INET, &(ip_header->ip_src), source_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dest_ip, INET_ADDRSTRLEN);

    // Print packet information
    printf("Captured Packet:\n");
    printf("Source IP: %s\n", source_ip);
    printf("Destination IP: %s\n", dest_ip);
    printf("Protocol: %d\n\n", ip_header->ip_p);
}

// Function to start capturing packets
void start_capture(const char *dev) {
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];

    // Open the device for capturing
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        exit(EXIT_FAILURE);
    }

    // Capture packets indefinitely and pass them to packet_handler
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_close(handle);
}

int main(int argc, char *argv[]) {
    char *dev;
    char errbuf[PCAP_ERRBUF_SIZE];

    // Get the first available device
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Could not find a device: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    printf("Using device: %s\n", dev);

    // Start capturing packets
    start_capture(dev);

    return 0;
}