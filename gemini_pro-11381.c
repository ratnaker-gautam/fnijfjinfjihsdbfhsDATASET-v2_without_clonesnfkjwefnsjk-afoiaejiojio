//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of bits in an IPv4 address
#define MAX_BITS 32

// Define the structure of a subnet
typedef struct {
    unsigned int address;        // The IP address of the subnet
    unsigned int netmask;        // The netmask of the subnet
    unsigned int prefix_length;  // The prefix length of the subnet
    unsigned int num_hosts;      // The number of hosts in the subnet
    unsigned int broadcast;      // The broadcast address of the subnet
} subnet_t;

// Function to calculate the netmask of a subnet
unsigned int calculate_netmask(unsigned int prefix_length) {
    return (unsigned int)pow(2, MAX_BITS - prefix_length) - 1;
}

// Function to calculate the broadcast address of a subnet
unsigned int calculate_broadcast(unsigned int address, unsigned int netmask) {
    return address | ~netmask;
}

// Function to calculate the number of hosts in a subnet
unsigned int calculate_num_hosts(unsigned int prefix_length) {
    return (unsigned int)pow(2, MAX_BITS - prefix_length) - 2;
}

// Function to print the details of a subnet
void print_subnet(subnet_t *subnet) {
    printf("Subnet address: %u\n", subnet->address);
    printf("Netmask: %u\n", subnet->netmask);
    printf("Prefix length: %u\n", subnet->prefix_length);
    printf("Number of hosts: %u\n", subnet->num_hosts);
    printf("Broadcast address: %u\n", subnet->broadcast);
}

// Function to get the input from the user
void get_input(subnet_t *subnet) {
    printf("Enter the IP address of the subnet: ");
    scanf("%u", &subnet->address);

    printf("Enter the prefix length of the subnet: ");
    scanf("%u", &subnet->prefix_length);
}

// Function to calculate the subnet
void calculate_subnet(subnet_t *subnet) {
    subnet->netmask = calculate_netmask(subnet->prefix_length);
    subnet->broadcast = calculate_broadcast(subnet->address, subnet->netmask);
    subnet->num_hosts = calculate_num_hosts(subnet->prefix_length);
}

// Main function
int main() {
    subnet_t subnet;

    get_input(&subnet);
    calculate_subnet(&subnet);
    print_subnet(&subnet);

    return 0;
}