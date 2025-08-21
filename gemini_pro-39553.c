//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of subnets
#define MAX_SUBNETS 100

// Define the structure of a subnet
typedef struct {
    unsigned int subnet_address;
    unsigned int subnet_mask;
    unsigned int subnet_size;
    unsigned int number_of_hosts;
} subnet_t;

// Function to calculate the subnet address
unsigned int calculate_subnet_address(unsigned int ip_address, unsigned int subnet_mask) {
    return ip_address & subnet_mask;
}

// Function to calculate the subnet mask
unsigned int calculate_subnet_mask(unsigned int number_of_subnets) {
    unsigned int subnet_mask = 0xFFFFFFFF;
    while (number_of_subnets > 0) {
        subnet_mask = subnet_mask >> 1;
        number_of_subnets = number_of_subnets >> 1;
    }
    return subnet_mask;
}

// Function to calculate the subnet size
unsigned int calculate_subnet_size(unsigned int subnet_mask) {
    unsigned int subnet_size = 0;
    while (subnet_mask > 0) {
        subnet_mask = subnet_mask >> 1;
        subnet_size++;
    }
    return subnet_size;
}

// Function to calculate the number of hosts
unsigned int calculate_number_of_hosts(unsigned int subnet_mask) {
    return pow(2, 32 - subnet_mask) - 2;
}

// Function to print the subnet information
void print_subnet_information(subnet_t subnet) {
    printf("Subnet address: %u.%u.%u.%u\n",
        (subnet.subnet_address >> 24) & 0xFF,
        (subnet.subnet_address >> 16) & 0xFF,
        (subnet.subnet_address >> 8) & 0xFF,
        subnet.subnet_address & 0xFF);
    printf("Subnet mask: %u.%u.%u.%u\n",
        (subnet.subnet_mask >> 24) & 0xFF,
        (subnet.subnet_mask >> 16) & 0xFF,
        (subnet.subnet_mask >> 8) & 0xFF,
        subnet.subnet_mask & 0xFF);
    printf("Subnet size: %u\n", subnet.subnet_size);
    printf("Number of hosts: %u\n", subnet.number_of_hosts);
}

// Function to calculate the subnets
void calculate_subnets(unsigned int ip_address, unsigned int number_of_subnets) {
    // Calculate the subnet mask
    unsigned int subnet_mask = calculate_subnet_mask(number_of_subnets);

    // Calculate the subnet size
    unsigned int subnet_size = calculate_subnet_size(subnet_mask);

    // Calculate the number of hosts
    unsigned int number_of_hosts = calculate_number_of_hosts(subnet_mask);

    // Create an array of subnets
    subnet_t subnets[MAX_SUBNETS];

    // Calculate the subnet addresses
    for (int i = 0; i < number_of_subnets; i++) {
        subnets[i].subnet_address = calculate_subnet_address(ip_address, subnet_mask);
        subnets[i].subnet_mask = subnet_mask;
        subnets[i].subnet_size = subnet_size;
        subnets[i].number_of_hosts = number_of_hosts;

        // Increment the IP address
        ip_address += subnet_size;
    }

    // Print the subnet information
    for (int i = 0; i < number_of_subnets; i++) {
        print_subnet_information(subnets[i]);
        printf("\n");
    }
}

int main() {
    // Define the IP address
    unsigned int ip_address = 0xC0A80101;

    // Define the number of subnets
    unsigned int number_of_subnets = 4;

    // Calculate the subnets
    calculate_subnets(ip_address, number_of_subnets);

    return 0;
}