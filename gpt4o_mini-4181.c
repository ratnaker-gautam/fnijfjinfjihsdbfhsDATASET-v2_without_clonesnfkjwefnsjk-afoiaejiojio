//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define IP_SIZE 16
#define MASK_SIZE 16

void compute_network_details(char *ip_str, char *mask_str) {
    struct in_addr ip, mask, network, broadcast;
    unsigned long num_hosts;

    // Convert IP and Mask from strings to in_addr
    if (inet_aton(ip_str, &ip) == 0) {
        fprintf(stderr, "Invalid IP address\n");
        return;
    }

    if (inet_aton(mask_str, &mask) == 0) {
        fprintf(stderr, "Invalid subnet mask\n");
        return;
    }
    
    // Calculate Network Address
    network.s_addr = ip.s_addr & mask.s_addr;

    // Calculate Broadcast Address
    broadcast.s_addr = network.s_addr | ~mask.s_addr;

    // Calculate number of hosts
    num_hosts = ntohl(~mask.s_addr) - 1;
    
    // Print results
    printf("\n--- Subnet Calculation Results ---\n");
    printf("IP Address:        %s\n", ip_str);
    printf("Subnet Mask:      %s\n", mask_str);
    printf("Network Address:   %s\n", inet_ntoa(network));
    printf("Broadcast Address: %s\n", inet_ntoa(broadcast));
    printf("Valid Host Range:  %s - %s\n",
           inet_ntoa((struct in_addr){network.s_addr + 1}),
           inet_ntoa((struct in_addr){broadcast.s_addr - 1}));
    printf("Total Hosts:       %lu\n", num_hosts);
}

int main() {
    char ip[IP_SIZE];
    char mask[MASK_SIZE];

    printf("Enter IP Address (e.g., 192.168.1.1): ");
    fgets(ip, sizeof(ip), stdin);
    ip[strcspn(ip, "\n")] = 0;  // Remove newline character
    
    printf("Enter Subnet Mask (e.g., 255.255.255.0): ");
    fgets(mask, sizeof(mask), stdin);
    mask[strcspn(mask, "\n")] = 0;  // Remove newline character

    // Compute network details
    compute_network_details(ip, mask);

    return 0;
}