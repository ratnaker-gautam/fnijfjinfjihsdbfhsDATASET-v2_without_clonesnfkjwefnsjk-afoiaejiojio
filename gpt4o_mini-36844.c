//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

#define SNAP_LEN 65535 // Maximum bytes per packet to capture

// Function prototype
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_ip_header(const struct ip *ip_header);
void print_tcp_header(const struct tcphdr *tcp_header);

int main(int argc, char *argv[]) {
    char *device;               // Name of the device to capture packets
    char error_buffer[PCAP_ERRBUF_SIZE]; // Buffer for error messages
    pcap_t *handle;            // Session handle
    char filter_exp[] = "tcp"; // Filter expression to capture only TCP packets
    struct bpf_program filter;  // Compiled filter
    bpf_u_int32 net;           // IP address of the device

    // Check the number of arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    device = argv[1];

    // Open the capture device
    handle = pcap_open_live(device, SNAP_LEN, 1, 1000, error_buffer);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, error_buffer);
        return EXIT_FAILURE;
    }

    // Compile the filter expression
    if (pcap_compile(handle, &filter, filter_exp, 0, net) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Apply the filter
    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Start capturing packets
    printf("Starting packet capture on device %s...\n", device);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Clean up
    pcap_freecode(&filter);
    pcap_close(handle);

    return EXIT_SUCCESS;
}

// Packet handler function
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    struct tcphdr *tcp_header;

    // Get IP header
    ip_header = (struct ip *)(packet + 14); // Skip Ethernet header
    print_ip_header(ip_header);

    // Get TCP header
    tcp_header = (struct tcphdr *)(packet + 14 + ip_header->ip_hl * 4); // Skip IP header
    print_tcp_header(tcp_header);
    
    printf("\n");
}

// Print IP Header details
void print_ip_header(const struct ip *ip_header) {
    char src_ip[INET_ADDRSTRLEN];
    char dst_ip[INET_ADDRSTRLEN];

    inet_ntop(AF_INET, &(ip_header->ip_src), src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dst_ip, INET_ADDRSTRLEN);

    printf("IP Header:\n");
    printf("\tSource IP: %s\n", src_ip);
    printf("\tDestination IP: %s\n", dst_ip);
    printf("\tProtocol: %d\n", ip_header->ip_p);
    printf("\tTTL: %d\n", ip_header->ip_ttl);
}

// Print TCP Header details
void print_tcp_header(const struct tcphdr *tcp_header) {
    printf("TCP Header:\n");
    printf("\tSource Port: %d\n", ntohs(tcp_header->source));
    printf("\tDestination Port: %d\n", ntohs(tcp_header->dest));
    printf("\tSequence Number: %u\n", ntohl(tcp_header->seq));
    printf("\tAcknowledgment Number: %u\n", ntohl(tcp_header->ack_seq));
    printf("\tFlags: ");
    if (tcp_header->fin) printf("FIN ");
    if (tcp_header->syn) printf("SYN ");
    if (tcp_header->rst) printf("RST ");
    if (tcp_header->psh) printf("PSH ");
    if (tcp_header->ack) printf("ACK ");
    if (tcp_header->urg) printf("URG ");
    printf("\n");
}