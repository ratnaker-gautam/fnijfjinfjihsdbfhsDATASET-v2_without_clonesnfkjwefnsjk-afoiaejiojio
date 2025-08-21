//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_IP_LEN 16 
#define MAX_MASK_LEN 3

void calculateSubnet(const char *ip, const char *mask) {
    struct in_addr ip_addr;
    struct in_addr mask_addr;

    // Convert IP and mask to binary
    inet_pton(AF_INET, ip, &ip_addr);
    inet_pton(AF_INET, mask, &mask_addr);

    // Create the network address
    struct in_addr network_addr;
    network_addr.s_addr = ip_addr.s_addr & mask_addr.s_addr;

    // Calculate broadcast address
    struct in_addr broadcast_addr;
    broadcast_addr.s_addr = network_addr.s_addr | ~mask_addr.s_addr;

    // Total number of addresses in the subnet
    unsigned int total_addresses = ntohl(~mask_addr.s_addr) + 1;

    // Calculate the first and last usable IP addresses
    struct in_addr first_usable_ip;
    struct in_addr last_usable_ip;

    first_usable_ip.s_addr = network_addr.s_addr + 1;
    last_usable_ip.s_addr = broadcast_addr.s_addr - 1;

    // Print the results
    printf("Your Subnet Calculation Results:\n");
    printf("-----------------------------------------------------\n");
    printf("IP Address         : %s\n", ip);
    printf("Subnet Mask        : %s\n", mask);
    printf("Network Address    : %s\n", inet_ntoa(network_addr));
    printf("Broadcast Address   : %s\n", inet_ntoa(broadcast_addr));
    printf("Total IP Addresses  : %u\n", total_addresses);
    printf("First Usable IP     : %s\n", inet_ntoa(first_usable_ip));
    printf("Last Usable IP      : %s\n", inet_ntoa(last_usable_ip));
    printf("-----------------------------------------------------\n");
}

int validateInput(const char *ip, const char *mask) {
    struct in_addr addr;
    // Validate IP address
    if (inet_pton(AF_INET, ip, &addr) != 1) {
        return 0; // Invalid IP
    }
    // Validate Subnet Mask
    int mask_value = atoi(mask);
    if (mask_value < 0 || mask_value > 32) {
        return 0; // Invalid mask
    }
    return 1; // Valid input
}

int main() {
    char ip[MAX_IP_LEN];
    char mask[MAX_MASK_LEN];

    printf("Welcome to the C Subnet Calculator!\n");
    printf("Please enter the IP address (format: x.x.x.x): ");
    fgets(ip, sizeof(ip), stdin);
    ip[strcspn(ip, "\n")] = 0; // Remove newline character

    printf("Please enter the subnet mask (1-32): ");
    fgets(mask, sizeof(mask), stdin);
    mask[strcspn(mask, "\n")] = 0; // Remove newline character

    // Validate input
    if (!validateInput(ip, mask)) {
        printf("Invalid input. Please enter a valid IP address and subnet mask.\n");
        exit(EXIT_FAILURE);
    }

    // Convert subnet mask into dotted-decimal format
    char mask_dotted[16] = {0};
    unsigned long netmask = ~(1UL << (32 - atoi(mask))) + 1; // Create netmask
    snprintf(mask_dotted, sizeof(mask_dotted), "%lu.%lu.%lu.%lu",
             (netmask >> 24) & 0xFF, (netmask >> 16) & 0xFF,
             (netmask >> 8) & 0xFF, netmask & 0xFF);

    calculateSubnet(ip, mask_dotted);

    return 0;
}