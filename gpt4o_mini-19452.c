//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <netinet/ip_icmp.h>
#include <sys/types.h>

// A happy packet structure for clarity
struct packet_info {
    struct iphdr ip_header;
    char payload[4096];
};

// Function to print verbose details about the packets
void print_packet_info(struct packet_info *pkt) {
    struct in_addr src_addr, dest_addr;
    src_addr.s_addr = pkt->ip_header.saddr;
    dest_addr.s_addr = pkt->ip_header.daddr;

    printf("🎉 Packet Captured! 🎉\n");
    printf("   From: %s\n", inet_ntoa(src_addr));
    printf("     To: %s\n", inet_ntoa(dest_addr));
    printf("  Protocol: %d\n", pkt->ip_header.protocol);
    printf(" Total Length: %d bytes\n", ntohs(pkt->ip_header.tot_len));
    printf("-------------------------------------------------\n");
}

int main() {
    int sockfd;
    struct sockaddr saddr;
    int saddr_len = sizeof(saddr);
    struct packet_info pkt;

    // Let's create a raw socket!
    sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (sockfd < 0) {
        perror("🐞 Oops! Could not create socket. Make sure you run as root!");
        return 1;
    }

    printf("🌈 Happy Packet Monitoring 🌈\n");
    printf("📡 Listening for packets...\n");

    // Loop to capture packets
    while (1) {
        // Capture the packet
        int bytes_received = recvfrom(sockfd, &pkt, sizeof(pkt), 0, &saddr, &saddr_len);
        if (bytes_received < 0) {
            perror("🐞 Oops! Failed to receive packets!");
            break;
        }

        // Only print out IPv4 TCP packets
        if (pkt.ip_header.version == 4 && pkt.ip_header.protocol == IPPROTO_TCP) {
            print_packet_info(&pkt);
        }
    }

    // Close the socket
    close(sockfd);
    printf("👋 Monitoring stopped. Goodbye! 🌟\n");

    return 0;
}