//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_SUBNET_SIZE 255

int main()
{
    char subnet_mask[MAX_SUBNET_SIZE + 1];
    char subnet_address[MAX_SUBNET_SIZE + 1];
    int subnet_mask_length;
    int subnet_address_length;
    int i;
    int mask_valid = 0;
    int address_valid = 0;

    // Get the subnet mask and address from the user
    printf("Enter the subnet mask (e.g. 255.255.255.0): ");
    fgets(subnet_mask, MAX_SUBNET_SIZE + 1, stdin);

    printf("Enter the subnet address (e.g. 192.168.1.1): ");
    fgets(subnet_address, MAX_SUBNET_SIZE + 1, stdin);

    // Check if the subnet mask is valid
    subnet_mask_length = strlen(subnet_mask);
    for (i = 0; i < subnet_mask_length; i++)
    {
        if (subnet_mask[i] < 0 || subnet_mask[i] > 255)
        {
            mask_valid = 0;
        }
    }

    // Check if the subnet address is valid
    subnet_address_length = strlen(subnet_address);
    for (i = 0; i < subnet_address_length; i++)
    {
        if (subnet_address[i] < 0 || subnet_address[i] > 255)
        {
            address_valid = 0;
        }
    }

    // If the subnet mask and address are valid, calculate the subnet mask and address
    if (mask_valid && address_valid)
    {
        // Calculate the subnet mask
        subnet_mask_length = atoi(subnet_mask);
        subnet_mask_length = 32 - subnet_mask_length;
        for (i = 0; i < subnet_mask_length; i++)
        {
            subnet_mask[i] = 255;
        }

        // Calculate the subnet address
        subnet_address_length = atoi(subnet_address);
        subnet_address_length = 32 - subnet_address_length;
        for (i = 0; i < subnet_address_length; i++)
        {
            subnet_address[i] = 0;
        }

        // Print the subnet mask and address
        printf("Subnet mask: %s\n", subnet_mask);
        printf("Subnet address: %s\n", subnet_address);
    }
    else
    {
        printf("Error: Invalid subnet mask or address.\n");
    }

    return 0;
}