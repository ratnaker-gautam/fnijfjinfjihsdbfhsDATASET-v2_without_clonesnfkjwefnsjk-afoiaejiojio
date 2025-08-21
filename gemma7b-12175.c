//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNET_MASK_BITS 32

int main()
{
    char subnet_mask[MAX_SUBNET_MASK_BITS / 8 + 1];
    int subnet_mask_bits, address_bits, prefix_length, host_bits;

    printf("Enter subnet mask in CIDR notation (e.g. 255.255.255.0 for /8): ");
    scanf("%s", subnet_mask);

    subnet_mask_bits = count_subnet_mask_bits(subnet_mask);
    address_bits = 32 - subnet_mask_bits;
    prefix_length = 32 - subnet_mask_bits;
    host_bits = address_bits - 1;

    printf("Subnet mask in binary: ");
    print_subnet_mask(subnet_mask);

    printf("Number of address bits: %d\n", address_bits);
    printf("Prefix length: %d\n", prefix_length);
    printf("Number of host bits: %d\n", host_bits);

    return 0;
}

int count_subnet_mask_bits(char *subnet_mask)
{
    int bits = 0;

    while (*subnet_mask)
    {
        int mask_byte = *subnet_mask & 0xFF;
        int mask_bits = count_set_bits(mask_byte);
        bits += mask_bits;
        subnet_mask++;
    }

    return bits;
}

void print_subnet_mask(char *subnet_mask)
{
    while (*subnet_mask)
    {
        int mask_byte = *subnet_mask & 0xFF;
        print_binary(mask_byte);
        subnet_mask++;
    }
}

int count_set_bits(int number)
{
    int bits = 0;

    while (number)
    {
        if (number & 1)
        {
            bits++;
        }
        number >>= 1;
    }

    return bits;
}

void print_binary(int number)
{
    char binary[32] = "";

    for (int i = 0; i < 32; i++)
    {
        binary[i] = (number & 1) ? '1' : '0';
        number >>= 1;
    }

    printf("%s", binary);
}