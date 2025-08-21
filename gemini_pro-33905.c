//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <net/if.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/ip_icmp.h>
#include <netinet/udp.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <linux/if_ether.h>
#include <linux/if_packet.h>
#include <time.h>

#define ETH_HDRLEN 14
#define IP_HDRLEN 20
#define UDP_HDRLEN 8
#define ICMP_HDRLEN 8

// Get interface index and MAC address
int get_if_info(char *ifname, int *ifindex, unsigned char *mac)
{
    struct ifreq ifr;

    // Open a socket
    int sock = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (sock < 0) {
        perror("socket");
        return -1;
    }

    // Get interface index
    strcpy(ifr.ifr_name, ifname);
    if (ioctl(sock, SIOCGIFINDEX, &ifr) < 0) {
        perror("ioctl(SIOCGIFINDEX)");
        close(sock);
        return -1;
    }
    *ifindex = ifr.ifr_ifindex;

    // Get MAC address
    if (ioctl(sock, SIOCGIFHWADDR, &ifr) < 0) {
        perror("ioctl(SIOCGIFHWADDR)");
        close(sock);
        return -1;
    }
    memcpy(mac, ifr.ifr_hwaddr.sa_data, ETH_ALEN);

    // Close the socket
    close(sock);

    return 0;
}

// Send a UDP packet
int send_udp_packet(int sock, struct sockaddr_ll *to, unsigned char *mac, int ifindex, char *msg)
{
    // Create a UDP packet
    struct udphdr udp;
    udp.source = htons(5000);
    udp.dest = htons(5001);
    udp.len = htons(strlen(msg) + UDP_HDRLEN);
    udp.check = 0;  // Leave checksum calculation to the kernel

    // Create an IP packet
    struct iphdr ip;
    ip.ihl = 5;
    ip.version = 4;
    ip.tos = 0;
    ip.tot_len = htons(IP_HDRLEN + UDP_HDRLEN + strlen(msg));
    ip.id = htons(0);
    ip.frag_off = 0;
    ip.ttl = 64;
    ip.protocol = IPPROTO_UDP;
    ip.check = 0;  // Leave checksum calculation to the kernel
    ip.saddr = inet_addr("192.168.1.1");
    ip.daddr = inet_addr("192.168.1.2");

    // Create an Ethernet header
    struct ethhdr eth;
    memcpy(eth.h_dest, mac, ETH_ALEN);
    memcpy(eth.h_source, to->sll_addr, ETH_ALEN);
    eth.h_proto = htons(ETH_P_IP);

    // Assemble the packet
    char packet[ETH_HDRLEN + IP_HDRLEN + UDP_HDRLEN + strlen(msg)];
    memcpy(packet, &eth, ETH_HDRLEN);
    memcpy(packet + ETH_HDRLEN, &ip, IP_HDRLEN);
    memcpy(packet + ETH_HDRLEN + IP_HDRLEN, &udp, UDP_HDRLEN);
    memcpy(packet + ETH_HDRLEN + IP_HDRLEN + UDP_HDRLEN, msg, strlen(msg));

    // Send the packet
    int n = sendto(sock, packet, sizeof(packet), 0, (struct sockaddr*)to, sizeof(*to));
    if (n < 0) {
        perror("sendto");
        return -1;
    }

    return 0;
}

// Receive a packet
int recv_packet(int sock, struct sockaddr_ll *from, unsigned char *mac, int ifindex)
{
    // Create a buffer for the packet
    char packet[4096];

    // Receive the packet
    struct sockaddr_ll addr;
    socklen_t addrlen = sizeof(addr);
    int n = recvfrom(sock, packet, sizeof(packet), 0, (struct sockaddr*)&addr, &addrlen);
    if (n < 0) {
        perror("recvfrom");
        return -1;
    }

    // Parse the packet
    struct ethhdr *eth = (struct ethhdr*)packet;
    if (ntohs(eth->h_proto) != ETH_P_IP) {
        return 0;  // Not an IP packet
    }

    struct iphdr *ip = (struct iphdr*)(packet + ETH_HDRLEN);
    if (ip->protocol != IPPROTO_UDP) {
        return 0;  // Not a UDP packet
    }

    struct udphdr *udp = (struct udphdr*)(packet + ETH_HDRLEN + IP_HDRLEN);
    if (ntohs(udp->dest) != 5001) {
        return 0;  // Not a packet for this port
    }

    // Check if the packet is from the specified interface
    if (addr.sll_ifindex != ifindex) {
        return 0;
    }

    // Check if the packet is from the specified MAC address
    if (memcmp(addr.sll_addr, mac, ETH_ALEN) != 0) {
        return 0;
    }

    // Process the packet
    printf("Received UDP packet: %s\n", packet + ETH_HDRLEN + IP_HDRLEN + UDP_HDRLEN);

    return 0;
}

// Main function
int main()
{
    // Get interface information
    char ifname[] = "eth0";
    int ifindex;
    unsigned char mac[ETH_ALEN];
    if (get_if_info(ifname, &ifindex, mac) != 0) {
        return -1;
    }

    // Create a raw socket
    int sock = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (sock < 0) {
        perror("socket");
        return -1;
    }

    // Bind the socket to the interface
    struct sockaddr_ll addr;
    addr.sll_family = AF_PACKET;
    addr.sll_ifindex = ifindex;
    addr.sll_halen = ETH_ALEN;
    memcpy(addr.sll_addr, mac, ETH_ALEN);
    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        close(sock);
        return -1;
    }

    // Send a UDP packet
    char msg[] = "Hello world!";
    if (send_udp_packet(sock, &addr, mac, ifindex, msg) != 0) {
        close(sock);
        return -1;
    }

    // Receive a packet
    struct sockaddr_ll from;
    if (recv_packet(sock, &from, mac, ifindex) != 0) {
        close(sock);
        return -1;
    }

    // Close the socket
    close(sock);

    return 0;
}