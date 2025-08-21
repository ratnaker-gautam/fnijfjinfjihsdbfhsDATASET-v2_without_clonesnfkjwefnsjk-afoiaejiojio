//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    int subnet_mask_bits, network_address_bits, host_address_bits, subnet_mask_value, network_address_value, host_address_value, broadcast_address_value;
    int i, j, k, l, m, n, o;
    float probability;

    printf("Enter the subnet mask bits: ");
    scanf("%d", &subnet_mask_bits);

    printf("Enter the network address bits: ");
    scanf("%d", &network_address_bits);

    printf("Enter the host address bits: ");
    scanf("%d", &host_address_bits);

    subnet_mask_value = pow(2, subnet_mask_bits) - 1;
    network_address_value = (subnet_mask_value & (~0 << network_address_bits)) >> network_address_bits;
    host_address_value = pow(2, host_address_bits) - 1 - network_address_value;
    broadcast_address_value = network_address_value | ~subnet_mask_value;

    printf("Subnet Mask: ");
    for (i = 0; i < subnet_mask_bits; i++)
    {
        printf("%d ", (subnet_mask_value & (1 << i)) ? 1 : 0);
    }

    printf("\nNetwork Address: ");
    for (i = 0; i < network_address_bits; i++)
    {
        printf("%d ", (network_address_value & (1 << i)) ? 1 : 0);
    }

    printf("\nHost Address: ");
    for (i = 0; i < host_address_bits; i++)
    {
        printf("%d ", (host_address_value & (1 << i)) ? 1 : 0);
    }

    printf("\nBroadcast Address: ");
    for (i = 0; i < subnet_mask_bits; i++)
    {
        printf("%d ", (broadcast_address_value & (1 << i)) ? 1 : 0);
    }

    printf("\nProbability of a Random Host being in the Same Subnet as a Given Host: ");
    probability = (host_address_value & subnet_mask_value) ? 1 : 0;
    printf("%f", probability);

    return 0;
}