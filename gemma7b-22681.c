//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char subnet_mask[MAX_BUFFER_SIZE];
    char subnet_address[MAX_BUFFER_SIZE];
    int subnet_mask_length = 0;
    int subnet_address_length = 0;
    int i = 0;
    int subnet_mask_bits[32] = {0};
    int subnet_address_bits[32] = {0};

    printf("Enter subnet mask (e.g. 255.255.255.0): ");
    fgets(subnet_mask, MAX_BUFFER_SIZE, stdin);

    printf("Enter subnet address (e.g. 192.168.1.1): ");
    fgets(subnet_address, MAX_BUFFER_SIZE, stdin);

    // Calculate subnet mask length
    for (i = 0; subnet_mask[i] != '\0'; i++)
    {
        if (subnet_mask[i] & 0x80)
        {
            subnet_mask_length++;
        }
    }

    // Calculate subnet address length
    for (i = 0; subnet_address[i] != '\0'; i++)
    {
        if (subnet_address[i] & 0x80)
        {
            subnet_address_length++;
        }
    }

    // Convert subnet mask to binary bits
    for (i = 0; i < subnet_mask_length; i++)
    {
        subnet_mask_bits[i] = (subnet_mask[i] & 0x1) << 7 - i;
    }

    // Convert subnet address to binary bits
    for (i = 0; i < subnet_address_length; i++)
    {
        subnet_address_bits[i] = (subnet_address[i] & 0x1) << 7 - i;
    }

    // Print subnet mask and address bits
    printf("Subnet mask bits: ");
    for (i = 0; i < subnet_mask_length; i++)
    {
        printf("%d ", subnet_mask_bits[i]);
    }

    printf("\nSubnet address bits: ");
    for (i = 0; i < subnet_address_length; i++)
    {
        printf("%d ", subnet_address_bits[i]);
    }

    return 0;
}