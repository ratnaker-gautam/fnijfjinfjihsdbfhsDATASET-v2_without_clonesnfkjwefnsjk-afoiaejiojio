//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void subnet_calculator()
{
  int network_address, subnet_mask, host_address, network_bits, subnet_bits, host_bits, broadcast_address;

  printf("Enter the network address: ");
  scanf("%d", &network_address);

  printf("Enter the subnet mask: ");
  scanf("%d", &subnet_mask);

  subnet_mask_bits(subnet_mask, &network_bits, &subnet_bits, &host_bits);

  network_address_calc(network_address, subnet_mask, &broadcast_address);

  printf("Network Address: %d\n", network_address);
  printf("Subnet Mask: %d\n", subnet_mask);
  printf("Broadcast Address: %d\n", broadcast_address);
  printf("Number of Hosts: %d\n", pow(2, host_bits) - 2);
}

void subnet_mask_bits(int subnet_mask, int *network_bits, int *subnet_bits, int *host_bits)
{
  *network_bits = 0;
  *subnet_bits = 0;
  *host_bits = 0;

  while (subnet_mask > 0)
  {
    if (subnet_mask & 1)
    {
      *subnet_bits++;
    }

    subnet_mask >>= 1;
  }

  *network_bits = 32 - *subnet_bits;
  *host_bits = 32 - *network_bits - *subnet_bits;
}

void network_address_calc(int network_address, int subnet_mask, int *broadcast_address)
{
  *broadcast_address = network_address | ~subnet_mask;
}

int main()
{
  subnet_calculator();

  return 0;
}