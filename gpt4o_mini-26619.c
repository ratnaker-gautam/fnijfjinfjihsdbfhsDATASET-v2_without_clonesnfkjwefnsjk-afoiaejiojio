//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <string.h>

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14); // Skip Ethernet header
    struct udphdr *udp_header = (struct udphdr *)(packet + 14 + (ip_header->ip_hl * 4)); // Skip IP header

    // Get source and destination IP addresses
    char src_ip[INET_ADDRSTRLEN];
    char dst_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &ip_header->ip_src, src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &ip_header->ip_dst, dst_ip, INET_ADDRSTRLEN);

    // Print packet information
    printf("🎉 Packet Captured! 🎉\n");
    printf("Time: %s", ctime((const time_t *)&header->ts.tv_sec));
    printf("Source IP: %s\n", src_ip);
    printf("Destination IP: %s\n", dst_ip);
    printf("Protocol: UDP\n");
    printf("Source Port: %d\n", ntohs(udp_header->source));
    printf("Destination Port: %d\n", ntohs(udp_header->dest));
    printf("Packet Length: %d bytes\n", header->len);
    printf("---------------------------------------------\n");
}

int main() {
    char *dev;              // The device to capture packets on
    char errbuf[PCAP_ERRBUF_SIZE]; // For error messages
    pcap_t *handle;        // Packet capture handle

    // Get the first device available
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Can't find a device: %s\n", errbuf);
        return EXIT_FAILURE;
    }
    
    printf("🌟 Using device: %s 🌟\n", dev);

    // Open the capture device
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Set a filter for UDP packets
    struct bpf_program fp; // Holds the compiled filter
    char filter_exp[] = "udp"; // Filter expression
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }
    
    // Set the filter
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    printf("🌈 Capturing packets... Press Ctrl+C to stop. 🌈\n");

    // Start the packet capture loop
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the capture handle
    pcap_freecode(&fp);
    pcap_close(handle);
    printf("🎊 Capturing finished! 🎊\n");

    return EXIT_SUCCESS;
}