//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of bits in an IPv4 address
#define MAX_BITS 32

// Define the structure of a subnet mask
typedef struct {
    unsigned int mask;
    unsigned int bits;
} subnet_mask;

// Define the structure of a subnet
typedef struct {
    unsigned int address;
    unsigned int mask;
    unsigned int bits;
    unsigned int num_hosts;
} subnet;

// Define the function to calculate the subnet mask
subnet_mask calculate_subnet_mask(unsigned int bits) {
    subnet_mask mask;
    mask.mask = 0xFFFFFFFF << (MAX_BITS - bits);
    mask.bits = bits;
    return mask;
}

// Define the function to calculate the subnet
subnet calculate_subnet(unsigned int address, unsigned int mask) {
    subnet subnet;
    subnet.address = address & mask;
    subnet.mask = mask;
    subnet.bits = calculate_subnet_mask(mask).bits;
    subnet.num_hosts = pow(2, (MAX_BITS - subnet.bits)) - 2;
    return subnet;
}

// Define the function to print the subnet
void print_subnet(subnet subnet) {
    printf("Subnet:\n");
    printf("  Address: %u\n", subnet.address);
    printf("  Mask: %u\n", subnet.mask);
    printf("  Bits: %u\n", subnet.bits);
    printf("  Number of hosts: %u\n", subnet.num_hosts);
}

// Define the main function
int main() {
    // Declare the variables
    unsigned int address, mask, bits;

    // Get the input from the user
    printf("Enter the IP address: ");
    scanf("%u", &address);
    printf("Enter the subnet mask: ");
    scanf("%u", &mask);
    printf("Enter the number of bits: ");
    scanf("%u", &bits);

    // Calculate the subnet
    subnet subnet = calculate_subnet(address, mask);

    // Print the subnet
    print_subnet(subnet);

    return 0;
}