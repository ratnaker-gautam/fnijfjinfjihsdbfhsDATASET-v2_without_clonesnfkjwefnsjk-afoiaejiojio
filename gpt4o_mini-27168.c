//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>

#define MAX_PACKET_SIZE 65536

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_ip_header(const struct ip *ip_header);
void print_packet_info(const u_char *packet, const struct pcap_pkthdr *header);

int main(int argc, char *argv[]) {
    pcap_if_t *alldevs, *device;
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];
    const char *dev = NULL;

    // Check for interface argument
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <network_interface>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    dev = argv[1];

    // Initialize packet capture
    handle = pcap_open_live(dev, MAX_PACKET_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    printf("Starting packet capture on %s...\n", dev);

    // Start capturing packets
    pcap_loop(handle, 0, process_packet, NULL);

    // Close the capture device
    pcap_close(handle);
    return EXIT_SUCCESS;
}

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet captured:\n");
    print_packet_info(packet, header);
}

void print_packet_info(const u_char *packet, const struct pcap_pkthdr *header) {
    struct ip *ip_header = (struct ip *)(packet + 14); // Ethernet header is 14 bytes
    printf("Captured a packet of length: %d bytes\n", header->len);
    printf("Packet Timestamp: %s", ctime((const time_t *)&header->ts.tv_sec));
    printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
    printf("\n");
}