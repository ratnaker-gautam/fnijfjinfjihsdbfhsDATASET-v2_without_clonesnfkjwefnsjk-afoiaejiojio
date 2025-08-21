//Code Llama-13B DATASET v1.0 Category: Subnet Calculator ; Style: interoperable
// A unique C Subnet Calculator example program in an interoperable style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define a structure to represent a subnet
struct subnet {
    char* network_address;
    char* subnet_mask;
    char* broadcast_address;
    char* first_usable_address;
    char* last_usable_address;
    int total_hosts;
};

// Define a function to calculate the subnet information
void calculate_subnet(char* network_address, char* subnet_mask, struct subnet* result) {
    // Parse the network address and subnet mask
    int network_address_num = atoi(network_address);
    int subnet_mask_num = atoi(subnet_mask);

    // Calculate the subnet information
    int network_address_bin = network_address_num >> (32 - subnet_mask_num);
    int subnet_mask_bin = (1 << subnet_mask_num) - 1;
    int broadcast_address_bin = network_address_bin | subnet_mask_bin;
    int first_usable_address_bin = network_address_bin + 1;
    int last_usable_address_bin = broadcast_address_bin - 1;
    int total_hosts = broadcast_address_bin - first_usable_address_bin;

    // Convert the binary values to strings
    char network_address_str[32];
    sprintf(network_address_str, "%d", network_address_bin);
    char subnet_mask_str[32];
    sprintf(subnet_mask_str, "%d", subnet_mask_bin);
    char broadcast_address_str[32];
    sprintf(broadcast_address_str, "%d", broadcast_address_bin);
    char first_usable_address_str[32];
    sprintf(first_usable_address_str, "%d", first_usable_address_bin);
    char last_usable_address_str[32];
    sprintf(last_usable_address_str, "%d", last_usable_address_bin);

    // Set the subnet information in the result structure
    result->network_address = network_address_str;
    result->subnet_mask = subnet_mask_str;
    result->broadcast_address = broadcast_address_str;
    result->first_usable_address = first_usable_address_str;
    result->last_usable_address = last_usable_address_str;
    result->total_hosts = total_hosts;
}

int main() {
    // Declare a subnet structure
    struct subnet subnet;

    // Call the calculate_subnet function to calculate the subnet information
    calculate_subnet("192.168.1.0", "255.255.255.0", &subnet);

    // Print the subnet information
    printf("Network Address: %s\n", subnet.network_address);
    printf("Subnet Mask: %s\n", subnet.subnet_mask);
    printf("Broadcast Address: %s\n", subnet.broadcast_address);
    printf("First Usable Address: %s\n", subnet.first_usable_address);
    printf("Last Usable Address: %s\n", subnet.last_usable_address);
    printf("Total Hosts: %d\n", subnet.total_hosts);

    return 0;
}