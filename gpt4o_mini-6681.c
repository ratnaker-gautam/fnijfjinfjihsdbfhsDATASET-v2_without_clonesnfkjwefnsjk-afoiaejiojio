//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <netinet/ip_icmp.h>
#include <string.h>

#define SNAP_LEN 65535

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14); // Skip Ethernet header
    char src_ip[INET_ADDRSTRLEN];
    char dest_ip[INET_ADDRSTRLEN];

    // Convert IP addresses to strings
    inet_ntop(AF_INET, &(ip_header->ip_src), src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dest_ip, INET_ADDRSTRLEN);

    printf("Packet captured:\n");
    printf("  Source IP: %s\n", src_ip);
    printf("  Destination IP: %s\n", dest_ip);
    
    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            printf("  Protocol: TCP\n");
            break;
        case IPPROTO_UDP:
            printf("  Protocol: UDP\n");
            break;
        case IPPROTO_ICMP:
            printf("  Protocol: ICMP\n");
            break;
        default:
            printf("  Protocol: Other\n");
            break;
    }
    printf("--------------------------------------------------\n");
}

int main(int argc, char *argv[]) {
    char *device;          // The device to sniff on
    char error_buffer[PCAP_ERRBUF_SIZE]; // Buffer to hold error messages
    pcap_t *handle;       // Session handle
    struct bpf_program fp; // Compiled filter program (expression)
    char filter_exp[] = "ip"; // The filter expression
    bpf_u_int32 net;      // Its IP address
    bpf_u_int32 mask;     // Its netmask

    // Check for proper command line usage
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    device = argv[1];

    // Get network number and mask associated with the device
    if (pcap_lookupnet(device, &net, &mask, error_buffer) == -1) {
        fprintf(stderr, "Couldn't get netmask for device %s: %s\n", device, error_buffer);
        net = 0;
        mask = 0;
    }

    // Open the device for packet capture
    handle = pcap_open_live(device, SNAP_LEN, 1, 1000, error_buffer);
    if (handle == NULL) {
        fprintf(stderr, "Couldn't open device %s: %s\n", device, error_buffer);
        return EXIT_FAILURE;
    }

    // Compile the filter expression
    if (pcap_compile(handle, &fp, filter_exp, 0, net) == -1) {
        fprintf(stderr, "Couldn't parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Set the filter
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Couldn't install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Start packet capture loop
    printf("Listening on %s...\n", device);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_freecode(&fp);
    pcap_close(handle);

    return EXIT_SUCCESS;
}