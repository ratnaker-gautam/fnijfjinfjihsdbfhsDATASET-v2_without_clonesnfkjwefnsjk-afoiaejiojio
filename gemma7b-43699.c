//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SUBNETS 256

typedef struct subnet_t {
  int mask_bits;
  int network_address;
  int subnet_mask;
  struct subnet_t* next;
} subnet_t;

subnet_t* subnet_add(subnet_t* head, int mask_bits, int network_address);

void subnet_print(subnet_t* head);

int main() {
  subnet_t* head = NULL;

  // Add some subnets
  subnet_add(&head, 24, 192);
  subnet_add(&head, 25, 192);
  subnet_add(&head, 26, 192);

  // Print the subnets
  subnet_print(head);

  return 0;
}

subnet_t* subnet_add(subnet_t* head, int mask_bits, int network_address) {
  subnet_t* new_subnet = malloc(sizeof(subnet_t));

  new_subnet->mask_bits = mask_bits;
  new_subnet->network_address = network_address;
  new_subnet->subnet_mask = pow(2, 32 - mask_bits) - 1;
  new_subnet->next = NULL;

  if (head == NULL) {
    head = new_subnet;
  } else {
    head->next = new_subnet;
  }

  return head;
}

void subnet_print(subnet_t* head) {
  while (head) {
    printf("  - Subnet Mask: %x\n", head->subnet_mask);
    printf("  - Network Address: %x\n", head->network_address);
    printf("  - Number of Hosts: %d\n", pow(2, 32 - head->mask_bits) - 2);
    printf("\n");
    head = head->next;
  }
}