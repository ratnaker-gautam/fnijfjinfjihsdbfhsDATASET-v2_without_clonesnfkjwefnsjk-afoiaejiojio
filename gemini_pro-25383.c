//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: lively
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <net/ethernet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>

// Structure to store packet information
typedef struct packet_info {
    struct pcap_pkthdr header;
    const u_char *data;
} packet_info;

// Function to print packet information
void print_packet_info(packet_info *packet) {
    struct ether_header *eth_header = (struct ether_header *)packet->data;
    struct ip *ip_header = (struct ip *)(packet->data + sizeof(struct ether_header));
    struct tcphdr *tcp_header = (struct tcphdr *)(packet->data + sizeof(struct ether_header) + sizeof(struct ip));
    struct udphdr *udp_header = (struct udphdr *)(packet->data + sizeof(struct ether_header) + sizeof(struct ip));

    printf("================================================================================\n");
    printf("Packet length: %d bytes\n", packet->header.len);
    printf("Capture time: %s\n", ctime((const time_t *)&packet->header.ts.tv_sec));
    printf("Source MAC address: %02X:%02X:%02X:%02X:%02X:%02X\n",
        eth_header->ether_shost[0], eth_header->ether_shost[1],
        eth_header->ether_shost[2], eth_header->ether_shost[3],
        eth_header->ether_shost[4], eth_header->ether_shost[5]);
    printf("Destination MAC address: %02X:%02X:%02X:%02X:%02X:%02X\n",
        eth_header->ether_dhost[0], eth_header->ether_dhost[1],
        eth_header->ether_dhost[2], eth_header->ether_dhost[3],
        eth_header->ether_dhost[4], eth_header->ether_dhost[5]);
    printf("EtherType: %04X\n", ntohs(eth_header->ether_type));

    if (ntohs(eth_header->ether_type) == ETHERTYPE_IP) {
        printf("Source IP address: %s\n", inet_ntoa(ip_header->ip_src));
        printf("Destination IP address: %s\n", inet_ntoa(ip_header->ip_dst));

        switch (ip_header->ip_p) {
            case IPPROTO_TCP:
                printf("Transport protocol: TCP\n");
                printf("Source port: %d\n", ntohs(tcp_header->th_sport));
                printf("Destination port: %d\n", ntohs(tcp_header->th_dport));
                break;
            case IPPROTO_UDP:
                printf("Transport protocol: UDP\n");
                printf("Source port: %d\n", ntohs(udp_header->uh_sport));
                printf("Destination port: %d\n", ntohs(udp_header->uh_dport));
                break;
            default:
                printf("Unknown transport protocol: %d\n", ip_header->ip_p);
                break;
        }
    } else {
        printf("Unknown EtherType: %04X\n", ntohs(eth_header->ether_type));
    }
}

// Function to handle packets
void handle_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *data) {
    packet_info *packet = (packet_info *)malloc(sizeof(packet_info));
    packet->header = *header;
    packet->data = data;

    print_packet_info(packet);

    free(packet);
}

// Main function
int main() {
    char *device = "en0";
    char *filter = "tcp port 80";
    int snaplen = 1024;
    int promisc = 1;
    int timeout = 1000;

    pcap_t *handle = pcap_open_live(device, snaplen, promisc, timeout, NULL);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    if (pcap_compile(handle, &filter, 1, 0, NULL) == -1) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    pcap_loop(handle, -1, handle_packet, NULL);

    pcap_close(handle);

    return EXIT_SUCCESS;
}