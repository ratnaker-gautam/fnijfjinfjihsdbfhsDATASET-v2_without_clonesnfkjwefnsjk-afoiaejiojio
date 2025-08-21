//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int subnet, mask, host;
    char subnet_mask[12];

    printf("Enter subnet mask in CIDR notation (e.g. 255.255.255.0/24): ");
    scanf("%s", subnet_mask);

    // Convert subnet mask to binary
    subnet_mask_to_bin(subnet_mask, &subnet, &mask);

    // Calculate host bits
    host = 32 - subnet - mask;

    // Print results
    printf("Subnet: %d\n", subnet);
    printf("Mask: %d\n", mask);
    printf("Host bits: %d\n", host);
    printf("Number of hosts: %d\n", pow(2, host) - 2);

    return 0;
}

void subnet_mask_to_bin(char *subnet_mask, int *subnet, int *mask)
{
    int i, n = 0, subnet_mask_int, mask_int;

    subnet_mask_int = atoi(subnet_mask);
    mask_int = subnet_mask_int & 0xFFFFFFFF;

    *subnet = mask_int >> 24;
    *mask = (mask_int & 0xff0000) >> 16;
    *mask &= 0xff;

    n = mask_int & 0xffff;
    for (i = 0; i < n; i++)
    {
        if (mask_int & 1)
        {
            printf("1");
        }
        else
        {
            printf("0");
        }
        mask_int >>= 1;
    }
    printf("\n");
}