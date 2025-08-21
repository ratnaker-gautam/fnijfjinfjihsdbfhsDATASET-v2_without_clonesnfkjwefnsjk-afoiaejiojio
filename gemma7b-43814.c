//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define subnet calculator function
int subnet_calculator(char *subnet_address)
{
    int mask_bits = 0, network_bits = 0, host_bits = 0;
    char subnet_mask[16] = "";

    // Extract the subnet mask from the subnet address
    subnet_mask_extractor(subnet_address, subnet_mask);

    // Calculate the number of mask bits
    mask_bits = count_mask_bits(subnet_mask);

    // Calculate the number of network bits
    network_bits = mask_bits - host_bits;

    // Calculate the number of host bits
    host_bits = 32 - mask_bits;

    // Print the subnet information
    printf("Subnet Address: %s\n", subnet_address);
    printf("Subnet Mask: %s\n", subnet_mask);
    printf("Number of Mask Bits: %d\n", mask_bits);
    printf("Number of Network Bits: %d\n", network_bits);
    printf("Number of Host Bits: %d\n", host_bits);

    return 0;
}

// Subnet mask extractor function
void subnet_mask_extractor(char *subnet_address, char *subnet_mask)
{
    int i = 0;
    char *ptr = subnet_address;

    // Skip the network address
    ptr = strchr(ptr, '/') + 1;

    // Extract the subnet mask
    for (i = 0; *ptr != '\0'; i++)
    {
        subnet_mask[i] = *ptr;
        ptr++;
    }

    subnet_mask[i] = '\0';
}

// Count mask bits function
int count_mask_bits(char *subnet_mask)
{
    int mask_bits = 0;
    char *ptr = subnet_mask;

    // Iterate over the subnet mask bits
    for (ptr = subnet_mask; *ptr != '\0'; ptr++)
    {
        if (*ptr == '1')
            mask_bits++;
    }

    return mask_bits;
}

int main()
{
    char subnet_address[64] = "192.168.1.0/24";

    subnet_calculator(subnet_address);

    return 0;
}