//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>

void packetHandler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    (void)args; // Just to avoid unused parameter warning

    struct ip *ip_header = (struct ip *)(packet + 14); // Ethernet header is 14 bytes
    int size_ip = ip_header->ip_hl * 4; // IP header length

    if (size_ip < 20) {
        fprintf(stderr, "Invalid IP header length: %u\n", size_ip);
        return;
    }

    printf("Packet captured:\n");
    printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
    printf("Protocol: %u\n", ip_header->ip_p);
    printf("\n");

    // If TCP or UDP, we can further inspect
    if (ip_header->ip_p == IPPROTO_TCP) {
        struct tcphdr *tcp_header = (struct tcphdr *)(packet + 14 + size_ip);
        printf("TCP Packet - Source Port: %u, Destination Port: %u\n", ntohs(tcp_header->source), ntohs(tcp_header->dest));
    } else if (ip_header->ip_p == IPPROTO_UDP) {
        struct udphdr *udp_header = (struct udphdr *)(packet + 14 + size_ip);
        printf("UDP Packet - Source Port: %u, Destination Port: %u\n", ntohs(udp_header->source), ntohs(udp_header->dest));
    } else {
        printf("Non-TCP/UDP packet captured, protocol type: %u\n", ip_header->ip_p);
    }
    printf("------------------------\n");
}

int main(int argc, char *argv[]) {
    char *dev;               // The device to sniff on
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle;         // Session handle

    // Check for a device name
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    dev = argv[1];

    // Open the device for capturing
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    printf("Listening on %s...\n", dev);

    // Start capturing packets
    pcap_loop(handle, 0, packetHandler, NULL);

    // Close the session
    pcap_close(handle);
    return EXIT_SUCCESS;
}