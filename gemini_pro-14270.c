//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <math.h>

// Data structures
typedef struct {
    unsigned int address;
    unsigned int mask;
    unsigned int prefix;
    unsigned int host_bits;
    unsigned int num_hosts;
    unsigned int network_address;
    unsigned int broadcast_address;
} subnet_info;

// Function declarations
void print_usage();
void calculate_subnet(char *ip_address, char *mask);
void print_subnet_info(subnet_info info);

// Main function
int main(int argc, char *argv[]) {
    // Check if the correct number of arguments was provided
    if (argc != 3) {
        print_usage();
        return 1;
    }

    // Calculate the subnet information
    calculate_subnet(argv[1], argv[2]);

    return 0;
}

// Function to print usage information
void print_usage() {
    printf("Usage: subnet_calculator <ip_address> <mask>\n");
    printf("Example: subnet_calculator 192.168.1.0 24\n");
}

// Function to calculate the subnet information
void calculate_subnet(char *ip_address, char *mask) {
    // Parse the IP address and mask
    unsigned int ip_address_int = inet_addr(ip_address);
    unsigned int mask_int = inet_addr(mask);

    // Calculate the prefix
    unsigned int prefix = 0;
    for (int i = 0; i < 32; i++) {
        if ((mask_int >> i) & 1) {
            prefix++;
        }
    }

    // Calculate the host bits
    unsigned int host_bits = 32 - prefix;

    // Calculate the number of hosts
    unsigned int num_hosts = pow(2, host_bits) - 2;

    // Calculate the network address
    unsigned int network_address = ip_address_int & mask_int;

    // Calculate the broadcast address
    unsigned int broadcast_address = network_address | ~mask_int;

    // Create the subnet information structure
    subnet_info info = {
        .address = ip_address_int,
        .mask = mask_int,
        .prefix = prefix,
        .host_bits = host_bits,
        .num_hosts = num_hosts,
        .network_address = network_address,
        .broadcast_address = broadcast_address
    };

    // Print the subnet information
    print_subnet_info(info);
}

// Function to print the subnet information
void print_subnet_info(subnet_info info) {
    printf("IP Address: %s\n", inet_ntoa(*(struct in_addr *)&info.address));
    printf("Mask: %s\n", inet_ntoa(*(struct in_addr *)&info.mask));
    printf("Prefix: %u\n", info.prefix);
    printf("Host Bits: %u\n", info.host_bits);
    printf("Number of Hosts: %u\n", info.num_hosts);
    printf("Network Address: %s\n", inet_ntoa(*(struct in_addr *)&info.network_address));
    printf("Broadcast Address: %s\n", inet_ntoa(*(struct in_addr *)&info.broadcast_address));
}