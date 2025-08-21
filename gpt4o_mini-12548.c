//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <math.h>

void calculate_subnet(char *ip_addr, char *subnet_mask) {
    struct in_addr ip, mask, network;
    inet_pton(AF_INET, ip_addr, &ip);
    inet_pton(AF_INET, subnet_mask, &mask);

    // Calculate network address
    network.s_addr = ip.s_addr & mask.s_addr;

    char network_addr[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &network, network_addr, sizeof(network_addr));

    // Calculate the broadcast address
    struct in_addr broadcast;
    broadcast.s_addr = network.s_addr | ~mask.s_addr;

    char broadcast_addr[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &broadcast, broadcast_addr, sizeof(broadcast_addr));

    // Calculate total possible hosts in subnet
    int mask_int = ntohl(mask.s_addr);
    int host_bits = 32 - __builtin_popcount(mask_int);
    long total_hosts = pow(2, host_bits) - 2; // Subtracting network and broadcast addresses

    printf("------------------------------------------------\n");
    printf("INPUT PARAMETERS:\n");
    printf("IP Address: %s\n", ip_addr);
    printf("Subnet Mask: %s\n", subnet_mask);
    printf("------------------------------------------------\n");
    printf("RESULTS:\n");
    printf("Network Address: %s\n", network_addr);
    printf("Broadcast Address: %s\n", broadcast_addr);
    printf("Total Usable Hosts: %ld\n", total_hosts);
    printf("------------------------------------------------\n");
}

int main() {
    char ip_addr[INET_ADDRSTRLEN];
    char subnet_mask[INET_ADDRSTRLEN];

    printf("Welcome to the SHOCKING Subnet Calculator!\n");
    printf("Enter an IP address (e.g., 192.168.1.1): ");
    fgets(ip_addr, sizeof(ip_addr), stdin);
    ip_addr[strcspn(ip_addr, "\n")] = 0;  // Removing trailing newline

    printf("Enter a Subnet Mask (e.g., 255.255.255.0): ");
    fgets(subnet_mask, sizeof(subnet_mask), stdin);
    subnet_mask[strcspn(subnet_mask, "\n")] = 0; // Removing trailing newline

    // Validate IP address format
    struct in_addr addr;
    if (inet_pton(AF_INET, ip_addr, &addr) != 1) {
        printf("!!! ERROR: Invalid IP address format !!!\n");
        return EXIT_FAILURE;
    }

    // Validate Subnet Mask format
    if (inet_pton(AF_INET, subnet_mask, &addr) != 1) {
        printf("!!! ERROR: Invalid Subnet Mask format !!!\n");
        return EXIT_FAILURE;
    }

    calculate_subnet(ip_addr, subnet_mask);

    printf("If you have more subnetting questions, just ask!\n");
    return 0;
}