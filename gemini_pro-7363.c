//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>
#include <net/ethernet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>

// Packet capture callback function
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ether_header *eth_header;
    struct ip *ip_header;
    struct tcphdr *tcp_header;
    struct udphdr *udp_header;

    // Parse the Ethernet header
    eth_header = (struct ether_header *)packet;

    // Parse the IP header
    ip_header = (struct ip *)(packet + sizeof(struct ether_header));

    // Parse the TCP/UDP header
    tcp_header = (struct tcphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));
    udp_header = (struct udphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));

    // Print the packet information
    printf("Packet capture time: %s\n", ctime((const time_t *)&header->ts.tv_sec));
    printf("Source MAC address: %02X:%02X:%02X:%02X:%02X:%02X\n",
            eth_header->ether_shost[0], eth_header->ether_shost[1], eth_header->ether_shost[2],
            eth_header->ether_shost[3], eth_header->ether_shost[4], eth_header->ether_shost[5]);
    printf("Destination MAC address: %02X:%02X:%02X:%02X:%02X:%02X\n",
            eth_header->ether_dhost[0], eth_header->ether_dhost[1], eth_header->ether_dhost[2],
            eth_header->ether_dhost[3], eth_header->ether_dhost[4], eth_header->ether_dhost[5]);
    printf("Source IP address: %s\n", inet_ntoa(ip_header->ip_src));
    printf("Destination IP address: %s\n", inet_ntoa(ip_header->ip_dst));
    printf("Protocol: %s\n", ip_header->ip_p == IPPROTO_TCP ? "TCP" : "UDP");

    if (ip_header->ip_p == IPPROTO_TCP) {
        printf("Source port: %d\n", ntohs(tcp_header->source));
        printf("Destination port: %d\n", ntohs(tcp_header->dest));
    } else if (ip_header->ip_p == IPPROTO_UDP) {
        printf("Source port: %d\n", ntohs(udp_header->source));
        printf("Destination port: %d\n", ntohs(udp_header->dest));
    }

    printf("Packet length: %d bytes\n\n", header->len);
}

int main() {
    char *device_name;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program fp;
    char filter_exp[] = "port 80";
    int num_packets = 10;

    // Get the device name
    device_name = pcap_lookupdev(errbuf);
    if (device_name == NULL) {
        fprintf(stderr, "Error getting device name: %s\n", errbuf);
        return -1;
    }

    // Open the device
    handle = pcap_open_live(device_name, 65535, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        return -1;
    }

    // Compile the filter expression
    if (pcap_compile(handle, &fp, filter_exp, 0, 0) == -1) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        return -1;
    }

    // Set the filter
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        return -1;
    }

    // Capture packets
    pcap_loop(handle, num_packets, packet_handler, NULL);

    // Close the device
    pcap_close(handle);

    return 0;
}