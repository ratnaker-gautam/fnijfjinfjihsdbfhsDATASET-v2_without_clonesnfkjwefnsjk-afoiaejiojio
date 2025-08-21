//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int network_address, subnet_mask, broadcast_address, host_address, num_hosts;

    printf("Enter the network address: ");
    scanf("%d", &network_address);

    printf("Enter the subnet mask: ");
    scanf("%d", &subnet_mask);

    subnet_mask_calculator(network_address, subnet_mask, &broadcast_address, &host_address, &num_hosts);

    printf("Broadcast address: %d\n", broadcast_address);
    printf("Host address: %d\n", host_address);
    printf("Number of hosts: %d\n", num_hosts);

    return 0;
}

void subnet_mask_calculator(int network_address, int subnet_mask, int *broadcast_address, int *host_address, int *num_hosts)
{
    int subnet_mask_bits, num_usable_hosts, num_hosts_per_subnet;

    subnet_mask_bits = count_set_bits(subnet_mask);
    num_usable_hosts = pow(2, 32 - subnet_mask_bits) - 2;
    num_hosts_per_subnet = num_usable_hosts / num_hosts_per_subnet;

    *broadcast_address = network_address | ~(~0 << (32 - subnet_mask_bits)) & 0xFFF;
    *host_address = network_address & ~(~0 << (32 - subnet_mask_bits)) | 1;
    *num_hosts = num_usable_hosts - 2;
}

int count_set_bits(int number)
{
    int count = 0;

    while (number)
    {
        if (number & 1)
        {
            count++;
        }

        number >>= 1;
    }

    return count;
}