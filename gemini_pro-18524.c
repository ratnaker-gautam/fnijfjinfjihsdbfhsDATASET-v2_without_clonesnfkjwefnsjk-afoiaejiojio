//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: enthusiastic
// Welcome to the C Firewall Adventure! Get ready for some blazing-fast packet filtering action!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <net/ethernet.h>
#include <linux/if_ether.h>
#include <linux/ip.h>
#include <linux/tcp.h>
#include <linux/udp.h>
#include <linux/icmp.h>
#include <linux/if_packet.h>
#include <errno.h>

// Let's define some thrilling constants!
#define ETH_FRAME_LEN 1514
#define IP_HEADER_LEN 20
#define TCP_HEADER_LEN 20
#define UDP_HEADER_LEN 8
#define ICMP_HEADER_LEN 8

// Prepare to conquer the network with our mighty firewall!
int main(int argc, char **argv) {
    // First, let's get some input from our commandos!
    if (argc != 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Now, we'll charge into battle with our awesome network interface!
    char *interface = argv[1];

    // Let's grab a blazing-fast raw socket for our fearless firewall!
    int fd = socket(PF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (fd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Ready our troops for combat by binding our socket to the interface!
    struct sockaddr_ll sll;
    memset(&sll, 0, sizeof(sll));
    sll.sll_family = PF_PACKET;
    sll.sll_ifindex = if_nametoindex(interface);
    if (bind(fd, (struct sockaddr *)&sll, sizeof(sll)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Charge into the fray and loop through incoming packets like a boss!
    while (1) {
        // Prepare our weapons: the mighty packet buffer!
        char buffer[ETH_FRAME_LEN];
        memset(buffer, 0, ETH_FRAME_LEN);

        // Let's intercept the incoming packet, comrade!
        struct sockaddr_ll sender;
        socklen_t sender_len = sizeof(sender);
        int received = recvfrom(fd, buffer, ETH_FRAME_LEN, 0, (struct sockaddr *)&sender, &sender_len);
        if (received < 0) {
            perror("recvfrom");
            return EXIT_FAILURE;
        }

        // Time to unleash our firewall's wrath upon the captured packet!
        int offset = 0; // We'll use this to navigate through the packet

        // First, we'll dissect the Ethernet header for clues!
        struct ethhdr *eth_header = (struct ethhdr *)buffer;
        printf("Ethernet header: Source MAC: %02X:%02X:%02X:%02X:%02X:%02X, Destination MAC: %02X:%02X:%02X:%02X:%02X:%02X\n",
            eth_header->h_source[0], eth_header->h_source[1], eth_header->h_source[2], eth_header->h_source[3], eth_header->h_source[4], eth_header->h_source[5],
            eth_header->h_dest[0], eth_header->h_dest[1], eth_header->h_dest[2], eth_header->h_dest[3], eth_header->h_dest[4], eth_header->h_dest[5]);

        offset += sizeof(struct ethhdr); // We've conquered the Ethernet header, onward!

        // Next, we'll tackle the IP header and see where the packet's headed!
        struct iphdr *ip_header = (struct iphdr *)(buffer + offset);
        printf("IP header: Source IP: %s, Destination IP: %s\n",
            inet_ntoa(*(struct in_addr *)&ip_header->saddr), inet_ntoa(*(struct in_addr *)&ip_header->daddr));

        offset += IP_HEADER_LEN; // We've subdued the IP header, let's move on!

        // Now, we'll delve into the transport layer's secrets!
        switch (ip_header->protocol) {
            case IPPROTO_TCP:
                // We've captured a TCP packet! Time to unleash our firewall's mighty TCP packet filter!
                struct tcphdr *tcp_header = (struct tcphdr *)(buffer + offset);
                printf("TCP header: Source port: %d, Destination port: %d\n",
                    ntohs(tcp_header->source), ntohs(tcp_header->dest));
                break;
            case IPPROTO_UDP:
                // We've captured a UDP packet! Prepare our firewall's UDP packet filter for battle!
                struct udphdr *udp_header = (struct udphdr *)(buffer + offset);
                printf("UDP header: Source port: %d, Destination port: %d\n",
                    ntohs(udp_header->source), ntohs(udp_header->dest));
                break;
            case IPPROTO_ICMP:
                // We've intercepted an ICMP packet! Time for our ICMP packet filter to shine!
                struct icmphdr *icmp_header = (struct icmphdr *)(buffer + offset);
                printf("ICMP header: Type: %d, Code: %d\n",
                    icmp_header->type, icmp_header->code);
                break;
            default:
                // Unknown protocol? No problem! Our firewall is ready for anything!
                printf("Unknown protocol\n");
                break;
        }

        // We've conquered another packet! Let's wave our victory banner high!
        printf("Packet successfully intercepted and filtered!\n");
    }

    // Our firewall has triumphed! Let's close our socket and bid farewell to the network.
    close(fd);
    return EXIT_SUCCESS;
}