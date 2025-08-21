//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

void displaySubnetInfo(const char *ip, const char *mask) {
    struct in_addr ip_addr, mask_addr, network_addr, broadcast_addr, tmp;

    // Convert strings to IP addresses
    inet_aton(ip, &ip_addr);
    inet_aton(mask, &mask_addr);
    
    // Calculate network address
    network_addr.s_addr = ip_addr.s_addr & mask_addr.s_addr;
    
    // Calculate broadcast address
    broadcast_addr.s_addr = network_addr.s_addr | ~mask_addr.s_addr;

    // Convert the addresses back to string for display
    char net_str[INET_ADDRSTRLEN];
    char broad_str[INET_ADDRSTRLEN];
    char ip_str[INET_ADDRSTRLEN];
    
    inet_ntop(AF_INET, &network_addr, net_str, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &broadcast_addr, broad_str, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &ip_addr, ip_str, INET_ADDRSTRLEN);
    
    printf("IP Address:       %s\n", ip_str);
    printf("Subnet Mask:      %s\n", mask);
    printf("Network Address:  %s\n", net_str);
    printf("Broadcast Address: %s\n", broad_str);
}

int main() {
    char ip[INET_ADDRSTRLEN];
    char mask[INET_ADDRSTRLEN];

    printf("Welcome to the Grateful Subnet Calculator!\n");
    printf("Please enter an IP address (e.g., 192.168.1.1): ");
    fgets(ip, sizeof(ip), stdin);
    ip[strcspn(ip, "\n")] = '\0'; // Remove newline character

    printf("Please enter a Subnet Mask (e.g., 255.255.255.0): ");
    fgets(mask, sizeof(mask), stdin);
    mask[strcspn(mask, "\n")] = '\0'; // Remove newline character

    // Validate IP address
    struct in_addr addr;
    if(inet_pton(AF_INET, ip, &addr) != 1) {
        printf("The IP address provided is invalid.\n");
        return 1;
    }

    // Validate Subnet Mask
    if(inet_pton(AF_INET, mask, &addr) != 1) {
        printf("The subnet mask provided is invalid.\n");
        return 1;
    }

    displaySubnetInfo(ip, mask);
    
    printf("\nThank you for using the Grateful Subnet Calculator. Have a fantastic day!\n");
    return 0;
}