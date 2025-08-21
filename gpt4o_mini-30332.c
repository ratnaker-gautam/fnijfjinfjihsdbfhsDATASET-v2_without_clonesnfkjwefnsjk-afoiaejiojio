//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>

#define MAX_BYTES_TO_CAPTURE 65536

// Structure to hold packet information
struct packet_info {
    struct timeval timestamp;
    char source_ip[INET_ADDRSTRLEN];
    char dest_ip[INET_ADDRSTRLEN];
    uint16_t source_port;
    uint16_t dest_port;
    unsigned char *payload;
    int payload_size;
};

// Function to process captured packets
void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14); // IP header starts after Ethernet header
    struct packet_info pkt_info;

    // Capture timestamp
    pkt_info.timestamp = header->ts;

    // Convert source and destination IP addresses to strings
    inet_ntop(AF_INET, &(ip_header->ip_src), pkt_info.source_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), pkt_info.dest_ip, INET_ADDRSTRLEN);

    // For the sake of simplicity, assume TCP (skip actual TCP header parsing)
    // This is just a demonstration for educational purposes
    pkt_info.source_port = ntohs(*(uint16_t *)(packet + 14 + ip_header->ip_hl * 4)); // Extracting source port
    pkt_info.dest_port = ntohs(*(uint16_t *)(packet + 14 + ip_header->ip_hl * 4 + 2)); // Extracting destination port

    // Capture payload (arbitrarily choosing a size)
    pkt_info.payload_size = header->len - 14 - ip_header->ip_hl * 4; // Total Packet - Ethernet Header - IP Header
    pkt_info.payload = malloc(pkt_info.payload_size);
    if (pkt_info.payload) {
        memcpy(pkt_info.payload, packet + 14 + ip_header->ip_hl * 4, pkt_info.payload_size);
    }

    // Print packet information
    printf("Timestamp: %ld.%06ld\n", pkt_info.timestamp.tv_sec, pkt_info.timestamp.tv_usec);
    printf("Source IP: %s\n", pkt_info.source_ip);
    printf("Destination IP: %s\n", pkt_info.dest_ip);
    printf("Source Port: %d\n", pkt_info.source_port);
    printf("Destination Port: %d\n", pkt_info.dest_port);
    if (pkt_info.payload_size > 0) {
        printf("Payload: ");
        for (int i = 0; i < pkt_info.payload_size; i++) {
            printf("%02x ", pkt_info.payload[i]);
        }
        printf("\n");
    }

    free(pkt_info.payload);
}

int main(int argc, char *argv[]) {
    char *interface = NULL; // Network interface
    char errbuf[PCAP_ERRBUF_SIZE];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }
    interface = argv[1];

    // Open the device for packet capture
    pcap_t *handle = pcap_open_live(interface, MAX_BYTES_TO_CAPTURE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", interface, errbuf);
        return EXIT_FAILURE;
    }

    // Start capturing packets
    printf("Started capturing packets on %s...\n", interface);
    pcap_loop(handle, 0, process_packet, NULL);

    // Close the handle and exit
    pcap_close(handle);
    return EXIT_SUCCESS;
}