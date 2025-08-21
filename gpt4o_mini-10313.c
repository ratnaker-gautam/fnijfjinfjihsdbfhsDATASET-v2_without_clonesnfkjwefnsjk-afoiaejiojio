//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

// Function to convert string to IP address
void parse_ip(const char *ip_str, struct in_addr *ip_addr) {
    if (inet_pton(AF_INET, ip_str, ip_addr) != 1) {
        fprintf(stderr, "Invalid IP address format\n");
        exit(EXIT_FAILURE);
    }
}

// Function to calculate subnet details
void calculate_subnet(struct in_addr ip, struct in_addr mask) {
    struct in_addr network_addr, broadcast_addr;
    unsigned int ip_bin = ntohl(ip.s_addr);
    unsigned int mask_bin = ntohl(mask.s_addr);
    
    // Calculate Network Address
    network_addr.s_addr = htonl(ip_bin & mask_bin);
    
    // Calculate Broadcast Address
    broadcast_addr.s_addr = htonl(ip_bin | ~mask_bin);
    
    // Display Results
    printf("\nSubnet Details:\n");
    printf("Network Address: %s\n", inet_ntoa(network_addr));
    printf("Broadcast Address: %s\n", inet_ntoa(broadcast_addr));
    
    // Calculate Usable IP Range
    unsigned int first_usable_ip = ntohl(network_addr.s_addr) + 1;
    unsigned int last_usable_ip = ntohl(broadcast_addr.s_addr) - 1;
    
    printf("Usable IP range: %s - %s\n",
           inet_ntoa((struct in_addr){.s_addr = htonl(first_usable_ip)}),
           inet_ntoa((struct in_addr){.s_addr = htonl(last_usable_ip)}));
}

int main() {
    char ip_str[16], mask_str[16];
    struct in_addr ip_addr, mask_addr;

    printf("Welcome to the C Subnet Calculator!\n");
    
    // Get user input for IP address
    printf("Enter an IP address (e.g., 192.168.1.1): ");
    fgets(ip_str, sizeof(ip_str), stdin);
    ip_str[strcspn(ip_str, "\n")] = 0; // Remove newline character

    // Get user input for subnet mask
    printf("Enter a subnet mask (e.g., 255.255.255.0): ");
    fgets(mask_str, sizeof(mask_str), stdin);
    mask_str[strcspn(mask_str, "\n")] = 0; // Remove newline character

    // Parse IP addresses
    parse_ip(ip_str, &ip_addr);
    parse_ip(mask_str, &mask_addr);
    
    // Calculate and display subnet details
    calculate_subnet(ip_addr, mask_addr);

    return 0;
}