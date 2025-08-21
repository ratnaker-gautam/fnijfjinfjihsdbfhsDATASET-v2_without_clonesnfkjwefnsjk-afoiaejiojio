//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the structure of a subnet
typedef struct {
    unsigned int network_address;
    unsigned int subnet_mask;
    unsigned int broadcast_address;
    unsigned int first_usable_address;
    unsigned int last_usable_address;
    unsigned int total_addresses;
    unsigned int usable_addresses;
} subnet_t;

// Define the function to calculate the subnet
subnet_t calculate_subnet(unsigned int ip_address, unsigned int subnet_mask) {
    // Check if the IP address and subnet mask are valid
    if (ip_address == 0 || subnet_mask == 0) {
        printf("Invalid IP address or subnet mask.\n");
        exit(1);
    }

    // Calculate the network address
    unsigned int network_address = ip_address & subnet_mask;

    // Calculate the broadcast address
    unsigned int broadcast_address = network_address | ~subnet_mask;

    // Calculate the first usable address
    unsigned int first_usable_address = network_address + 1;

    // Calculate the last usable address
    unsigned int last_usable_address = broadcast_address - 1;

    // Calculate the total number of addresses
    unsigned int total_addresses = pow(2, 32 - subnet_mask);

    // Calculate the number of usable addresses
    unsigned int usable_addresses = total_addresses - 2;

    // Return the subnet
    subnet_t subnet;
    subnet.network_address = network_address;
    subnet.subnet_mask = subnet_mask;
    subnet.broadcast_address = broadcast_address;
    subnet.first_usable_address = first_usable_address;
    subnet.last_usable_address = last_usable_address;
    subnet.total_addresses = total_addresses;
    subnet.usable_addresses = usable_addresses;
    return subnet;
}

// Define the function to print the subnet
void print_subnet(subnet_t subnet) {
    printf("Network address: %u.%u.%u.%u\n",
        (subnet.network_address >> 24) & 0xFF,
        (subnet.network_address >> 16) & 0xFF,
        (subnet.network_address >> 8) & 0xFF,
        subnet.network_address & 0xFF);
    printf("Subnet mask: %u.%u.%u.%u\n",
        (subnet.subnet_mask >> 24) & 0xFF,
        (subnet.subnet_mask >> 16) & 0xFF,
        (subnet.subnet_mask >> 8) & 0xFF,
        subnet.subnet_mask & 0xFF);
    printf("Broadcast address: %u.%u.%u.%u\n",
        (subnet.broadcast_address >> 24) & 0xFF,
        (subnet.broadcast_address >> 16) & 0xFF,
        (subnet.broadcast_address >> 8) & 0xFF,
        subnet.broadcast_address & 0xFF);
    printf("First usable address: %u.%u.%u.%u\n",
        (subnet.first_usable_address >> 24) & 0xFF,
        (subnet.first_usable_address >> 16) & 0xFF,
        (subnet.first_usable_address >> 8) & 0xFF,
        subnet.first_usable_address & 0xFF);
    printf("Last usable address: %u.%u.%u.%u\n",
        (subnet.last_usable_address >> 24) & 0xFF,
        (subnet.last_usable_address >> 16) & 0xFF,
        (subnet.last_usable_address >> 8) & 0xFF,
        subnet.last_usable_address & 0xFF);
    printf("Total addresses: %u\n", subnet.total_addresses);
    printf("Usable addresses: %u\n", subnet.usable_addresses);
}

// Define the main function
int main() {
    // Get the IP address and subnet mask from the user
    unsigned int ip_address, subnet_mask;
    printf("Enter the IP address: ");
    scanf("%u", &ip_address);
    printf("Enter the subnet mask: ");
    scanf("%u", &subnet_mask);

    // Calculate the subnet
    subnet_t subnet = calculate_subnet(ip_address, subnet_mask);

    // Print the subnet
    print_subnet(subnet);

    return 0;
}