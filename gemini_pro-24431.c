//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>

void print_usage()
{
    printf("Usage: subnet_calculator <network address> <subnet mask>\n");
    printf("Example: subnet_calculator 192.168.1.0 255.255.255.0\n");
}

int main(int argc, char *argv[])
{
    // Check if the user has provided enough arguments
    if (argc != 3)
    {
        printf("Error: Invalid number of arguments\n");
        print_usage();
        return 1;
    }

    // Parse the network address and subnet mask
    struct in_addr network_address, subnet_mask;
    if (inet_aton(argv[1], &network_address) == 0)
    {
        printf("Error: Invalid network address\n");
        return 2;
    }
    if (inet_aton(argv[2], &subnet_mask) == 0)
    {
        printf("Error: Invalid subnet mask\n");
        return 3;
    }

    // Calculate the network ID and broadcast address
    struct in_addr network_id, broadcast_address;
    network_id.s_addr = network_address.s_addr & subnet_mask.s_addr;
    broadcast_address.s_addr = network_id.s_addr | ~subnet_mask.s_addr;

    // Calculate the number of hosts on the network
    unsigned int num_hosts = ntohl(broadcast_address.s_addr) - ntohl(network_id.s_addr);

    // Print the results
    printf("Network address: %s\n", inet_ntoa(network_address));
    printf("Subnet mask: %s\n", inet_ntoa(subnet_mask));
    printf("Network ID: %s\n", inet_ntoa(network_id));
    printf("Broadcast address: %s\n", inet_ntoa(broadcast_address));
    printf("Number of hosts: %u\n", num_hosts);

    return 0;
}