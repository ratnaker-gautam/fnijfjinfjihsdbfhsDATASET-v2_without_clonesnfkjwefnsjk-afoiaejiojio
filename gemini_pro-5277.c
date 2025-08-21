//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct subnet {
  unsigned int ip_address;
  unsigned int subnet_mask;
  unsigned int network_address;
  unsigned int broadcast_address;
  unsigned int host_min;
  unsigned int host_max;
  unsigned int num_hosts;
} subnet_t;

void print_subnet(subnet_t *subnet) {
  printf("IP Address: %u.%u.%u.%u\n",
    (subnet->ip_address >> 24) & 0xFF,
    (subnet->ip_address >> 16) & 0xFF,
    (subnet->ip_address >> 8) & 0xFF,
    subnet->ip_address & 0xFF);

  printf("Subnet Mask: %u.%u.%u.%u\n",
    (subnet->subnet_mask >> 24) & 0xFF,
    (subnet->subnet_mask >> 16) & 0xFF,
    (subnet->subnet_mask >> 8) & 0xFF,
    subnet->subnet_mask & 0xFF);

  printf("Network Address: %u.%u.%u.%u\n",
    (subnet->network_address >> 24) & 0xFF,
    (subnet->network_address >> 16) & 0xFF,
    (subnet->network_address >> 8) & 0xFF,
    subnet->network_address & 0xFF);

  printf("Broadcast Address: %u.%u.%u.%u\n",
    (subnet->broadcast_address >> 24) & 0xFF,
    (subnet->broadcast_address >> 16) & 0xFF,
    (subnet->broadcast_address >> 8) & 0xFF,
    subnet->broadcast_address & 0xFF);

  printf("Host Min: %u.%u.%u.%u\n",
    (subnet->host_min >> 24) & 0xFF,
    (subnet->host_min >> 16) & 0xFF,
    (subnet->host_min >> 8) & 0xFF,
    subnet->host_min & 0xFF);

  printf("Host Max: %u.%u.%u.%u\n",
    (subnet->host_max >> 24) & 0xFF,
    (subnet->host_max >> 16) & 0xFF,
    (subnet->host_max >> 8) & 0xFF,
    subnet->host_max & 0xFF);

  printf("Number of Hosts: %u\n", subnet->num_hosts);
}

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <ip address> <subnet mask>\n", argv[0]);
    return EXIT_FAILURE;
  }

  char *ip_address_str = argv[1];
  char *subnet_mask_str = argv[2];

  unsigned int ip_address;
  if (inet_aton(ip_address_str, (struct in_addr *) &ip_address) == 0) {
    fprintf(stderr, "Invalid IP address: %s\n", ip_address_str);
    return EXIT_FAILURE;
  }

  unsigned int subnet_mask;
  if (inet_aton(subnet_mask_str, (struct in_addr *) &subnet_mask) == 0) {
    fprintf(stderr, "Invalid subnet mask: %s\n", subnet_mask_str);
    return EXIT_FAILURE;
  }

  subnet_t subnet;
  subnet.ip_address = ip_address;
  subnet.subnet_mask = subnet_mask;
  subnet.network_address = subnet.ip_address & subnet.subnet_mask;
  subnet.broadcast_address = subnet.network_address | ~subnet.subnet_mask;
  subnet.host_min = subnet.network_address + 1;
  subnet.host_max = subnet.broadcast_address - 1;
  subnet.num_hosts = (subnet.broadcast_address - subnet.network_address) - 1;

  printf("Subnet Calculator\n");
  printf("------------------\n");

  print_subnet(&subnet);

  return EXIT_SUCCESS;
}