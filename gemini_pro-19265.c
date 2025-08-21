//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// The maximum number of hosts per subnet is 2^32 - 2.
#define MAX_HOSTS_PER_SUBNET 4294967294

// The minimum number of hosts per subnet is 2.
#define MIN_HOSTS_PER_SUBNET 2

// The default number of hosts per subnet is 256.
#define DEFAULT_HOSTS_PER_SUBNET 256

// The maximum number of subnets is 2^32.
#define MAX_SUBNETS 4294967296

// The minimum number of subnets is 2.
#define MIN_SUBNETS 2

// The default number of subnets is 256.
#define DEFAULT_SUBNETS 256

// The maximum number of bits in a subnet mask is 32.
#define MAX_BITS_IN_SUBNET_MASK 32

// The minimum number of bits in a subnet mask is 0.
#define MIN_BITS_IN_SUBNET_MASK 0

// The default number of bits in a subnet mask is 24.
#define DEFAULT_BITS_IN_SUBNET_MASK 24

// This function calculates the number of hosts per subnet.
uint32_t calculate_hosts_per_subnet(uint32_t subnet_mask) {
    return (uint32_t)(pow(2, (32 - subnet_mask)) - 2);
}

// This function calculates the number of subnets.
uint32_t calculate_subnets(uint32_t subnet_mask) {
    return (uint32_t)(pow(2, subnet_mask));
}

// This function calculates the subnet mask from the number of hosts per subnet.
uint32_t calculate_subnet_mask(uint32_t hosts_per_subnet) {
    return (uint32_t)(32 - log2(hosts_per_subnet + 2));
}

// This function calculates the subnet mask from the number of subnets.
uint32_t calculate_subnet_mask2(uint32_t subnets) {
    return (uint32_t)(log2(subnets));
}

// This function prints the subnet calculator results.
void print_results(uint32_t ip_address, uint32_t subnet_mask, uint32_t hosts_per_subnet, uint32_t subnets) {
    printf("IP Address: %u.%u.%u.%u\n",
           (ip_address >> 24) & 0xFF,
           (ip_address >> 16) & 0xFF,
           (ip_address >> 8) & 0xFF,
           ip_address & 0xFF);
    printf("Subnet Mask: %u.%u.%u.%u\n",
           (subnet_mask >> 24) & 0xFF,
           (subnet_mask >> 16) & 0xFF,
           (subnet_mask >> 8) & 0xFF,
           subnet_mask & 0xFF);
    printf("Hosts per Subnet: %u\n", hosts_per_subnet);
    printf("Subnets: %u\n", subnets);
}

int main(int argc, char *argv[]) {
    // The IP address.
    uint32_t ip_address;

    // The subnet mask.
    uint32_t subnet_mask;

    // The number of hosts per subnet.
    uint32_t hosts_per_subnet;

    // The number of subnets.
    uint32_t subnets;

    // Get the IP address from the user.
    printf("Enter the IP address: ");
    scanf("%u.%u.%u.%u",
           &ip_address,
           &ip_address,
           &ip_address,
           &ip_address);

    // Get the subnet mask from the user.
    printf("Enter the subnet mask: ");
    scanf("%u.%u.%u.%u",
           &subnet_mask,
           &subnet_mask,
           &subnet_mask,
           &subnet_mask);

    // Calculate the hosts per subnet.
    hosts_per_subnet = calculate_hosts_per_subnet(subnet_mask);

    // Calculate the subnets.
    subnets = calculate_subnets(subnet_mask);

    // Print the results.
    print_results(ip_address, subnet_mask, hosts_per_subnet, subnets);

    return 0;
}