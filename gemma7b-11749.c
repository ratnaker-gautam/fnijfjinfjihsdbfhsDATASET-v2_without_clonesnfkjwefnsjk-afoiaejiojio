//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNET_MASK_BITS 32

int main()
{
    char subnet_mask_str[MAX_SUBNET_MASK_BITS / 8 + 1];
    int subnet_mask_bits, subnet_mask_length, host_bits;
    char host_addr[16];

    // Get subnet mask from user
    printf("Enter subnet mask in CIDR notation: ");
    scanf("%s", subnet_mask_str);

    // Parse subnet mask and get number of subnet mask bits
    subnet_mask_bits = parse_subnet_mask(subnet_mask_str, &subnet_mask_length);

    // Calculate number of host bits
    host_bits = MAX_SUBNET_MASK_BITS - subnet_mask_bits;

    // Calculate host address
    calc_host_addr(subnet_mask_bits, host_addr);

    // Print subnet mask and host address
    printf("Subnet mask: %s\n", subnet_mask_str);
    printf("Host address: %s\n", host_addr);
    printf("Number of host bits: %d\n", host_bits);

    return 0;
}

int parse_subnet_mask(char *subnet_mask_str, int *subnet_mask_length)
{
    int mask_bits, i, subnet_mask_length_int;
    char *subnet_mask_ptr;

    subnet_mask_length_int = 0;
    subnet_mask_ptr = subnet_mask_str;

    // Count the number of subnet mask bits
    for (i = 0; subnet_mask_ptr[i] != '\0'; i++)
    {
        if (subnet_mask_ptr[i] >= '0' && subnet_mask_ptr[i] <= '9')
        {
            mask_bits++;
        }
    }

    // Calculate the subnet mask length
    subnet_mask_length_int = mask_bits / 8 + 1;

    *subnet_mask_length = subnet_mask_length_int;
    return mask_bits;
}

void calc_host_addr(int subnet_mask_bits, char *host_addr)
{
    int host_addr_bits, i, mask_bits, host_addr_length;
    unsigned int subnet_mask, host_addr_mask;

    // Calculate the number of host address bits
    host_addr_bits = MAX_SUBNET_MASK_BITS - subnet_mask_bits;

    // Calculate the subnet mask
    subnet_mask = ~(~0 << host_addr_bits) & 0xFFFFFFFF;

    // Calculate the host address mask
    host_addr_mask = subnet_mask & 0xFFFFFFFF;

    // Calculate the host address
    host_addr[0] = (subnet_mask & 0xff000000) >> 24;
    host_addr[1] = (subnet_mask & 0xff0000) >> 16;
    host_addr[2] = (subnet_mask & 0xff00) >> 8;
    host_addr[3] = (subnet_mask & 0xff) >> 0;

    // Set the host address length
    host_addr_length = host_addr_bits / 8 + 1;
    host_addr[host_addr_length - 1] = 0;
}