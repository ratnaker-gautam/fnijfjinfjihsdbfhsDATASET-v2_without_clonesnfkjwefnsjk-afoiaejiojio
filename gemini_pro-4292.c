//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    unsigned int address;
    unsigned int mask;
    unsigned int wildcard;
    unsigned int network;
    unsigned int broadcast;
    unsigned int num_hosts;
    unsigned int subnet_mask;
    unsigned int prefix_length;
    unsigned int cidr_notation;
} Subnet;

void print_subnet(Subnet subnet) {
    printf("IP Address: %u.%u.%u.%u\n",
        (subnet.address >> 24) & 0xFF,
        (subnet.address >> 16) & 0xFF,
        (subnet.address >> 8) & 0xFF,
        subnet.address & 0xFF);
    printf("Subnet Mask: %u.%u.%u.%u\n",
        (subnet.mask >> 24) & 0xFF,
        (subnet.mask >> 16) & 0xFF,
        (subnet.mask >> 8) & 0xFF,
        subnet.mask & 0xFF);
    printf("Wildcard Mask: %u.%u.%u.%u\n",
        (subnet.wildcard >> 24) & 0xFF,
        (subnet.wildcard >> 16) & 0xFF,
        (subnet.wildcard >> 8) & 0xFF,
        subnet.wildcard & 0xFF);
    printf("Network Address: %u.%u.%u.%u\n",
        (subnet.network >> 24) & 0xFF,
        (subnet.network >> 16) & 0xFF,
        (subnet.network >> 8) & 0xFF,
        subnet.network & 0xFF);
    printf("Broadcast Address: %u.%u.%u.%u\n",
        (subnet.broadcast >> 24) & 0xFF,
        (subnet.broadcast >> 16) & 0xFF,
        (subnet.broadcast >> 8) & 0xFF,
        subnet.broadcast & 0xFF);
    printf("Number of Hosts: %u\n", subnet.num_hosts);
    printf("Subnet Mask (in bits): %u\n", subnet.prefix_length);
    printf("CIDR Notation: %u\n\n", subnet.cidr_notation);
}

Subnet calculate_subnet(unsigned int address, unsigned int mask) {
    Subnet subnet;
    
    // Calculate the wildcard mask
    subnet.wildcard = ~mask;
    
    // Calculate the network address
    subnet.network = address & mask;
    
    // Calculate the broadcast address
    subnet.broadcast = subnet.network | ~subnet.wildcard;
    
    // Calculate the number of hosts
    subnet.num_hosts = pow(2, 32 - subnet.prefix_length) - 2;
    
    // Calculate the prefix length
    for (subnet.prefix_length = 0; mask != 0; mask >>= 1) {
        subnet.prefix_length++;
    }
    
    // Calculate the CIDR notation
    subnet.cidr_notation = subnet.prefix_length;
    
    return subnet;
}

int main(void) {
    // Get the IP address and subnet mask from the user
    unsigned int address, mask;
    printf("Enter the IP address (in decimal format): ");
    scanf("%u", &address);
    printf("Enter the subnet mask (in decimal format): ");
    scanf("%u", &mask);
    
    // Calculate the subnet
    Subnet subnet = calculate_subnet(address, mask);
    
    // Print the subnet
    print_subnet(subnet);
    
    return 0;
}