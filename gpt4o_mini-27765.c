//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <string.h>

// Function prototypes
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_ip_header(const struct ip *ip_header);
void print_tcp_header(const struct tcphdr *tcp_header);
void print_udp_header(const struct udphdr *udp_header);
void start_packet_capture(char *device);

int main() {
    char *device = "eth0"; // Change to your network interface if needed
    start_packet_capture(device);
    return 0;
}

// Function to start packet capture
void start_packet_capture(char *device) {
    pcap_t *handle; // Packet capture handle
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer

    // Open the device for capturing
    handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        return;
    }

    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_close(handle);
}

// Callback function to be called for each captured packet
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14); // Ethernet header is 14 bytes
    print_ip_header(ip_header);

    // Determine the type of transport layer protocol
    if (ip_header->ip_p == IPPROTO_TCP) {
        struct tcphdr *tcp_header = (struct tcphdr *)(packet + 14 + sizeof(struct ip));
        print_tcp_header(tcp_header);
    } else if (ip_header->ip_p == IPPROTO_UDP) {
        struct udphdr *udp_header = (struct udphdr *)(packet + 14 + sizeof(struct ip));
        print_udp_header(udp_header);
    } else {
        printf("Other Protocol: %d\n", ip_header->ip_p);
    }
}

// Function to print IP header information
void print_ip_header(const struct ip *ip_header) {
    char src[INET_ADDRSTRLEN];
    char dst[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &ip_header->ip_src, src, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &ip_header->ip_dst, dst, INET_ADDRSTRLEN);
    
    printf("IP Packet: \n");
    printf("Source IP: %s\n", src);
    printf("Destination IP: %s\n", dst);
    printf("Protocol: %d\n", ip_header->ip_p);
}

// Function to print TCP header information
void print_tcp_header(const struct tcphdr *tcp_header) {
    printf("TCP Packet: \n");
    printf("Source Port: %d\n", ntohs(tcp_header->source));
    printf("Destination Port: %d\n", ntohs(tcp_header->dest));
}

// Function to print UDP header information
void print_udp_header(const struct udphdr *udp_header) {
    printf("UDP Packet: \n");
    printf("Source Port: %d\n", ntohs(udp_header->source));
    printf("Destination Port: %d\n", ntohs(udp_header->dest));
}