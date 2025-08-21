//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>

// Function prototypes
void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_ip_header(const struct ip *ip_header);
void print_tcp_header(const struct tcphdr *tcp_header);
void print_udp_header(const struct udphdr *udp_header);
void start_capture(const char *device);

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <network_device>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *device = argv[1];
    start_capture(device);

    return EXIT_SUCCESS;
}

void start_capture(const char *device) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the device for packet capture
    handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        return;
    }

    // Start capturing packets
    pcap_loop(handle, 0, process_packet, NULL);

    // Close the handle
    pcap_close(handle);
}

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    const struct ip *ip_header;
    const struct tcphdr *tcp_header;
    const struct udphdr *udp_header;
    u_int ip_header_length;
    u_int protocol;

    // Parse the IP header
    ip_header = (struct ip*)(packet + 14); // Skip Ethernet header
    ip_header_length = ip_header->ip_hl * 4;
    protocol = ip_header->ip_p;

    print_ip_header(ip_header);

    // Check if it's TCP
    if (protocol == IPPROTO_TCP) {
        tcp_header = (struct tcphdr*)(packet + 14 + ip_header_length);
        print_tcp_header(tcp_header);
    }
    // Check if it's UDP
    else if (protocol == IPPROTO_UDP) {
        udp_header = (struct udphdr*)(packet + 14 + ip_header_length);
        print_udp_header(udp_header);
    }
    // Add more protocols as needed
}

void print_ip_header(const struct ip *ip_header) {
    char src_ip[INET_ADDRSTRLEN];
    char dest_ip[INET_ADDRSTRLEN];

    inet_ntop(AF_INET, &ip_header->ip_src, src_ip, sizeof(src_ip));
    inet_ntop(AF_INET, &ip_header->ip_dst, dest_ip, sizeof(dest_ip));

    printf("IP Header:\n");
    printf("   Source IP: %s\n", src_ip);
    printf("   Destination IP: %s\n", dest_ip);
    printf("   Protocol: %d\n", ip_header->ip_p);
}

void print_tcp_header(const struct tcphdr *tcp_header) {
    printf("TCP Header:\n");
    printf("   Source Port: %d\n", ntohs(tcp_header->source));
    printf("   Destination Port: %d\n", ntohs(tcp_header->dest));
}

void print_udp_header(const struct udphdr *udp_header) {
    printf("UDP Header:\n");
    printf("   Source Port: %d\n", ntohs(udp_header->source));
    printf("   Destination Port: %d\n", ntohs(udp_header->dest));
}