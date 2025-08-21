//MISTRAL-7B DATASET v1.0 Category: Subnet Calculator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define SUBNET_SIZE 10
#define IP_SIZE 4
#define MASK_SIZE 4

typedef struct {
    unsigned int ip[IP_SIZE];
    unsigned int mask[MASK_SIZE];
    unsigned int broadcast[IP_SIZE];
} Subnet;

void subnet_calculator(Subnet *subnet, unsigned int ip[], unsigned int mask[]) {
    int i;

    for (i = 0; i < IP_SIZE; i++) {
        subnet->ip[i] = ip[i];
    }

    for (i = 0; i < MASK_SIZE; i++) {
        subnet->mask[i] = mask[i];
    }

    for (i = 0; i < IP_SIZE; i++) {
        subnet->broadcast[i] = ip[i] | mask[i];
    }
}

void print_subnet(Subnet subnet) {
    int i;

    printf("IP Address: ");
    for (i = 0; i < IP_SIZE; i++) {
        printf("%d.", subnet.ip[i]);
    }
    printf("\n");

    printf("Subnet Mask: ");
    for (i = 0; i < MASK_SIZE; i++) {
        printf("%d.", subnet.mask[i]);
    }
    printf("\n");

    printf("Broadcast Address: ");
    for (i = 0; i < IP_SIZE; i++) {
        printf("%d.", subnet.broadcast[i]);
    }
    printf("\n");
}

int main() {
    unsigned int user_ip[IP_SIZE] = {192, 168, 1, 1};
    unsigned int user_mask[MASK_SIZE] = {255, 255, 255, 0};
    Subnet subnet;

    subnet_calculator(&subnet, user_ip, user_mask);
    print_subnet(subnet);

    return 0;
}