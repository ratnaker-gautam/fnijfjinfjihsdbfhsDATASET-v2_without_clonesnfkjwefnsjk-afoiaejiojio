//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

// Function to analyze IP packets
void analyze_packet(const struct pcap_pkthdr *header, const unsigned char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14); // 14 bytes for Ethernet header

    // Print source and destination IP addresses
    char src_ip[INET_ADDRSTRLEN];
    char dest_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(ip_header->ip_src), src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dest_ip, INET_ADDRSTRLEN);

    // Print protocol type
    printf("Packet captured:\n");
    printf(" - Source IP: %s\n", src_ip);
    printf(" - Destination IP: %s\n", dest_ip);
    
    // Check if it's a TCP packet
    if (ip_header->ip_p == IPPROTO_TCP) {
        struct tcphdr *tcp_header = (struct tcphdr *)(packet + 14 + ip_header->ip_hl * 4);
        printf(" - Protocol: TCP\n");
        printf(" - Source Port: %d\n", ntohs(tcp_header->source));
        printf(" - Destination Port: %d\n", ntohs(tcp_header->dest));
    }
    
    printf("\n");
}

// Packet handler function
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    analyze_packet(header, packet);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    char *device = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];

    // Open the device for packet capture
    pcap_t *handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        return 1;
    }

    // Set a filter to capture only TCP packets (optional)
    struct bpf_program fp;
    char filter_exp[] = "tcp"; // Set filter expression to capture TCP packets
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 1;
    }
    
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 1;
    }

    // Start capturing packets
    printf("Capturing packets on device %s...\n", device);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_freecode(&fp);
    pcap_close(handle);
    return 0;
}