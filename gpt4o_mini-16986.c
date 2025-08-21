//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <string.h>
#include <errno.h>

#define MAX_PACKET_SIZE 65535

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    struct tcphdr *tcp_header;
    char src_ip[INET_ADDRSTRLEN], dst_ip[INET_ADDRSTRLEN];
    
    // Assuming Ethernet header is present, we skip it
    ip_header = (struct ip *)(packet + 14); // Skip Ethernet header (14 bytes)
   
    // Verify IPv4
    if (ip_header->ip_v != 4) {
        return;
    }

    // Get source and destination IP addresses
    inet_ntop(AF_INET, &(ip_header->ip_src), src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dst_ip, INET_ADDRSTRLEN);

    // Print packet details
    printf("Packet captured:\n");
    printf("Timestamp: %ld.%06ld\n", header->ts.tv_sec, header->ts.tv_usec);
    printf("Total Length: %d\n", header->len);
    printf("Source IP: %s\n", src_ip);
    printf("Destination IP: %s\n", dst_ip);
    printf("\n");
}

int main(int argc, char *argv[]) {
    char *device;
    char error_buffer[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <network interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    device = argv[1];

    // Open device for packet capture
    handle = pcap_open_live(device, MAX_PACKET_SIZE, 1, 1000, error_buffer);
    if (handle == NULL) {
        fprintf(stderr, "Failed to open device %s: %s\n", device, error_buffer);
        return EXIT_FAILURE;
    }

    printf("Listening on %s...\n", device);

    // Start capturing packets
    if (pcap_loop(handle, 0, packet_handler, NULL) < 0) {
        fprintf(stderr, "Error capturing packets: %s\n", pcap_geterr(handle));
        pcap_close(handle);
        return EXIT_FAILURE;
    }

    // Cleanup
    pcap_close(handle);
    return EXIT_SUCCESS;
}