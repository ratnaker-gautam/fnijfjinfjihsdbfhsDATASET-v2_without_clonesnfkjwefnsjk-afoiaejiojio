//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  char subnet[256];
  char mask[256];
  char host[256];

  printf("Enter subnet mask: ");
  scanf("%s", mask);

  printf("Enter host address: ");
  scanf("%s", host);

  subnet_calculator(subnet, mask, host);

  return 0;
}

void subnet_calculator(char *subnet, char *mask, char *host) {
  int subnet_mask_length = get_subnet_mask_length(mask);

  subnet_calculator_internal(subnet, mask, host, subnet_mask_length);
}

void subnet_calculator_internal(char *subnet, char *mask, char *host, int subnet_mask_length) {
  int subnet_mask_bits = get_subnet_mask_bits(mask);
  int host_bits = get_host_bits(subnet_mask_bits);

  sprintf(subnet, "%s/%d", host, host_bits);
}

int get_subnet_mask_length(char *mask) {
  int i = 0;
  while (mask[i] != '/') {
    i++;
  }
  return i;
}

int get_subnet_mask_bits(char *mask) {
  int mask_length = get_subnet_mask_length(mask);
  int mask_bits = 0;
  for (int i = 0; i < mask_length; i++) {
    mask_bits += mask[i] - '0';
  }
  return mask_bits;
}

int get_host_bits(int subnet_mask_bits) {
  return 32 - subnet_mask_bits;
}