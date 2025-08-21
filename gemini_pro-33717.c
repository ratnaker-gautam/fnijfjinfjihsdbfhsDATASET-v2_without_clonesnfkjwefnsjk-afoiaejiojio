//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: scalable
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netinet/in.h>
#include <net/ethernet.h>
#include <pthread.h>

// Define the maximum number of packets to capture
#define MAX_PACKETS 1000

// Define the packet capture callback function
void packet_callback(u_char *args, const struct pcap_pkthdr *header, const u_char *packet)
{
    // Get the IP header
    const struct ip *ip_header = (const struct ip *)(packet + sizeof(struct ether_header));

    // Get the transport layer header
    const struct tcphdr *tcp_header = (const struct tcphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));
    const struct udphdr *udp_header = (const struct udphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));

    // Print the packet information
    printf("Packet received: %zd bytes\n", header->len);
    printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));

    // Check the transport layer protocol
    if (ip_header->ip_p == IPPROTO_TCP) {
        printf("Transport layer protocol: TCP\n");
        printf("Source port: %d\n", ntohs(tcp_header->source));
        printf("Destination port: %d\n", ntohs(tcp_header->dest));
    } else if (ip_header->ip_p == IPPROTO_UDP) {
        printf("Transport layer protocol: UDP\n");
        printf("Source port: %d\n", ntohs(udp_header->source));
        printf("Destination port: %d\n", ntohs(udp_header->dest));
    } else {
        printf("Unknown transport layer protocol\n");
    }

    printf("\n");
}

int main(int argc, char *argv[])
{
    // Check the command line arguments
    if (argc < 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Get the network interface
    char *interface = argv[1];

    // Open the network device for packet capture
    pcap_t *handle = pcap_open_live(interface, BUFSIZ, 1, 1000, NULL);
    if (handle == NULL) {
        fprintf(stderr, "Error opening network device: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Set the packet capture filter
    struct bpf_program filter;
    char filter_string[] = "tcp and port 80";
    if (pcap_compile(handle, &filter, filter_string, 1, 0) == -1) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }
    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Start the packet capture loop
    pcap_loop(handle, MAX_PACKETS, packet_callback, NULL);

    // Close the network device
    pcap_close(handle);

    return EXIT_SUCCESS;
}