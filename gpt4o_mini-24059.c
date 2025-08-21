//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: happy
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <string.h>

// Function prototypes
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_packet_info(const struct ip *ip_header, const struct tcphdr *tcp_header);

int main(int argc, char *argv[]) {
    printf("🎉 Welcome to the Network Packet Monitoring Program! 🎉\n");

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *dev = argv[1]; // Network interface to capture packets from
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the device for packet capturing
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Couldn't open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    printf("🚀 Monitoring packets on interface: %s\n", dev);
    printf("Press Ctrl+C to stop monitoring. Enjoy! 😊\n");

    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the session
    pcap_close(handle);
    return EXIT_SUCCESS;
}

// Callback function that is called for each captured packet
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    // Skip the Ethernet header
    struct ip *ip_header = (struct ip *)(packet + 14); // 14 bytes for Ethernet header
    struct tcphdr *tcp_header = (struct tcphdr *)(packet + 14 + (ip_header->ip_hl * 4));

    printf("📦 Packet captured! Length: %d bytes\n", header->len);
    print_packet_info(ip_header, tcp_header);
}

// Function to print IP and TCP header information
void print_packet_info(const struct ip *ip_header, const struct tcphdr *tcp_header) {
    char src_ip[INET_ADDRSTRLEN];
    char dst_ip[INET_ADDRSTRLEN];

    // Convert IP addresses from binary to string format
    inet_ntop(AF_INET, &ip_header->ip_src, src_ip, sizeof(src_ip));
    inet_ntop(AF_INET, &ip_header->ip_dst, dst_ip, sizeof(dst_ip));

    printf("✨ Source IP: %s\n", src_ip);
    printf("✨ Destination IP: %s\n", dst_ip);
    printf("✨ Source Port: %d\n", ntohs(tcp_header->source));
    printf("✨ Destination Port: %d\n", ntohs(tcp_header->dest));
    printf("✨ Acknowledgment Number: %u\n", ntohl(tcp_header->ack_seq));
    printf("✨ Sequence Number: %u\n", ntohl(tcp_header->seq));
    printf("------------------------------------------------\n");
}