//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

/*
 * Simple packet monitoring program
 */
int main(int argc, char **argv) {
    int s, err;
    struct ifreq ifr;
    struct sockaddr_in sin;
    char buf[4096];

    // Create a raw socket
    if ((s = socket(PF_INET, SOCK_RAW, IPPROTO_TCP)) < 0) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to the interface
    strncpy(ifr.ifr_name, "eth0", IFNAMSIZ);
    if (ioctl(s, SIOCGIFADDR, &ifr) < 0) {
        perror("ioctl");
        exit(1);
    }
    sin.sin_family = AF_INET;
    sin.sin_addr.s_addr = ((struct sockaddr_in *)&ifr.ifr_addr)->sin_addr.s_addr;
    if (bind(s, (struct sockaddr *)&sin, sizeof(sin)) < 0) {
        perror("bind");
        exit(1);
    }

    // Set the socket to promiscuous mode
    ifr.ifr_flags |= IFF_PROMISC;
    if (ioctl(s, SIOCSIFFLAGS, &ifr) < 0) {
        perror("ioctl");
        exit(1);
    }

    // Receive packets
    while ((err = recv(s, buf, sizeof(buf), 0)) > 0) {
        // Parse the packet
        struct ip *ip = (struct ip *)buf;
        struct tcphdr *tcp = (struct tcphdr *)(buf + (ip->ip_hl << 2));

        // Print the packet
        printf("%s:%u -> %s:%u\n", inet_ntoa(ip->ip_src), ntohs(tcp->source), inet_ntoa(ip->ip_dst), ntohs(tcp->dest));
    }

    // Close the socket
    close(s);

    return 0;
}