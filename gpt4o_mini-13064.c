//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netinet/ether.h>

// Function to handle the captured packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ether_header *eth_hdr = (struct ether_header *) packet;
    struct ip *ip_hdr = (struct ip *)(packet + sizeof(struct ether_header));

    // Detect Ethernet frame type
    printf("Captured a packet \n");

    // Print Ethernet source and destination addresses
    printf("Source MAC: %s\n", ether_ntoa((struct ether_addr *)eth_hdr->ether_shost));
    printf("Dest MAC: %s\n", ether_ntoa((struct ether_addr *)eth_hdr->ether_dhost));

    // Process IP packets
    if (ntohs(eth_hdr->ether_type) == ETHERTYPE_IP) {
        printf("Protocol: IP\n");
        printf("Source IP: %s\n", inet_ntoa(ip_hdr->ip_src));
        printf("Destination IP: %s\n", inet_ntoa(ip_hdr->ip_dst));

        // Print transport layer for TCP or UDP
        if (ip_hdr->ip_p == IPPROTO_TCP) {
            struct tcphdr *tcp_hdr = (struct tcphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));
            printf("Transport Protocol: TCP\n");
            printf("Source Port: %d\n", ntohs(tcp_hdr->th_sport));
            printf("Destination Port: %d\n", ntohs(tcp_hdr->th_dport));
        } else if (ip_hdr->ip_p == IPPROTO_UDP) {
            struct udphdr *udp_hdr = (struct udphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));
            printf("Transport Protocol: UDP\n");
            printf("Source Port: %d\n", ntohs(udp_hdr->uh_sport));
            printf("Destination Port: %d\n", ntohs(udp_hdr->uh_dport));
        }
    } else {
        printf("Ethernet Type: Unknown (not IP)\n");
    }
    printf("\n");
}

// Main function for the packet sniffer
int main(int argc, char *argv[]) {
    char *device, errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Check if a device is provided as an argument
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    device = argv[1];

    // Open the device for packet capturing
    handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        return EXIT_FAILURE;
    }

    // Set a filter to capture only TCP and UDP packets
    struct bpf_program fp;
    if (pcap_compile(handle, &fp, "tcp or udp", 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Start the packet capture loop
    printf("Listening on %s...\n", device);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_freecode(&fp);
    pcap_close(handle);
    return EXIT_SUCCESS;
}