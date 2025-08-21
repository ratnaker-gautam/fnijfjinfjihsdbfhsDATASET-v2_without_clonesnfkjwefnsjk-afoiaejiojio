//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBNETS 10
#define MAX_SUBNET_MASK_LENGTH 32
#define MAX_SUBNET_MASK_VALUE 4294967295

struct subnet {
    char name[20];
    int mask_length;
    unsigned long int mask_value;
};

void print_subnet(struct subnet *subnet) {
    printf("Subnet name: %s\n", subnet->name);
    printf("Subnet mask length: %d\n", subnet->mask_length);
    printf("Subnet mask value: %lu\n", subnet->mask_value);
}

int validate_subnet_name(char *name) {
    int i;
    for (i = 0; i < strlen(name); i++) {
        if (!isalpha(name[i])) {
            return 0;
        }
    }
    return 1;
}

int validate_subnet_mask_length(int length) {
    return length >= 1 && length <= MAX_SUBNET_MASK_LENGTH;
}

int validate_subnet_mask_value(unsigned long int value) {
    return value >= 0 && value <= MAX_SUBNET_MASK_VALUE;
}

int main() {
    int num_subnets;
    printf("Enter the number of subnets (up to %d): ", MAX_SUBNETS);
    scanf("%d", &num_subnets);

    struct subnet subnets[num_subnets];

    int i;
    for (i = 0; i < num_subnets; i++) {
        printf("Enter the name of subnet %d (up to 20 characters): ", i + 1);
        scanf("%s", subnets[i].name);

        while (!validate_subnet_name(subnets[i].name)) {
            printf("Invalid subnet name. Enter the name of subnet %d (up to 20 characters): ", i + 1);
            scanf("%s", subnets[i].name);
        }

        printf("Enter the subnet mask length (between 1 and %d): ", MAX_SUBNET_MASK_LENGTH);
        scanf("%d", &subnets[i].mask_length);

        while (!validate_subnet_mask_length(subnets[i].mask_length)) {
            printf("Invalid subnet mask length. Enter the subnet mask length (between 1 and %d): ", MAX_SUBNET_MASK_LENGTH);
            scanf("%d", &subnets[i].mask_length);
        }

        printf("Enter the subnet mask value (between 0 and %lu): ", MAX_SUBNET_MASK_VALUE);
        scanf("%lu", &subnets[i].mask_value);

        while (!validate_subnet_mask_value(subnets[i].mask_value)) {
            printf("Invalid subnet mask value. Enter the subnet mask value (between 0 and %lu): ", MAX_SUBNET_MASK_VALUE);
            scanf("%lu", &subnets[i].mask_value);
        }

        printf("Subnet %d added successfully!\n", i + 1);
    }

    printf("Subnets:\n");
    int j;
    for (j = 0; j < num_subnets; j++) {
        print_subnet(&subnets[j]);
    }

    return 0;
}