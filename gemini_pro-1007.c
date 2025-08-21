//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of bits in an IPv4 address
#define MAX_BITS 32

// Define the structure of an IPv4 subnet
typedef struct {
    unsigned int address;
    unsigned int subnet_mask;
    unsigned int network_address;
    unsigned int broadcast_address;
    unsigned int num_hosts;
} subnet_t;

// Function to calculate the subnet mask
unsigned int calculate_subnet_mask(unsigned int prefix_length) {
    return (unsigned int)pow(2, MAX_BITS - prefix_length) - 1;
}

// Function to calculate the network address
unsigned int calculate_network_address(unsigned int address, unsigned int subnet_mask) {
    return address & subnet_mask;
}

// Function to calculate the broadcast address
unsigned int calculate_broadcast_address(unsigned int network_address, unsigned int subnet_mask) {
    return network_address | ~subnet_mask;
}

// Function to calculate the number of hosts in a subnet
unsigned int calculate_num_hosts(unsigned int prefix_length) {
    return (unsigned int)pow(2, MAX_BITS - prefix_length) - 2;
}

// Function to print the subnet information
void print_subnet_info(subnet_t *subnet) {
    printf("Subnet Information:\n");
    printf("Address: %u\n", subnet->address);
    printf("Subnet Mask: %u\n", subnet->subnet_mask);
    printf("Network Address: %u\n", subnet->network_address);
    printf("Broadcast Address: %u\n", subnet->broadcast_address);
    printf("Number of Hosts: %u\n", subnet->num_hosts);
}

// Function to calculate and print the subnet information for a given IP address and prefix length
void calculate_and_print_subnet_info(unsigned int address, unsigned int prefix_length) {
    // Calculate the subnet mask
    unsigned int subnet_mask = calculate_subnet_mask(prefix_length);

    // Calculate the network address
    unsigned int network_address = calculate_network_address(address, subnet_mask);

    // Calculate the broadcast address
    unsigned int broadcast_address = calculate_broadcast_address(network_address, subnet_mask);

    // Calculate the number of hosts in the subnet
    unsigned int num_hosts = calculate_num_hosts(prefix_length);

    // Create a subnet structure
    subnet_t subnet;
    subnet.address = address;
    subnet.subnet_mask = subnet_mask;
    subnet.network_address = network_address;
    subnet.broadcast_address = broadcast_address;
    subnet.num_hosts = num_hosts;

    // Print the subnet information
    print_subnet_info(&subnet);
}

// Main function
int main() {
    // Get the IP address from the user
    unsigned int address;
    printf("Enter the IP address (in dotted decimal notation): ");
    scanf("%u", &address);

    // Get the prefix length from the user
    unsigned int prefix_length;
    printf("Enter the prefix length: ");
    scanf("%u", &prefix_length);

    // Calculate and print the subnet information
    calculate_and_print_subnet_info(address, prefix_length);

    return 0;
}