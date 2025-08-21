//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define BUFFER_SIZE 65536

// A spectral dance of the captured packet
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    struct tcphdr *tcp_header;

    // The ephemeral waltz of packet details
    ip_header = (struct ip *)(packet + 14); // Skipping Ethernet header

    // Enigmatic TCP: The chorus of ports 
    if (ip_header->ip_p == IPPROTO_TCP) {
        tcp_header = (struct tcphdr *)(packet + 14 + (ip_header->ip_hl * 4));

        printf("Packet Capture:\n");
        printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
        printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
        printf("Source Port: %d\n", ntohs(tcp_header->source));
        printf("Destination Port: %d\n", ntohs(tcp_header->dest));
        printf("TCP Flags: ");
        
        // The dance of flags—SYN, ACK, FIN 
        if (tcp_header->syn) printf("SYN ");
        if (tcp_header->ack) printf("ACK ");
        if (tcp_header->fin) printf("FIN ");
        if (tcp_header->rst) printf("RST ");
        if (tcp_header->psh) printf("PSH ");
        if (tcp_header->urg) printf("URG ");
        printf("\n\n");
    } else {
        printf("Non-TCP Packet captured, protocol not processed yet.\n\n");
    }
}

int main(int argc, char *argv[]) {
    char *dev;                  // The mystical network device
    char errbuf[PCAP_ERRBUF_SIZE]; // The sorcerer's tome for errors
    pcap_t *handle;            // The conduit of packet enchantments

    // The kernel's IP interface, a veil over enchanted devices
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Could not find device: %s\n", errbuf);
        return EXIT_FAILURE;
    }
    printf("Using device: %s\n\n", dev);

    // The incantation of packet capturing 
    handle = pcap_open_live(dev, BUFFER_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // The summoning of packets: A vivid tapestry of data
    pcap_loop(handle, 0, packet_handler, NULL);

    // The concluding verses of the network symphony
    pcap_close(handle);
    return EXIT_SUCCESS;
}