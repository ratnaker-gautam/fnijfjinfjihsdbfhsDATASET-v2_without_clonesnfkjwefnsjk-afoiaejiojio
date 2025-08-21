//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <netinet/ether.h>
#include <string.h>

#define MAXIMUM_PACKET_LEN 65536

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_ip_header(const struct ip *ip_header);
void print_tcp_header(const struct tcphdr *tcp_header);
void print_udp_header(const struct udphdr *udp_header);

int main() {
    char *device;
    char error_buffer[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Get the list of devices
    device = pcap_lookupdev(error_buffer);
    if (device == NULL) {
        printf("Error in pcap_lookupdev: %s\n", error_buffer);
        return 1;
    }
    
    printf("Using device: %s\n", device);

    // Open the device for capturing
    handle = pcap_open_live(device, MAXIMUM_PACKET_LEN, 1, 1000, error_buffer);
    if (handle == NULL) {
        printf("Error in pcap_open_live: %s\n", error_buffer);
        return 2;
    }
    
    printf("Starting packet capture...\n");

    // Capture packets indefinitely
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the pcap handle
    pcap_close(handle);
    return 0;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    const struct ether_header *eth_header = (struct ether_header *) packet;
    const struct ip *ip_header = (struct ip *) (packet + sizeof(struct ether_header));

    printf("Captured a packet!\n");
    printf("----------------------\n");

    // Displaying Ethernet header information
    printf("Source MAC: %s\n", ether_ntoa((struct ether_addr *) eth_header->ether_shost));
    printf("Destination MAC: %s\n", ether_ntoa((struct ether_addr *) eth_header->ether_dhost));
    
    // Displaying IP header information
    print_ip_header(ip_header);
    
    // Check for TCP/UDP and print the respective headers
    switch (ip_header->ip_p) {
        case IPPROTO_TCP: {
            const struct tcphdr *tcp_header = (struct tcphdr *) (packet + sizeof(struct ether_header) + sizeof(struct ip));
            print_tcp_header(tcp_header);
            break;
        }
        case IPPROTO_UDP: {
            const struct udphdr *udp_header = (struct udphdr *) (packet + sizeof(struct ether_header) + sizeof(struct ip));
            print_udp_header(udp_header);
            break;
        }
        default: 
            printf("This packet is neither TCP nor UDP.\n");
            break;
    }
    printf("----------------------\n");
}

void print_ip_header(const struct ip *ip_header) {
    char src_ip[INET_ADDRSTRLEN];
    char dest_ip[INET_ADDRSTRLEN];

    inet_ntop(AF_INET, &ip_header->ip_src, src_ip, sizeof(src_ip));
    inet_ntop(AF_INET, &ip_header->ip_dst, dest_ip, sizeof(dest_ip));

    printf("Source IP: %s\n", src_ip);
    printf("Destination IP: %s\n", dest_ip);
    printf("Protocol: %d\n", ip_header->ip_p);
}

void print_tcp_header(const struct tcphdr *tcp_header) {
    printf("TCP Packet:\n");
    printf("Source Port: %d\n", ntohs(tcp_header->source));
    printf("Destination Port: %d\n", ntohs(tcp_header->dest));
}

void print_udp_header(const struct udphdr *udp_header) {
    printf("UDP Packet:\n");
    printf("Source Port: %d\n", ntohs(udp_header->source));
    printf("Destination Port: %d\n", ntohs(udp_header->dest));
}