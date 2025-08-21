//Code Llama-13B DATASET v1.0 Category: Network Packet Monitoring ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/if_ether.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <netdb.h>

int main(int argc, char *argv[]) {
    // Set up socket
    int sock = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (sock < 0) {
        perror("Failed to create socket");
        return 1;
    }

    // Set up packet filter
    struct sockaddr_in src_addr, dest_addr;
    src_addr.sin_family = AF_INET;
    src_addr.sin_port = htons(0);
    src_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (struct sockaddr *)&src_addr, sizeof(src_addr)) < 0) {
        perror("Failed to bind socket");
        return 1;
    }

    // Set up packet capture
    char buf[1024];
    struct sockaddr_in src_addr_capture;
    socklen_t src_addr_len = sizeof(src_addr_capture);
    int len = recvfrom(sock, buf, 1024, 0, (struct sockaddr *)&src_addr_capture, &src_addr_len);
    if (len < 0) {
        perror("Failed to capture packet");
        return 1;
    }

    // Print packet information
    struct iphdr *ip_header = (struct iphdr *)buf;
    struct tcphdr *tcp_header = (struct tcphdr *)(buf + ip_header->ihl * 4);
    printf("Received packet from %s:%d to %s:%d\n",
           inet_ntoa(src_addr_capture.sin_addr),
           ntohs(tcp_header->source),
           inet_ntoa(src_addr_capture.sin_addr),
           ntohs(tcp_header->dest));

    return 0;
}