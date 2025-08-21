//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: unmistakable
// C Subnet Calculator

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Structure to store the subnet information
struct subnet {
    unsigned long ip_address;
    unsigned int subnet_mask;
    unsigned int num_hosts;
    unsigned int num_subnets;
    unsigned int first_host;
    unsigned int last_host;
    unsigned int broadcast_address;
};

// Function to calculate the subnet information
struct subnet calculate_subnet(unsigned long ip_address, unsigned int subnet_mask) {
    // Create a subnet structure
    struct subnet subnet;
    subnet.ip_address = ip_address;
    subnet.subnet_mask = subnet_mask;

    // Calculate the number of hosts
    subnet.num_hosts = pow(2, 32 - subnet_mask) - 2;

    // Calculate the number of subnets
    subnet.num_subnets = pow(2, subnet_mask);

    // Calculate the first host address
    subnet.first_host = ip_address & ((~((1 << (32 - subnet_mask)) - 1)) ^ 0xffffffff);

    // Calculate the last host address
    subnet.last_host = ip_address | ((1 << (32 - subnet_mask)) - 1);

    // Calculate the broadcast address
    subnet.broadcast_address = subnet.last_host + 1;

    // Return the subnet structure
    return subnet;
}

// Function to print the subnet information
void print_subnet(struct subnet subnet) {
    // Print the IP address
    printf("IP Address: %lu\n", subnet.ip_address);

    // Print the subnet mask
    printf("Subnet Mask: %u\n", subnet.subnet_mask);

    // Print the number of hosts
    printf("Number of Hosts: %u\n", subnet.num_hosts);

    // Print the number of subnets
    printf("Number of Subnets: %u\n", subnet.num_subnets);

    // Print the first host address
    printf("First Host Address: %lu\n", subnet.first_host);

    // Print the last host address
    printf("Last Host Address: %lu\n", subnet.last_host);

    // Print the broadcast address
    printf("Broadcast Address: %lu\n", subnet.broadcast_address);
}

// Main function
int main() {
    // Get the IP address and subnet mask from the user
    unsigned long ip_address;
    unsigned int subnet_mask;
    printf("Enter the IP address: ");
    scanf("%lu", &ip_address);
    printf("Enter the subnet mask: ");
    scanf("%u", &subnet_mask);

    // Calculate the subnet information
    struct subnet subnet = calculate_subnet(ip_address, subnet_mask);

    // Print the subnet information
    print_subnet(subnet);

    return 0;
}