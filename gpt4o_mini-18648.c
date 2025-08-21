//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: expert-level
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <errno.h>

#define SNAP_LEN 1518  // Max bytes to capture per packet
#define PROMISCUOUS 1  // Promiscuous mode on
#define NON_PROMISCUOUS 0  // Non-promiscuous mode
#define TIMEOUT 1000  // Timeout in milliseconds

// Packet capture callback function
void packet_capture_callback(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14);  // Ethernet header is 14 bytes
    struct tcphdr *tcp_header = (struct tcphdr *)(packet + 14 + (ip_header->ip_hl * 4));

    // Output basic details about the captured packet
    printf("Received a packet:\n");
    printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
    printf("Protocol: %d\n", ip_header->ip_p);
    printf("Packet length: %d bytes\n", header->len);
    
    // If TCP, print source and destination port
    if (ip_header->ip_p == IPPROTO_TCP) {
        printf("Source Port: %d\n", ntohs(tcp_header->th_sport));
        printf("Destination Port: %d\n", ntohs(tcp_header->th_dport));
    }

    printf("--------------------------------------------------\n");
}

int main(int argc, char *argv[]) {
    char *dev;                    // Device to capture packets from
    char errbuf[PCAP_ERRBUF_SIZE]; // Buffer for error messages
    pcap_t *handle;              // Handle for the packet capture
    struct bpf_program fp;        // Compiled filter
    char filter_exp[] = "tcp";    // Filter expression

    // Step 1: Find a device to capture packets
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Error finding device: %s\n", errbuf);
        return EXIT_FAILURE;
    }
    printf("Using device: %s\n", dev);

    // Step 2: Open the device for capturing
    handle = pcap_open_live(dev, SNAP_LEN, PROMISCUOUS, TIMEOUT, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Step 3: Compile and apply the filter
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Step 4: Start the packet capture loop
    printf("Starting packet capture...\n");
    pcap_loop(handle, 0, packet_capture_callback, NULL);

    // Cleanup
    pcap_freecode(&fp);
    pcap_close(handle);
    
    return EXIT_SUCCESS;
}