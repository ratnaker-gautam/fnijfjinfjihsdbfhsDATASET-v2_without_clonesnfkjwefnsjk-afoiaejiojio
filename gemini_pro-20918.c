//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

struct subnet {
    unsigned int address;     // IP address
    unsigned int netmask;     // Netmask
    unsigned int cidr;       // CIDR notation
    unsigned int num_hosts;   // Number of hosts
    unsigned int broadcast;   // Broadcast address
};

// Function to calculate the subnet mask
unsigned int calculate_netmask(unsigned int cidr) {
    return (unsigned int)(0xFFFFFFFF << (32 - cidr));
}

// Function to calculate the broadcast address
unsigned int calculate_broadcast(unsigned int address, unsigned int netmask) {
    return (address | ~netmask);
}

// Function to calculate the number of hosts
unsigned int calculate_num_hosts(unsigned int cidr) {
    return (unsigned int)(pow(2, (32 - cidr)) - 2);
}

// Function to print the subnet information
void print_subnet_info(struct subnet *subnet) {
    printf("IP address: %u.%u.%u.%u\n",
           (subnet->address >> 24) & 0xFF,
           (subnet->address >> 16) & 0xFF,
           (subnet->address >> 8) & 0xFF,
           subnet->address & 0xFF);
    printf("Netmask: %u.%u.%u.%u\n",
           (subnet->netmask >> 24) & 0xFF,
           (subnet->netmask >> 16) & 0xFF,
           (subnet->netmask >> 8) & 0xFF,
           subnet->netmask & 0xFF);
    printf("CIDR notation: %u\n", subnet->cidr);
    printf("Number of hosts: %u\n", subnet->num_hosts);
    printf("Broadcast address: %u.%u.%u.%u\n",
           (subnet->broadcast >> 24) & 0xFF,
           (subnet->broadcast >> 16) & 0xFF,
           (subnet->broadcast >> 8) & 0xFF,
           subnet->broadcast & 0xFF);
}

int main() {
    // Get the user input
    unsigned int address, cidr;
    printf("Enter the IP address: ");
    scanf("%u", &address);
    printf("Enter the CIDR notation: ");
    scanf("%u", &cidr);

    // Calculate the subnet information
    struct subnet subnet;
    subnet.address = address;
    subnet.netmask = calculate_netmask(cidr);
    subnet.cidr = cidr;
    subnet.num_hosts = calculate_num_hosts(cidr);
    subnet.broadcast = calculate_broadcast(address, subnet.netmask);

    // Print the subnet information
    print_subnet_info(&subnet);

    return 0;
}