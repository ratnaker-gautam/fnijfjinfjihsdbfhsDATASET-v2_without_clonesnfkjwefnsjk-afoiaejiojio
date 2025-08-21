//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 10
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_NUMBERS 10

typedef struct {
    char name[MAX_SUBNET_SIZE];
    int subnet_size;
    int subnet_numbers[MAX_SUBNET_NUMBERS];
} subnet_t;

int main() {
    int num_subnets;
    printf("Enter the number of subnets: ");
    scanf("%d", &num_subnets);

    if (num_subnets > MAX_SUBNETS) {
        printf("Error: Maximum number of subnets is %d\n", MAX_SUBNETS);
        return 1;
    }

    subnet_t subnets[num_subnets];

    for (int i = 0; i < num_subnets; i++) {
        printf("Enter the name of subnet %d: ", i+1);
        scanf("%s", subnets[i].name);

        printf("Enter the subnet size (1-32): ");
        scanf("%d", &subnets[i].subnet_size);

        if (subnets[i].subnet_size < 1 || subnets[i].subnet_size > MAX_SUBNET_SIZE) {
            printf("Error: Subnet size must be between 1 and %d\n", MAX_SUBNET_SIZE);
            return 1;
        }

        int num_subnet_numbers;
        printf("Enter the number of subnet numbers: ");
        scanf("%d", &num_subnet_numbers);

        if (num_subnet_numbers > MAX_SUBNET_NUMBERS) {
            printf("Error: Maximum number of subnet numbers is %d\n", MAX_SUBNET_NUMBERS);
            return 1;
        }

        for (int j = 0; j < num_subnet_numbers; j++) {
            printf("Enter subnet number %d: ", j+1);
            scanf("%d", &subnets[i].subnet_numbers[j]);
        }
    }

    printf("\nSubnet information:\n");
    for (int i = 0; i < num_subnets; i++) {
        printf("Subnet %s:\n", subnets[i].name);
        printf("  Subnet size: %d\n", subnets[i].subnet_size);
        printf("  Subnet numbers:\n");
        for (int j = 0; j < subnets[i].subnet_numbers[j]; j++) {
            printf("    %d\n", subnets[i].subnet_numbers[j]);
        }
        printf("\n");
    }

    return 0;
}