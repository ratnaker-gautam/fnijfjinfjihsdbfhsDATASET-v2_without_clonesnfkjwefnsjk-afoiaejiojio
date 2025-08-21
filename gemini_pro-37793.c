//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <linux/if_packet.h>
#include <linux/if_ether.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>

int main(int argc, char *argv[]) {
    int sock, err;
    struct ifreq ifr;
    struct sockaddr_ll saddr;
    char *iface = "wlan0";
    char buf[4096];
    int i;

    // Create a raw socket
    if ((sock = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL))) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the interface
    strcpy(ifr.ifr_name, iface);
    if ((err = ioctl(sock, SIOGIFINDEX, &ifr)) < 0) {
        perror("ioctl");
        exit(EXIT_FAILURE);
    }
    saddr.sll_family = AF_PACKET;
    saddr.sll_ifindex = ifr.ifr_ifindex;
    saddr.sll_protocol = htons(ETH_P_ALL);
    if ((err = bind(sock, (struct sockaddr *)&saddr, sizeof(saddr))) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Start the loop
    while (1) {
        // Receive a packet
        if ((err = recvfrom(sock, &buf, sizeof(buf), 0, NULL, NULL)) < 0) {
            perror("recvfrom");
            exit(EXIT_FAILURE);
        }

        // Parse the packet
        struct ethhdr *eth = (struct ethhdr *)buf;
        printf("Source MAC: ");
        for (i = 0; i < 6; i++) {
            printf("%02x", eth->h_source[i]);
            if (i < 5) {
                printf(":");
            }
        }
        printf("\n");
        printf("Destination MAC: ");
        for (i = 0; i < 6; i++) {
            printf("%02x", eth->h_dest[i]);
            if (i < 5) {
                printf(":");
            }
        }
        printf("\n");
        printf("Protocol: ");
        switch (ntohs(eth->h_proto)) {
            case ETH_P_IP:
                printf("IPv4");
                break;
            case ETH_P_ARP:
                printf("ARP");
                break;
            default:
                printf("Unknown");
                break;
        }
        printf("\n");

        // Print the data
        printf("Data: ");
        for (i = 0; i < err; i++) {
            printf("%02x", buf[i]);
            if (i % 16 == 15) {
                printf("\n");
            }
        }
        printf("\n\n");
    }

    // Close the socket
    close(sock);

    return 0;
}