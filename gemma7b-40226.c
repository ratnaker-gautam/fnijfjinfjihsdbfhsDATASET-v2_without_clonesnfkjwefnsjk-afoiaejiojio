//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    int network_address, subnet_mask, broadcast_address, host_address;
    char subnet_mask_binary[32] = {0};
    int i, subnet_mask_length = 0;

    printf("Enter the network address: ");
    scanf("%d", &network_address);

    printf("Enter the subnet mask: ");
    scanf("%d", &subnet_mask);

    subnet_mask_length = calculate_subnet_mask_length(subnet_mask);

    calculate_subnet_mask_binary(subnet_mask, subnet_mask_binary);

    broadcast_address = calculate_broadcast_address(network_address, subnet_mask);

    host_address = calculate_host_address(network_address, subnet_mask);

    printf("Network Address: %d\n", network_address);
    printf("Subnet Mask: %d/%d\n", subnet_mask, subnet_mask_length);
    printf("Broadcast Address: %d\n", broadcast_address);
    printf("Host Address Range: %d - %d\n", host_address, host_address + host_address_count(subnet_mask));

    return 0;
}

int calculate_subnet_mask_length(int subnet_mask)
{
    int length = 0;

    while (subnet_mask & 1)
    {
        subnet_mask >>= 1;
        length++;
    }

    return length;
}

void calculate_subnet_mask_binary(int subnet_mask, char *subnet_mask_binary)
{
    int i = 0;

    for (i = 0; i < 32; i++)
    {
        subnet_mask_binary[i] = (subnet_mask & 1) ? '1' : '0';
        subnet_mask >>= 1;
    }
}

int calculate_broadcast_address(int network_address, int subnet_mask)
{
    int broadcast_address = network_address | ~subnet_mask;

    return broadcast_address;
}

int calculate_host_address(int network_address, int subnet_mask)
{
    int host_address = (network_address & ~subnet_mask) + 1;

    return host_address;
}

int host_address_count(int subnet_mask)
{
    int host_address_count = ( subnet_mask & 0x1F ) + 1;

    return host_address_count;
}