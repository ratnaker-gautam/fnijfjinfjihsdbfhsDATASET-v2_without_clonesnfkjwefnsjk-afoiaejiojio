//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to store subnet information
typedef struct {
    unsigned int subnet_mask;
    unsigned int wildcard_mask;
    unsigned int broadcast_address;
    unsigned int network_address;
    unsigned int first_host_address;
    unsigned int last_host_address;
    unsigned int number_of_hosts;
} SubnetInfo;

// Function to calculate subnet information
SubnetInfo calculate_subnet(unsigned int ip_address, unsigned int subnet_mask) {
    // Initialize subnet information
    SubnetInfo subnet_info;
    subnet_info.subnet_mask = subnet_mask;
    subnet_info.wildcard_mask = ~subnet_mask;

    // Calculate broadcast address
    subnet_info.broadcast_address = ip_address | subnet_info.wildcard_mask;

    // Calculate network address
    subnet_info.network_address = ip_address & subnet_mask;

    // Calculate first host address
    subnet_info.first_host_address = subnet_info.network_address + 1;

    // Calculate last host address
    subnet_info.last_host_address = subnet_info.broadcast_address - 1;

    // Calculate number of hosts
    subnet_info.number_of_hosts = pow(2, 32 - subnet_mask) - 2;

    return subnet_info;
}

// Function to print subnet information
void print_subnet_info(SubnetInfo subnet_info) {
    printf("Subnet mask: %u\n", subnet_info.subnet_mask);
    printf("Wildcard mask: %u\n", subnet_info.wildcard_mask);
    printf("Broadcast address: %u\n", subnet_info.broadcast_address);
    printf("Network address: %u\n", subnet_info.network_address);
    printf("First host address: %u\n", subnet_info.first_host_address);
    printf("Last host address: %u\n", subnet_info.last_host_address);
    printf("Number of hosts: %u\n", subnet_info.number_of_hosts);
}

// Main function
int main() {
    // Get IP address and subnet mask from user
    unsigned int ip_address, subnet_mask;
    printf("Enter IP address: ");
    scanf("%u", &ip_address);
    printf("Enter subnet mask: ");
    scanf("%u", &subnet_mask);

    // Calculate subnet information
    SubnetInfo subnet_info = calculate_subnet(ip_address, subnet_mask);

    // Print subnet information
    print_subnet_info(subnet_info);

    return 0;
}