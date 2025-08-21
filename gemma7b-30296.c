//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  char subnet_mask[32];
  int subnet_mask_length = 0;
  char subnet_address[16];
  int subnet_address_length = 0;
  int network_address_length = 0;
  int host_address_length = 0;
  char network_address[32];
  char host_address[64];

  printf("Enter subnet mask (e.g. 255.255.255.0): ");
  scanf("%s", subnet_mask);

  subnet_mask_length = subnet_mask_length_calculator(subnet_mask);

  printf("Enter subnet address (e.g. 192.168.1.1): ");
  scanf("%s", subnet_address);

  subnet_address_length = subnet_address_length_calculator(subnet_address);

  network_address_length = network_address_length_calculator(subnet_mask, subnet_address);

  host_address_length = host_address_length_calculator(subnet_mask, subnet_address);

  network_address[0] = '\0';
  host_address[0] = '\0';

  network_address_calculator(subnet_mask, subnet_address, network_address);

  host_address_calculator(subnet_mask, subnet_address, host_address);

  printf("Network Address: %s\n", network_address);
  printf("Host Address: %s\n", host_address);

  return 0;
}

int subnet_mask_length_calculator(char *subnet_mask) {
  int i = 0;
  while (subnet_mask[i] != '\0') {
    i++;
  }
  return i;
}

int subnet_address_length_calculator(char *subnet_address) {
  int i = 0;
  while (subnet_address[i] != '\0') {
    i++;
  }
  return i;
}

int network_address_length_calculator(char *subnet_mask, char *subnet_address) {
  int subnet_mask_length = subnet_mask_length_calculator(subnet_mask);
  int subnet_address_length = subnet_address_length_calculator(subnet_address);
  return subnet_mask_length - subnet_address_length;
}

int host_address_length_calculator(char *subnet_mask, char *subnet_address) {
  int subnet_mask_length = subnet_mask_length_calculator(subnet_mask);
  return subnet_mask_length - 1 - subnet_address_length_calculator(subnet_address);
}

void network_address_calculator(char *subnet_mask, char *subnet_address, char *network_address) {
  int subnet_mask_length = subnet_mask_length_calculator(subnet_mask);
  int subnet_address_length = subnet_address_length_calculator(subnet_address);
  int network_address_length = network_address_length_calculator(subnet_mask, subnet_address);

  memcpy(network_address, subnet_address, network_address_length);
  network_address[network_address_length - 1] = 0;
}

void host_address_calculator(char *subnet_mask, char *subnet_address, char *host_address) {
  int subnet_mask_length = subnet_mask_length_calculator(subnet_mask);
  int subnet_address_length = subnet_address_length_calculator(subnet_address);
  int host_address_length = host_address_length_calculator(subnet_mask, subnet_address);

  memcpy(host_address, subnet_address, subnet_address_length);
  host_address[subnet_address_length] = 0;
  host_address[subnet_address_length + 1] = 0;
}