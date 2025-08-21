//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBNETS 100
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_MASK 32

typedef struct {
    char name[MAX_SUBNET_SIZE];
    char mask[MAX_SUBNET_MASK];
} subnet_t;

int num_subnets = 0;
subnet_t subnets[MAX_SUBNETS];

void add_subnet(char *name, char *mask) {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return;
    }

    subnet_t *subnet = &subnets[num_subnets];
    strcpy(subnet->name, name);
    strcpy(subnet->mask, mask);

    num_subnets++;
}

void print_subnets() {
    if (num_subnets == 0) {
        printf("No subnets added.\n");
        return;
    }

    for (int i = 0; i < num_subnets; i++) {
        subnet_t *subnet = &subnets[i];
        printf("%s (%s)\n", subnet->name, subnet->mask);
    }
}

int main() {
    char input[MAX_SUBNET_SIZE + MAX_SUBNET_MASK + 2];
    char *name_ptr, *mask_ptr;

    printf("Enter subnet name and mask (in CIDR notation):\n");
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        name_ptr = strtok(input, " ");
        mask_ptr = strtok(NULL, " ");

        if (name_ptr == NULL || mask_ptr == NULL) {
            printf("Error: Invalid input.\n");
            continue;
        }

        add_subnet(name_ptr, mask_ptr);
    }

    print_subnets();

    return 0;
}