//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char subnet[20];
    int mask, host, i, j, subnet_mask_length, prefix_length;
    printf("Enter subnet mask in CIDR notation:");
    scanf("%s", subnet);

    // Calculate subnet mask length
    subnet_mask_length = 32 - count_bits(subnet);

    // Calculate prefix length
    prefix_length = subnet_mask_length - 1;

    // Calculate number of hosts
    host = pow(2, 32 - subnet_mask_length) - 2;

    // Print results
    printf("\nSubnet Mask Length: %d", subnet_mask_length);
    printf("\nPrefix Length: %d", prefix_length);
    printf("\nNumber of Hosts: %d", host);
    printf("\n");

    return 0;
}

int count_bits(char *subnet)
{
    int num_bits = 0;
    char mask_bin[32];

    // Convert subnet mask to binary
    subnet_to_bin(subnet, mask_bin);

    // Count number of set bits
    for (int i = 0; i < 32; i++)
    {
        if (mask_bin[i] == '1')
            num_bits++;
    }

    return num_bits;
}

void subnet_to_bin(char *subnet, char *mask_bin)
{
    int i = 0;
    char subnet_mask[32];

    // Convert subnet mask to binary
    subnet_mask_bin(subnet, subnet_mask);

    // Copy binary mask to output
    for (i = 0; i < 32; i++)
    {
        mask_bin[i] = subnet_mask[i];
    }
}

void subnet_mask_bin(char *subnet, char *subnet_mask)
{
    int i, mask_length = 0;

    // Calculate mask length
    mask_length = 32 - count_bits(subnet);

    // Initialize subnet mask
    subnet_mask[0] = '\0';

    // Set mask bits
    for (i = 0; i < mask_length; i++)
    {
        subnet_mask[i] = '1';
    }
}