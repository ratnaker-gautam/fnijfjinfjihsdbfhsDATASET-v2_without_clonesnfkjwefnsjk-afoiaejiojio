//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: innovative
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Encapsulating some relevant packet header structures
struct ether_header {
    uint8_t dst_mac[6];
    uint8_t src_mac[6];
    uint16_t type;
};

struct ip_header {
    uint8_t version_ihl;
    uint8_t type_of_service;
    uint16_t total_length;
    uint16_t identification;
    uint16_t flags_offset;
    uint8_t ttl;
    uint8_t protocol;
    uint16_t checksum;
    uint32_t src_ip;
    uint32_t dst_ip;
};

struct tcp_header {
    uint16_t src_port;
    uint16_t dst_port;
    uint32_t sequence_number;
    uint32_t acknowledgement_number;
    uint8_t data_offset;
    uint8_t flags;
    uint16_t window_size;
    uint16_t checksum;
    uint16_t urgent_pointer;
};

// Function for print human-readable MAC address
void print_ether_addr(uint8_t *addr) {
    printf("%02x:%02x:%02x:%02x:%02x:%02x", addr[0], addr[1], addr[2], addr[3], addr[4], addr[5]);
}

// Function for handling each captured packet
void packet_handler(uint8_t *args, const struct pcap_pkthdr *header, const uint8_t *packet) {
    printf("Packet length: %d\n", header->len);

    // Parse the Ethernet header
    struct ether_header *eth_hdr = (struct ether_header *) packet;
    printf("Destination MAC: ");
    print_ether_addr(eth_hdr->dst_mac);
    printf("\n");
    printf("Source MAC: ");
    print_ether_addr(eth_hdr->src_mac);
    printf("\n");

    // Parse the IP header
    struct ip_header *ip_hdr = (struct ip_header *) (packet + sizeof(struct ether_header));
    printf("Source IP: %s\n", inet_ntoa(*(struct in_addr *) &ip_hdr->src_ip));
    printf("Destination IP: %s\n", inet_ntoa(*(struct in_addr *) &ip_hdr->dst_ip));

    // Depending on IP protocol, parse the respective header
    switch (ip_hdr->protocol) {
        case 6: {
            // TCP header parsing
            struct tcp_header *tcp_hdr = (struct tcp_header *) (packet + sizeof(struct ether_header) + sizeof(struct ip_header));
            printf("Source Port: %d\n", ntohs(tcp_hdr->src_port));
            printf("Destination Port: %d\n", ntohs(tcp_hdr->dst_port));
            break;
        }
        case 17: {
            // UDP header parsing (not included here)
            break;
        }
        default: {
            // Other protocols, handling not included here
            break;
        }
    }

    printf("\n");
}

int main() {
    char *device = "en0";     // Change to your network interface name
    char errbuf[PCAP_ERRBUF_SIZE];

    // Open the network device for packet capture
    pcap_t *handle = pcap_open_live(device, BUFSIZ, 0, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Couldn't open device %s: %s\n", device, errbuf);
        return -1;
    }

    // Start the packet capture loop
    pcap_loop(handle, -1, packet_handler, NULL);

    // Cleanup
    pcap_close(handle);
    return 0;
}