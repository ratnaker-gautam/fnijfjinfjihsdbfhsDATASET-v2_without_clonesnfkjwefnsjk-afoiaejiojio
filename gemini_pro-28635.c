//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Structure to store subnet information
typedef struct {
    unsigned int address;
    unsigned int netmask;
    unsigned int broadcast;
    unsigned int usable_hosts;
} subnet_info;

// Function to calculate subnet information
subnet_info calculate_subnet(unsigned int address, unsigned int cidr) {
    // Calculate the netmask
    unsigned int netmask = 0xFFFFFFFF << (32 - cidr);

    // Calculate the broadcast address
    unsigned int broadcast = address | ~netmask;

    // Calculate the usable hosts
    unsigned int usable_hosts = pow(2, 32 - cidr) - 2;

    // Return the subnet information
    return (subnet_info) {address, netmask, broadcast, usable_hosts};
}

// Function to print subnet information
void print_subnet_info(subnet_info subnet) {
    // Convert the address to a dotted-decimal string
    char address_str[16];
    sprintf(address_str, "%u.%u.%u.%u",
            (subnet.address >> 24) & 0xFF,
            (subnet.address >> 16) & 0xFF,
            (subnet.address >> 8) & 0xFF,
            subnet.address & 0xFF);

    // Convert the netmask to a dotted-decimal string
    char netmask_str[16];
    sprintf(netmask_str, "%u.%u.%u.%u",
            (subnet.netmask >> 24) & 0xFF,
            (subnet.netmask >> 16) & 0xFF,
            (subnet.netmask >> 8) & 0xFF,
            subnet.netmask & 0xFF);

    // Convert the broadcast address to a dotted-decimal string
    char broadcast_str[16];
    sprintf(broadcast_str, "%u.%u.%u.%u",
            (subnet.broadcast >> 24) & 0xFF,
            (subnet.broadcast >> 16) & 0xFF,
            (subnet.broadcast >> 8) & 0xFF,
            subnet.broadcast & 0xFF);

    // Print the subnet information
    printf("Address: %s\n", address_str);
    printf("Netmask: %s\n", netmask_str);
    printf("Broadcast: %s\n", broadcast_str);
    printf("Usable Hosts: %u\n", subnet.usable_hosts);
}

// Main function
int main() {
    // Get the address and CIDR from the user
    unsigned int address;
    unsigned int cidr;
    printf("Enter the IP address: ");
    scanf("%u", &address);
    printf("Enter the CIDR: ");
    scanf("%u", &cidr);

    // Calculate the subnet information
    subnet_info subnet = calculate_subnet(address, cidr);

    // Print the subnet information
    print_subnet_info(subnet);

    return 0;
}