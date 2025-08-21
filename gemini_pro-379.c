//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the structure of a subnet
typedef struct subnet {
    unsigned int address;
    unsigned int netmask;
    unsigned int broadcast;
    unsigned int first_host;
    unsigned int last_host;
    unsigned int num_hosts;
} subnet;

// Function to calculate the subnet
subnet calculate_subnet(unsigned int address, unsigned int netmask) {
    // Check if the address and netmask are valid
    if (address == 0 || netmask == 0) {
        fprintf(stderr, "Error: Invalid address or netmask.\n");
        exit(1);
    }

    // Calculate the broadcast address
    unsigned int broadcast = address | ~netmask;

    // Calculate the first host address
    unsigned int first_host = address & netmask;

    // Calculate the last host address
    unsigned int last_host = broadcast & ~netmask;

    // Calculate the number of hosts
    unsigned int num_hosts = pow(2, 32 - netmask) - 2;

    // Return the subnet
    return (subnet) {
        .address = address,
        .netmask = netmask,
        .broadcast = broadcast,
        .first_host = first_host,
        .last_host = last_host,
        .num_hosts = num_hosts
    };
}

// Function to print the subnet
void print_subnet(subnet subnet) {
    printf("Address: %u\n", subnet.address);
    printf("Netmask: %u\n", subnet.netmask);
    printf("Broadcast: %u\n", subnet.broadcast);
    printf("First host: %u\n", subnet.first_host);
    printf("Last host: %u\n", subnet.last_host);
    printf("Number of hosts: %u\n", subnet.num_hosts);
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user has provided the address and netmask
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <address> <netmask>\n", argv[0]);
        exit(1);
    }

    // Parse the address and netmask
    unsigned int address = inet_addr(argv[1]);
    unsigned int netmask = inet_addr(argv[2]);

    // Calculate the subnet
    subnet subnet = calculate_subnet(address, netmask);

    // Print the subnet
    print_subnet(subnet);

    return 0;
}