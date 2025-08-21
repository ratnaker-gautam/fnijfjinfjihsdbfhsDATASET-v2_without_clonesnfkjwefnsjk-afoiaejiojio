//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate subnet mask
int subnet_mask(int prefix_length)
{
    int mask = 0;

    // Calculate the number of bits in the subnet mask
    switch (prefix_length)
    {
        case 0:
            mask = 0;
            break;
        case 1:
            mask = 255;
            break;
        case 2:
            mask = 254;
            break;
        case 3:
            mask = 253;
            break;
        case 4:
            mask = 252;
            break;
        case 5:
            mask = 251;
            break;
        case 6:
            mask = 250;
            break;
        case 7:
            mask = 248;
            break;
        case 8:
            mask = 240;
            break;
        case 9:
            mask = 224;
            break;
        case 10:
            mask = 192;
            break;
        case 11:
            mask = 160;
            break;
        case 12:
            mask = 128;
            break;
        case 13:
            mask = 64;
            break;
        case 14:
            mask = 32;
            break;
        case 15:
            mask = 16;
            break;
        default:
            mask = -1;
    }

    return mask;
}

// Function to calculate the broadcast address
int broadcast_address(int prefix_length, int network_address)
{
    int broadcast_address = network_address | ~subnet_mask(prefix_length);

    return broadcast_address;
}

// Function to calculate the subnet address
int subnet_address(int network_address, int prefix_length)
{
    int subnet_address = network_address & subnet_mask(prefix_length);

    return subnet_address;
}

int main()
{
    int network_address = 192;
    int prefix_length = 24;

    int subnet_mask_value = subnet_mask(prefix_length);
    int broadcast_address_value = broadcast_address(prefix_length, network_address);
    int subnet_address_value = subnet_address(network_address, prefix_length);

    printf("Subnet Mask: %x\n", subnet_mask_value);
    printf("Broadcast Address: %x\n", broadcast_address_value);
    printf("Subnet Address: %x\n", subnet_address_value);

    return 0;
}