//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <linux/if.h>
#include <linux/if_ether.h>
#include <linux/if_packet.h>

int main(int argc, char **argv)
{
    int fd, ret;
    struct ifreq ifr;
    struct sockaddr_ll sll;

    // Create a socket for capturing packets
    fd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (fd < 0) {
        perror("socket");
        exit(1);
    }

    // Get the interface index
    strncpy(ifr.ifr_name, "eth0", sizeof(ifr.ifr_name));
    if (ioctl(fd, SIOCGIFINDEX, &ifr) < 0) {
        perror("ioctl");
        exit(1);
    }

    // Bind the socket to the interface
    memset(&sll, 0, sizeof(sll));
    sll.sll_family = AF_PACKET;
    sll.sll_ifindex = ifr.ifr_ifindex;
    if (bind(fd, (struct sockaddr *)&sll, sizeof(sll)) < 0) {
        perror("bind");
        exit(1);
    }

    // Capture packets
    while (1) {
        unsigned char buf[4096];
        ret = recv(fd, buf, sizeof(buf), 0);
        if (ret < 0) {
            perror("recv");
            exit(1);
        }

        // Parse the packet
        struct ethhdr *eth = (struct ethhdr *)buf;
        printf("Source MAC: ");
        for (int i = 0; i < 6; i++) {
            printf("%02x:", eth->h_source[i]);
        }
        printf("\nDestination MAC: ");
        for (int i = 0; i < 6; i++) {
            printf("%02x:", eth->h_dest[i]);
        }
        printf("\nEtherType: 0x%04x\n", ntohs(eth->h_proto));

        // Print the payload
        printf("Payload: ");
        for (int i = 0; i < ret; i++) {
            printf("%02x ", buf[i]);
        }
        printf("\n\n");
    }

    close(fd);
    return 0;
}