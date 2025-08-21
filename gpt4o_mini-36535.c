//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netinet/ether.h>
#include <string.h>
#include <time.h>

#define SNAP_LEN 1518  // Number of bytes to capture
#define SIZE_ETHERNET 14

// A function to print packet datatypes
void printPacketInfo(const struct pcap_pkthdr *header, const u_char *packet) {
    struct ether_header *eth_header;
    const struct ip *ip_header;
    const struct tcphdr *tcp_header;
    const struct udphdr *udp_header;
    
    eth_header = (struct ether_header*) packet;

    // Print the Ethernet header information
    printf("Ethernet Source: %s\n", ether_ntoa((struct ether_addr*)eth_header->ether_shost));
    printf("Ethernet Destination: %s\n", ether_ntoa((struct ether_addr*)eth_header->ether_dhost));

    // Check for IP header
    ip_header = (struct ip*)(packet + SIZE_ETHERNET);
    if (ntohs(eth_header->ether_type) == ETHERTYPE_IP) {
        printf("IP Source: %s\n", inet_ntoa(ip_header->ip_src));
        printf("IP Destination: %s\n", inet_ntoa(ip_header->ip_dst));
        
        // Check for TCP header
        if (ip_header->ip_p == IPPROTO_TCP) {
            tcp_header = (struct tcphdr*)(packet + SIZE_ETHERNET + sizeof(struct ip));
            printf("TCP Source Port: %u\n", ntohs(tcp_header->th_sport));
            printf("TCP Destination Port: %u\n", ntohs(tcp_header->th_dport));
        }
        
        // Check for UDP header
        else if (ip_header->ip_p == IPPROTO_UDP) {
            udp_header = (struct udphdr*)(packet + SIZE_ETHERNET + sizeof(struct ip));
            printf("UDP Source Port: %u\n", ntohs(udp_header->uh_sport));
            printf("UDP Destination Port: %u\n", ntohs(udp_header->uh_dport));
        }
    }
    printf("Packet Length: %d\n", header->len);
    printf("---------------------------------------------\n");
}

// Packet capturing function
void packetHandler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printPacketInfo(header, packet);
}

// Main function
int main(int argc, char *argv[]) {
    char *dev;  // Device to sniff on
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle; // Packet capture handle
    struct bpf_program fp; // Compiled filter program (expression)
    char filter_exp[] = "ip"; // Filter expression
    bpf_u_int32 net; // IP address of the device

    // Check for device argument or use default device
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Device not found: %s\n", errbuf);
        return 1;
    }

    // Open the device for sniffing packets
    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2;
    }

    // Compile the filter expression
    if (pcap_compile(handle, &fp, filter_exp, 0, net) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 2;
    }

    // Set the compiled filter
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 2;
    }

    // Start the packet capturing
    printf("Listening on %s...\n", dev);
    pcap_loop(handle, 10, packetHandler, NULL); // Capture 10 packets

    // Cleanup
    pcap_freecode(&fp);
    pcap_close(handle);
    printf("Capture complete\n");

    return 0;
}