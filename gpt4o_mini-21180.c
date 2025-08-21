//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <netinet/ether.h>
#include <linux/if_ether.h>
#include <net/if.h>
#include <sys/ioctl.h>

#define BUF_SIZE 65536

void process_packet(unsigned char *buffer, int size) {
    struct ethhdr *eth = (struct ethhdr *)buffer;
    struct iphdr *ip = (struct iphdr *)(buffer + sizeof(struct ethhdr));

    printf("Packet captured:\n");
    printf("ETHERNET HEADER:\n");
    printf("Source MAC: %02X:%02X:%02X:%02X:%02X:%02X\n",
           eth->h_source[0], eth->h_source[1], eth->h_source[2],
           eth->h_source[3], eth->h_source[4], eth->h_source[5]);
    printf("Destination MAC: %02X:%02X:%02X:%02X:%02X:%02X\n",
           eth->h_dest[0], eth->h_dest[1], eth->h_dest[2],
           eth->h_dest[3], eth->h_dest[4], eth->h_dest[5]);

    printf("IP HEADER:\n");
    printf("Source IP: %s\n", inet_ntoa(*(struct in_addr *)&ip->saddr));
    printf("Destination IP: %s\n", inet_ntoa(*(struct in_addr *)&ip->daddr));

    printf("---------------------------------------------------------\n");
}

int main(int argc, char *argv[]) {
    int sock_raw;
    struct sockaddr saddr;
    int saddr_len = sizeof(saddr);
    unsigned char *buffer = (unsigned char *)malloc(BUF_SIZE);
    
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        return 1;
    }

    // Create a raw socket that shall sniff
    sock_raw = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (sock_raw < 0) {
        perror("Socket creation failed");
        free(buffer);
        return 1;
    }

    while (1) {
        // Receive packets
        int data_size = recvfrom(sock_raw, buffer, BUF_SIZE, 0, &saddr, (socklen_t *)&saddr_len);
        if (data_size < 0) {
            perror("Failed to get packets");
            free(buffer);
            close(sock_raw);
            return 1;
        }

        process_packet(buffer, data_size);
    }

    close(sock_raw);
    free(buffer);
    return 0;
}