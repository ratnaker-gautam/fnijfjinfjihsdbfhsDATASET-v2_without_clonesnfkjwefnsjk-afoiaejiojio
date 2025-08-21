//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to calculate the number of hosts per subnet
unsigned long long int num_hosts(unsigned int subnet_mask) {
    return (unsigned long long int)pow(2, (32 - subnet_mask)) - 2;
}

// Function to calculate the network address
unsigned long long int network_address(unsigned long long int ip_address, unsigned int subnet_mask) {
    return ip_address & ((unsigned long long int)pow(2, subnet_mask) - 1);
}

// Function to calculate the broadcast address
unsigned long long int broadcast_address(unsigned long long int ip_address, unsigned int subnet_mask) {
    return network_address(ip_address, subnet_mask) | ~((unsigned long long int)pow(2, (32 - subnet_mask)) - 1);
}

// Function to calculate the wildcard mask
unsigned long long int wildcard_mask(unsigned int subnet_mask) {
    return ~(unsigned long long int)pow(2, subnet_mask) - 1;
}

// Function to print the subnet information
void print_subnet_info(unsigned long long int ip_address, unsigned int subnet_mask) {
    printf("IP Address: %llu.%llu.%llu.%llu\n", (ip_address >> 24) & 0xFF, (ip_address >> 16) & 0xFF, (ip_address >> 8) & 0xFF, ip_address & 0xFF);
    printf("Subnet Mask: %u\n", subnet_mask);
    printf("Number of Hosts per Subnet: %llu\n", num_hosts(subnet_mask));
    printf("Network Address: %llu.%llu.%llu.%llu\n", (network_address(ip_address, subnet_mask) >> 24) & 0xFF, (network_address(ip_address, subnet_mask) >> 16) & 0xFF, (network_address(ip_address, subnet_mask) >> 8) & 0xFF, network_address(ip_address, subnet_mask) & 0xFF);
    printf("Broadcast Address: %llu.%llu.%llu.%llu\n", (broadcast_address(ip_address, subnet_mask) >> 24) & 0xFF, (broadcast_address(ip_address, subnet_mask) >> 16) & 0xFF, (broadcast_address(ip_address, subnet_mask) >> 8) & 0xFF, broadcast_address(ip_address, subnet_mask) & 0xFF);
    printf("Wildcard Mask: %llu.%llu.%llu.%llu\n\n", (wildcard_mask(subnet_mask) >> 24) & 0xFF, (wildcard_mask(subnet_mask) >> 16) & 0xFF, (wildcard_mask(subnet_mask) >> 8) & 0xFF, wildcard_mask(subnet_mask) & 0xFF);
}

int main() {
    // Initialize the variables
    unsigned long long int ip_address;
    unsigned int subnet_mask;

    // Get the IP address from the user
    printf("Enter the IP address: ");
    scanf("%llu", &ip_address);

    // Get the subnet mask from the user
    printf("Enter the subnet mask: ");
    scanf("%u", &subnet_mask);

    // Calculate and print the subnet information
    print_subnet_info(ip_address, subnet_mask);

    return 0;
}