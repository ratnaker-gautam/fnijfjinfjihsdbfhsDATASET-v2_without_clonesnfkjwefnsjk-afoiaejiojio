//Code Llama-13B DATASET v1.0 Category: Subnet Calculator ; Style: real-life
/*
 * Unique C Subnet Calculator Example Program
 */

#include <stdio.h>
#include <stdlib.h>

// Function to calculate the subnet mask
int calculate_subnet_mask(int subnet_id, int subnet_size) {
    return (int)pow(2, 32 - subnet_size) - subnet_id;
}

// Function to calculate the first IP address in a subnet
int calculate_first_ip_address(int subnet_id, int subnet_size) {
    return subnet_id * (int)pow(2, 32 - subnet_size);
}

// Function to calculate the last IP address in a subnet
int calculate_last_ip_address(int subnet_id, int subnet_size) {
    return (subnet_id + (int)pow(2, subnet_size) - 1) * (int)pow(2, 32 - subnet_size);
}

// Function to calculate the broadcast address in a subnet
int calculate_broadcast_address(int subnet_id, int subnet_size) {
    return (subnet_id + (int)pow(2, subnet_size) - 1) * (int)pow(2, 32 - subnet_size) - 1;
}

int main() {
    int subnet_id, subnet_size;

    // Get the subnet ID and size from the user
    printf("Enter the subnet ID: ");
    scanf("%d", &subnet_id);
    printf("Enter the subnet size: ");
    scanf("%d", &subnet_size);

    // Calculate the subnet mask, first IP address, last IP address, and broadcast address
    int subnet_mask = calculate_subnet_mask(subnet_id, subnet_size);
    int first_ip_address = calculate_first_ip_address(subnet_id, subnet_size);
    int last_ip_address = calculate_last_ip_address(subnet_id, subnet_size);
    int broadcast_address = calculate_broadcast_address(subnet_id, subnet_size);

    // Print the results
    printf("Subnet mask: %d.%d.%d.%d\n", (subnet_mask >> 24) & 0xFF, (subnet_mask >> 16) & 0xFF, (subnet_mask >> 8) & 0xFF, subnet_mask & 0xFF);
    printf("First IP address: %d.%d.%d.%d\n", (first_ip_address >> 24) & 0xFF, (first_ip_address >> 16) & 0xFF, (first_ip_address >> 8) & 0xFF, first_ip_address & 0xFF);
    printf("Last IP address: %d.%d.%d.%d\n", (last_ip_address >> 24) & 0xFF, (last_ip_address >> 16) & 0xFF, (last_ip_address >> 8) & 0xFF, last_ip_address & 0xFF);
    printf("Broadcast address: %d.%d.%d.%d\n", (broadcast_address >> 24) & 0xFF, (broadcast_address >> 16) & 0xFF, (broadcast_address >> 8) & 0xFF, broadcast_address & 0xFF);

    return 0;
}