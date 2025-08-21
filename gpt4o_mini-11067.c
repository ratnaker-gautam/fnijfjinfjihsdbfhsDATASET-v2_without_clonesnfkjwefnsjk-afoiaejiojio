//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

#define PACKET_COUNT 10

// Callback function for packet processing
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    // Extract IP header
    struct iphdr *ip_header = (struct iphdr *)(packet + 14);
    struct udphdr *udp_header = (struct udphdr *)(packet + 14 + ip_header->ihl * 4);
    
    // Convert source and destination IP addresses to string format
    char src_ip[INET_ADDRSTRLEN];
    char dst_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &ip_header->saddr, src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &ip_header->daddr, dst_ip, INET_ADDRSTRLEN);

    // Print the details of the packet
    printf("Packet captured: \n");
    printf("\tSource IP: %s\n", src_ip);
    printf("\tDestination IP: %s\n", dst_ip);
    printf("\tProtocol: UDP\n");
    printf("\tSource Port: %d\n", ntohs(udp_header->source));
    printf("\tDestination Port: %d\n", ntohs(udp_header->dest));
    printf("\tPacket Length: %d bytes\n", header->len);
    printf("----------------------------------------------------\n");
}

int main(int argc, char *argv[]) {
    // Variables for capturing packets
    char *dev;                   // Network device 
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle;             // Handle for pcap library
    struct bpf_program filter;   // Compiled filter program
    char *filter_exp = "udp";    // Filter expression
    bpf_u_int32 net;             // Network address
    bpf_u_int32 mask;            // Network mask

    // Find a device to capture packets on
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Unable to find a device: %s\n", errbuf);
        return EXIT_FAILURE;
    }
    printf("Using device: %s\n", dev);

    // Get the network address and mask for the device
    if (pcap_lookupnet(dev, &net, &mask, errbuf) == -1) {
        fprintf(stderr, "Error obtaining network info for device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Open the device for packet capture
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Unable to open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Compile the filter expression
    if (pcap_compile(handle, &filter, filter_exp, 0, net) == -1) {
        fprintf(stderr, "Couldn't parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Apply the compiled filter to the packet capture
    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "Couldn't install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Start capturing packets
    printf("Starting packet capture...\n");
    pcap_loop(handle, PACKET_COUNT, packet_handler, NULL);
    
    // Cleanup
    pcap_freecode(&filter);
    pcap_close(handle);
  
    return EXIT_SUCCESS;
}