//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

// Structure to store subnet information
typedef struct subnet {
    unsigned int address;
    unsigned int netmask;
    unsigned int first_host;
    unsigned int last_host;
    unsigned int broadcast;
    int prefix_len;
    int num_hosts;
    char *name;
} subnet;

// Function to calculate subnet information recursively
subnet *calculate_subnet(unsigned int address, unsigned int netmask, int prefix_len, char *name) {
    // Allocate memory for subnet structure
    subnet *sub = (subnet *)malloc(sizeof(subnet));

    // Set subnet address
    sub->address = address;

    // Set subnet netmask
    sub->netmask = netmask;

    // Calculate prefix length
    sub->prefix_len = prefix_len;

    // Calculate first host address
    sub->first_host = address & netmask;

    // Calculate last host address
    sub->last_host = sub->first_host + (pow(2, (32 - sub->prefix_len)) - 1);

    // Calculate broadcast address
    sub->broadcast = sub->last_host + 1;

    // Calculate number of hosts
    sub->num_hosts = pow(2, (32 - sub->prefix_len)) - 2;

    // Set subnet name
    sub->name = strdup(name);

    // Return subnet structure
    return sub;
}

// Function to print subnet information
void print_subnet(subnet *sub) {
    printf("Subnet Name: %s\n", sub->name);
    printf("Subnet Address: %u.%u.%u.%u\n",
           (sub->address >> 24) & 0xFF,
           (sub->address >> 16) & 0xFF,
           (sub->address >> 8) & 0xFF,
           sub->address & 0xFF);
    printf("Subnet Netmask: %u.%u.%u.%u\n",
           (sub->netmask >> 24) & 0xFF,
           (sub->netmask >> 16) & 0xFF,
           (sub->netmask >> 8) & 0xFF,
           sub->netmask & 0xFF);
    printf("Prefix Length: %d\n", sub->prefix_len);
    printf("First Host Address: %u.%u.%u.%u\n",
           (sub->first_host >> 24) & 0xFF,
           (sub->first_host >> 16) & 0xFF,
           (sub->first_host >> 8) & 0xFF,
           sub->first_host & 0xFF);
    printf("Last Host Address: %u.%u.%u.%u\n",
           (sub->last_host >> 24) & 0xFF,
           (sub->last_host >> 16) & 0xFF,
           (sub->last_host >> 8) & 0xFF,
           sub->last_host & 0xFF);
    printf("Broadcast Address: %u.%u.%u.%u\n",
           (sub->broadcast >> 24) & 0xFF,
           (sub->broadcast >> 16) & 0xFF,
           (sub->broadcast >> 8) & 0xFF,
           sub->broadcast & 0xFF);
    printf("Number of Hosts: %d\n\n", sub->num_hosts);
}

// Function to free subnet structure
void free_subnet(subnet *sub) {
    free(sub->name);
    free(sub);
}

// Main function
int main(int argc, char **argv) {
    // Check if enough arguments are provided
    if (argc < 4) {
        printf("Usage: %s <address> <netmask> <prefix_len> [name]\n", argv[0]);
        return 1;
    }

    // Parse arguments
    unsigned int address = inet_addr(argv[1]);
    unsigned int netmask = inet_addr(argv[2]);
    int prefix_len = atoi(argv[3]);
    char *name = argc > 4 ? argv[4] : "Default Subnet";

    // Calculate subnet information
    subnet *sub = calculate_subnet(address, netmask, prefix_len, name);

    // Print subnet information
    print_subnet(sub);

    // Free subnet structure
    free_subnet(sub);

    return 0;
}