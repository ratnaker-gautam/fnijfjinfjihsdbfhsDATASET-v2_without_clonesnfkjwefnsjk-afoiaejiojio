//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <time.h>

#define SNAP_LEN 1518  // Max bytes to capture per packet

// Declaration of our packet processing function
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);

// The enchanted main function
int main(int argc, char *argv[]) {
    char *dev;                       // Device to capture from
    char errbuf[PCAP_ERRBUF_SIZE];  // Buffer for error messages
    pcap_t *handle;                 // Session handle
    struct bpf_program fp;           // Compiled filter
    char filter_exp[] = "tcp";      // Filter expression for TCP packets

    // Seek the enchanted device, the portal to the network
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Device not found: %s\n", errbuf);
        return EXIT_FAILURE;
    }
    printf("Using device: %s\n", dev);

    // Open the device for packet capture
    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Set the packet filter so we capture only TCP packets
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // With our net hooks set, the packet capturing begins
    printf("Capturing TCP packets... Press Ctrl+C to stop.\n");

    // Start the packet capturing loop
    pcap_loop(handle, 0, packet_handler, NULL);

    // Unreachable code unless we break from capturing
    pcap_freecode(&fp);
    pcap_close(handle);
    return EXIT_SUCCESS;
}

// The mystical function that handles each captured packet
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_hdr;              // Pointer to the IP header
    struct tcphdr *tcp_hdr;         // Pointer to the TCP header

    // Get the IP header from packet (assuming Ethernet header is present)
    ip_hdr = (struct ip*)(packet + 14); // Ethernet header is 14 bytes
    tcp_hdr = (struct tcphdr*)(packet + 14 + (ip_hdr->ip_hl * 4)); // IP header variable length

    // Print the captured packet details
    printf("Packet captured at: %s", ctime((const time_t*)&header->ts.tv_sec)); // Print time
    printf("Source IP: %s\n", inet_ntoa(ip_hdr->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(ip_hdr->ip_dst));
    printf("Source Port: %d\n", ntohs(tcp_hdr->source));
    printf("Destination Port: %d\n", ntohs(tcp_hdr->dest));
    printf("---\n");

    // For fun, we can add a little twist
    printf("Captured a packet filled with TCP magic! 🎩✨\n\n");
}