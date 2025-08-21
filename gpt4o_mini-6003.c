//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <netinet/ether.h>

// Callback function to process captured packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ethhdr *eth = (struct ethhdr *)packet;
    
    // Print the packet length and time
    printf("Packet Length: %d bytes\n", header->len);
    printf("Captured Time: %ld.%ld seconds\n", header->ts.tv_sec, header->ts.tv_usec);

    // Check for IP packets (EtherType = 0x0800)
    if(ntohs(eth->h_proto) == ETH_P_IP) {
        printf("IP Packet Captured.\n");
        struct iphdr *ip = (struct iphdr *)(packet + sizeof(struct ethhdr));
        
        // Print the source and destination IP addresses
        struct in_addr src_addr, dest_addr;
        src_addr.s_addr = ip->saddr;
        dest_addr.s_addr = ip->daddr;
        printf("Source IP: %s\n", inet_ntoa(src_addr));
        printf("Destination IP: %s\n", inet_ntoa(dest_addr));
    
        // Optional: Process TCP or UDP packets
        if (ip->protocol == IPPROTO_TCP) {
            struct tcphdr *tcp = (struct tcphdr *)(packet + sizeof(struct ethhdr) + sizeof(struct iphdr));
            printf("TCP Packet! Source Port: %d, Dest Port: %d\n", ntohs(tcp->source), ntohs(tcp->dest));
        } else if (ip->protocol == IPPROTO_UDP) {
            struct udphdr *udp = (struct udphdr *)(packet + sizeof(struct ethhdr) + sizeof(struct iphdr));
            printf("UDP Packet! Source Port: %d, Dest Port: %d\n", ntohs(udp->source), ntohs(udp->dest));
        } else {
            printf("Other Protocol (%d) Packet Captured.\n", ip->protocol);
        }
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    char *dev; // Device to capture packets from
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle; // pcap handler
    struct bpf_program fp; // Compiled filter program
    char filter_exp[] = "ip"; // Filter to capture IP packets only

    // Find a device to capture from
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Could not find device: %s\n", errbuf);
        return EXIT_FAILURE;
    }
    printf("Using device: %s\n", dev);

    // Open the device for packet capture. Set promiscuous mode to capture all packets.
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Compile the filter expression
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not compile filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Apply the compiled filter
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not set filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Capture packets indefinitely and call packet_handler for each captured packet
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleaning up
    pcap_freecode(&fp); // Free the compiled filter
    pcap_close(handle); // Close the pcap handle
    return EXIT_SUCCESS;
}