//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

void print_binary(unsigned int num) {
    for (int i = 31; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
        if (i % 8 == 0) printf(" ");
    }
    printf("\n");
}

void calculate_subnet(char *ip, char *subnet_mask) {
    struct in_addr ip_addr, mask_addr, network_addr;

    if (inet_pton(AF_INET, ip, &ip_addr) <= 0) {
        fprintf(stderr, "Invalid IP Address!\n");
        return;
    }

    if (inet_pton(AF_INET, subnet_mask, &mask_addr) <= 0) {
        fprintf(stderr, "Invalid Subnet Mask!\n");
        return;
    }

    // Calculate the network address by performing a bitwise AND
    network_addr.s_addr = ip_addr.s_addr & mask_addr.s_addr;

    // Calculate the broadcast address by doing OR with the inverse of the subnet mask
    struct in_addr broadcast_addr;
    broadcast_addr.s_addr = network_addr.s_addr | ~mask_addr.s_addr;

    printf("----- Subnet Analysis -----\n");
    printf("IP Address:         %s\n", ip);
    printf("Subnet Mask:       %s\n", subnet_mask);
    printf("Network Address:   %s\n", inet_ntoa(network_addr));
    printf("Broadcast Address: %s\n", inet_ntoa(broadcast_addr));

    printf("IP Address (binary): ");
    print_binary(ntohl(ip_addr.s_addr));

    printf("Subnet Mask (binary): ");
    print_binary(ntohl(mask_addr.s_addr));

    printf("Network Address (binary): ");
    print_binary(ntohl(network_addr.s_addr));

    printf("Broadcast Address (binary): ");
    print_binary(ntohl(broadcast_addr.s_addr));

    // Calculate number of usable IPs
    unsigned int usable_ips = ntohl(broadcast_addr.s_addr) - ntohl(network_addr.s_addr) - 1;
    printf("Number of usable IPs: %u\n", usable_ips);
}

int main(void) {
    char ip[16], subnet_mask[16];
    printf("Welcome to the C Subnet Calculator!\n");
    
    printf("Step into your realm of IP networks!\n");
    printf("Enter an IP Address (IPv4): ");
    fgets(ip, sizeof(ip), stdin);
    ip[strcspn(ip, "\n")] = 0; // Remove trailing newline

    printf("Now, whisper your Subnet Mask: ");
    fgets(subnet_mask, sizeof(subnet_mask), stdin);
    subnet_mask[strcspn(subnet_mask, "\n")] = 0; // Remove trailing newline

    calculate_subnet(ip, subnet_mask);

    printf("Venture forth and explore the depths of your new subnet!\n");

    return 0;
}