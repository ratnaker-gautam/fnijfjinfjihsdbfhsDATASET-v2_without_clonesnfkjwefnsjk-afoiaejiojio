//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char subnet_mask[MAX_BUFFER_SIZE];
    char network_address[MAX_BUFFER_SIZE];
    int subnet_mask_bits;
    int network_address_bits;
    int host_bits;
    int num_hosts;

    printf("Welcome to the C Subnet Calculator!\n");
    printf("Please enter the subnet mask (e.g. 255.255.255.0): ");
    fgets(subnet_mask, MAX_BUFFER_SIZE, stdin);

    printf("Please enter the network address (e.g. 192.168.1.1): ");
    fgets(network_address, MAX_BUFFER_SIZE, stdin);

    subnet_mask_bits = count_subnet_mask_bits(subnet_mask);
    network_address_bits = count_network_address_bits(network_address, subnet_mask);
    host_bits = 32 - subnet_mask_bits - network_address_bits;
    num_hosts = pow(2, host_bits) - 2;

    printf("Subnet Mask Bits: %d\n", subnet_mask_bits);
    printf("Network Address Bits: %d\n", network_address_bits);
    printf("Host Bits: %d\n", host_bits);
    printf("Number of Hosts: %d\n", num_hosts);

    return 0;
}

int count_subnet_mask_bits(char *subnet_mask)
{
    int num_bits = 0;
    char *mask_ptr = subnet_mask;

    while (*mask_ptr)
    {
        int mask_value = atoi(mask_ptr);
        int num_ones = __builtin_popcount(mask_value);
        num_bits += num_ones;
        mask_ptr++;
    }

    return num_bits;
}

int count_network_address_bits(char *network_address, char *subnet_mask)
{
    int num_bits = 0;
    char *address_ptr = network_address;
    char *mask_ptr = subnet_mask;

    while (*address_ptr && *mask_ptr)
    {
        int address_value = atoi(address_ptr);
        int mask_value = atoi(mask_ptr);
        int num_ones = __builtin_popcount(address_value & mask_value);
        num_bits += num_ones;
        address_ptr++;
        mask_ptr++;
    }

    return num_bits;
}