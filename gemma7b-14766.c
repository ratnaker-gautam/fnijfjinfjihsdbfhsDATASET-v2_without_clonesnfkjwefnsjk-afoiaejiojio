//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: retro
#include <stdio.h>

void main() {

  int subnet_mask, host_address, network_address, broadcast_address;
  char subnet_mask_bin[32], host_address_bin[32], network_address_bin[32], broadcast_address_bin[32];

  printf("Enter subnet mask in dotted decimal format (e.g. 255.255.255.0): ");
  scanf("%d.%d.%d.%d", &subnet_mask, &subnet_mask, &subnet_mask, &subnet_mask);

  printf("Enter host address in dotted decimal format (e.g. 192.168.1.1): ");
  scanf("%d.%d.%d.%d", &host_address, &host_address, &host_address, &host_address);

  subnet_mask_bin[0] = (subnet_mask >> 24) & 0xFF;
  subnet_mask_bin[1] = (subnet_mask >> 16) & 0xFF;
  subnet_mask_bin[2] = (subnet_mask >> 8) & 0xFF;
  subnet_mask_bin[3] = subnet_mask & 0xFF;

  network_address = (host_address & subnet_mask) >> 24;
  network_address_bin[0] = network_address & 0xFF;
  network_address_bin[1] = (network_address >> 8) & 0xFF;
  network_address_bin[2] = (network_address >> 16) & 0xFF;

  broadcast_address = (network_address | ~subnet_mask) & 0xFFF;
  broadcast_address_bin[0] = broadcast_address & 0xFF;
  broadcast_address_bin[1] = (broadcast_address >> 8) & 0xFF;
  broadcast_address_bin[2] = (broadcast_address >> 16) & 0xFF;

  printf("Subnet Mask Binary: ");
  for (int i = 0; subnet_mask_bin[i] != '\0'; i++) {
    printf("%c ", subnet_mask_bin[i]);
  }

  printf("\nHost Address Binary: ");
  for (int i = 0; host_address_bin[i] != '\0'; i++) {
    printf("%c ", host_address_bin[i]);
  }

  printf("\nNetwork Address Binary: ");
  for (int i = 0; network_address_bin[i] != '\0'; i++) {
    printf("%c ", network_address_bin[i]);
  }

  printf("\nBroadcast Address Binary: ");
  for (int i = 0; broadcast_address_bin[i] != '\0'; i++) {
    printf("%c ", broadcast_address_bin[i]);
  }

  return 0;
}