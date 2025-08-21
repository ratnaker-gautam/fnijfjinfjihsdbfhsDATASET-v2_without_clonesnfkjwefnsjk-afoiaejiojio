//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <string.h>

#define MAX_PACKET_SIZE 65536

// Function to handle each packet captured
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip*)(packet + 14); // Skip Ethernet header
    char src_ip[INET_ADDRSTRLEN];
    char dest_ip[INET_ADDRSTRLEN];

    // Get source and destination IP addresses
    inet_ntop(AF_INET, &(ip_header->ip_src), src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dest_ip, INET_ADDRSTRLEN);

    printf("Captured Packet: \n");
    printf("Source IP: %s\n", src_ip);
    printf("Destination IP: %s\n", dest_ip);
    
    // Determine packet type
    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            printf("Protocol: TCP\n");
            break;
        case IPPROTO_UDP:
            printf("Protocol: UDP\n");
            break;
        case IPPROTO_ICMP:
            printf("Protocol: ICMP\n");
            break;
        default:
            printf("Protocol: Other (%d)\n", ip_header->ip_p);
            break;
    }

    printf("Total Length: %d bytes\n", ntohs(ip_header->ip_len));
    printf("Capture Length: %d bytes\n\n", header->len);
}

int main(int argc, char *argv[]) {
    char *dev; // Device name
    char errbuf[PCAP_ERRBUF_SIZE]; // Buffer to hold error messages
    pcap_t *handle; // Session handle
    struct bpf_program fp; // Compiled filter program
    char filter_exp[] = "ip"; // Filter expression
    bpf_u_int32 net; // Subnet mask

    // Get the name of the first available network device
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "No device found: %s\n", errbuf);
        return 1;
    }

    // Open the device for packet capture
    handle = pcap_open_live(dev, MAX_PACKET_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Unable to open device %s: %s\n", dev, errbuf);
        return 1;
    }

    // Compile the filter expression
    if (pcap_compile(handle, &fp, filter_exp, 0, net) == -1) {
        fprintf(stderr, "Unable to compile filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 1;
    }

    // Set the compiled filter
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Unable to set filter: %s\n", pcap_geterr(handle));
        return 1;
    }

    // Capture packets in a loop
    pcap_loop(handle, 10, packet_handler, NULL); // Captures 10 packets

    // Close the session
    pcap_freecode(&fp);
    pcap_close(handle);

    printf("Packet capturing done.\n");
    return 0;
}