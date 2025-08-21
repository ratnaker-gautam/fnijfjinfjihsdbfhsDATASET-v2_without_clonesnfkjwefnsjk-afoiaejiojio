//Code Llama-13B DATASET v1.0 Category: Network Packet Monitoring ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>

int main() {
    int sock, sock_raw;
    struct sockaddr_in server, client;
    struct in_addr src, dst;
    struct ip *ip;
    struct tcphdr *tcp;
    struct udphdr *udp;
    char buffer[65535];
    int n, len;

    // create raw socket
    sock_raw = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (sock_raw < 0) {
        perror("socket()");
        return 1;
    }

    // bind socket
    server.sin_family = AF_INET;
    server.sin_port = htons(0);
    server.sin_addr.s_addr = INADDR_ANY;
    if (bind(sock_raw, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind()");
        return 1;
    }

    // set socket options
    int one = 1;
    setsockopt(sock_raw, IPPROTO_IP, IP_HDRINCL, &one, sizeof(one));

    // loop to receive packets
    while (1) {
        n = recvfrom(sock_raw, buffer, 65535, 0, (struct sockaddr *)&client, &len);
        if (n < 0) {
            perror("recvfrom()");
            return 1;
        }

        // parse IP header
        ip = (struct ip *)buffer;
        src = ip->ip_src;
        dst = ip->ip_dst;

        // parse TCP header
        tcp = (struct tcphdr *)(buffer + sizeof(struct ip));
        if (tcp->source != 0) {
            // parse UDP header
            udp = (struct udphdr *)(buffer + sizeof(struct ip) + sizeof(struct tcphdr));
            if (udp->source != 0) {
                // print packet information
                printf("Received packet from %s:%d to %s:%d\n", inet_ntoa(src), ntohs(tcp->source), inet_ntoa(dst), ntohs(udp->source));
            }
        }
    }

    return 0;
}