//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/if_ether.h>
#include <string.h>

// Callback function to be called when a packet is captured
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ether_header *eth_header = (struct ether_header *)packet;
    
    // Get the source and destination MAC addresses
    u_char *src_mac = eth_header->ether_shost;
    u_char *dst_mac = eth_header->ether_dhost;

    // Convert MAC addresses to printable format
    char src_mac_str[18];
    char dst_mac_str[18];
    snprintf(src_mac_str, sizeof(src_mac_str), 
             "%02x:%02x:%02x:%02x:%02x:%02x",
             src_mac[0], src_mac[1], src_mac[2],
             src_mac[3], src_mac[4], src_mac[5]);

    snprintf(dst_mac_str, sizeof(dst_mac_str), 
             "%02x:%02x:%02x:%02x:%02x:%02x",
             dst_mac[0], dst_mac[1], dst_mac[2],
             dst_mac[3], dst_mac[4], dst_mac[5]);

    // Print the captured packet details
    printf("Packet captured:\n");
    printf("Source MAC: %s\n", src_mac_str);
    printf("Destination MAC: %s\n", dst_mac_str);
    
    // Check for IP layer presence
    if (ntohs(eth_header->ether_type) == ETHERTYPE_IP) {
        struct ip *ip_header = (struct ip *)(packet + sizeof(struct ether_header));
        
        // Print IP information
        char src_ip_str[INET_ADDRSTRLEN];
        char dst_ip_str[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &ip_header->ip_src, src_ip_str, sizeof(src_ip_str));
        inet_ntop(AF_INET, &ip_header->ip_dst, dst_ip_str, sizeof(dst_ip_str));
        
        printf("Source IP: %s\n", src_ip_str);
        printf("Destination IP: %s\n", dst_ip_str);
        printf("Protocol: %d\n\n", ip_header->ip_p);
    } else {
        printf("Non-IP packet captured.\n\n");
    }
}

int main(int argc, char *argv[]) {
    pcap_if_t *alldevs, *device;
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];
    
    // Check for interface argument
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the selected device for capturing
    if ((handle = pcap_open_live(argv[1], BUFSIZ, 1, 1000, errbuf)) == NULL) {
        fprintf(stderr, "Unable to open device %s: %s\n", argv[1], errbuf);
        return EXIT_FAILURE;
    }
    
    // Capture packets
    printf("Starting packet capture on interface %s...\n", argv[1]);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_close(handle);
    return EXIT_SUCCESS;
}