//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netinet/ether.h>
#include <pcap.h>

#define SIZE_ETHERNET 14

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ether_header *ethernet_header;
    struct ip *ip_header;
    struct tcphdr *tcp_header;
    struct udphdr *udp_header;
    
    // Increment the counter for every captured packet
    static int packet_count = 0;
    packet_count++;
    
    // Define the Ethernet header
    ethernet_header = (struct ether_header *) packet;

    // Print the source and destination MAC addresses
    printf("Packet #%d\n", packet_count);
    printf("Source MAC: %s\n", ether_ntoa((struct ether_addr *)&ethernet_header->ether_shost));
    printf("Destination MAC: %s\n", ether_ntoa((struct ether_addr *)&ethernet_header->ether_dhost));
    
    // Check if the packet is an IP Packet
    if(ntohs(ethernet_header->ether_type) == ETHERTYPE_IP) {
        ip_header = (struct ip *)(packet + SIZE_ETHERNET);
        printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
        printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));

        // Determine the protocol type
        switch (ip_header->ip_p) {
            case IPPROTO_TCP:
                tcp_header = (struct tcphdr *)(packet + SIZE_ETHERNET + sizeof(struct ip));
                printf("Protocol: TCP\n");
                printf("Source Port: %d\n", ntohs(tcp_header->source));
                printf("Destination Port: %d\n", ntohs(tcp_header->dest));
                break;
            case IPPROTO_UDP:
                udp_header = (struct udphdr *)(packet + SIZE_ETHERNET + sizeof(struct ip));
                printf("Protocol: UDP\n");
                printf("Source Port: %d\n", ntohs(udp_header->source));
                printf("Destination Port: %d\n", ntohs(udp_header->dest));
                break;
            default:
                printf("Protocol: Other (%d)\n", ip_header->ip_p);
                break;
        }
    } else {
        printf("Non-IP Packet\n");
    }
    
    printf("\n");  // Adding space for clarity
}

int main(int argc, char **argv) {
    char *dev;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Check for the device name argument
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }
    
    dev = argv[1];
    
    // Open the device for packet capture
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2;
    }
    
    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);
    
    // Close the packet capture handle
    pcap_close(handle);
    return 0;
}