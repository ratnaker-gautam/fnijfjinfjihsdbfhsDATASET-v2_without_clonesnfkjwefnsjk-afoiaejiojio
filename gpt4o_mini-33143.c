//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <netinet/ether.h>
#include <string.h>

// Function to print packet information
void print_packet_info(const struct pcap_pkthdr *header, const u_char *packet) {
    struct ether_header *eth_header = (struct ether_header *) packet;
    u_int16_t eth_type = ntohs(eth_header->ether_type);
    
    printf("Packet Length: %d Bytes\n", header->len);
    
    // Check if it's an IP frame
    if (eth_type == ETHERTYPE_IP) {
        struct ip *ip_header = (struct ip *)(packet + sizeof(struct ether_header));
        char source_ip[INET_ADDRSTRLEN];
        char dest_ip[INET_ADDRSTRLEN];
        
        inet_ntop(AF_INET, &ip_header->ip_src, source_ip, INET_ADDRSTRLEN);
        inet_ntop(AF_INET, &ip_header->ip_dst, dest_ip, INET_ADDRSTRLEN);
        
        printf("\tSource IP: %s\n", source_ip);
        printf("\tDestination IP: %s\n", dest_ip);
        
        // Further check for UDP or TCP protocol
        if (ip_header->ip_p == IPPROTO_TCP) {
            struct tcphdr *tcp_header = (struct tcphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));
            printf("\tProtocol: TCP\n");
            printf("\tSource Port: %u\n", ntohs(tcp_header->source));
            printf("\tDestination Port: %u\n", ntohs(tcp_header->dest));
        } else if (ip_header->ip_p == IPPROTO_UDP) {
            struct udphdr *udp_header = (struct udphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));
            printf("\tProtocol: UDP\n");
            printf("\tSource Port: %u\n", ntohs(udp_header->source));
            printf("\tDestination Port: %u\n", ntohs(udp_header->dest));
        }
    } else {
        printf("\tNot an IP packet, skipped...\n");
    }
    printf("\n");
}

// Packet handler function
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("\nCaptured Packet:\n");
    print_packet_info(header, packet);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *interface = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    
    pcap_t *handle = pcap_open_live(interface, BUFSIZ, 1, 1000, errbuf);
    
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", interface, errbuf);
        return EXIT_FAILURE;
    }
    
    printf("Listening on interface: %s\n", interface);
    
    pcap_loop(handle, 0, packet_handler, NULL);
    
    pcap_close(handle);
    return EXIT_SUCCESS;
}