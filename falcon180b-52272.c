//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 32
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_MASK_SIZE 4
#define MAX_SUBNET_MASK_VALUE 15

typedef struct {
    char name[MAX_SUBNET_SIZE];
    int size;
    int mask;
    int value;
} Subnet;

void print_subnet(Subnet subnet) {
    printf("Subnet %s, size %d, mask %d, value %d\n", subnet.name, subnet.size, subnet.mask, subnet.value);
}

int main() {
    int num_subnets;
    printf("Enter the number of subnets: ");
    scanf("%d", &num_subnets);

    if (num_subnets > MAX_SUBNETS) {
        printf("Error: Maximum number of subnets is %d\n", MAX_SUBNETS);
        return 1;
    }

    Subnet subnets[num_subnets];

    int i;
    for (i = 0; i < num_subnets; i++) {
        printf("Enter subnet %d name: ", i+1);
        scanf("%s", subnets[i].name);

        printf("Enter subnet %d size: ", i+1);
        scanf("%d", &subnets[i].size);

        printf("Enter subnet %d mask: ", i+1);
        scanf("%d", &subnets[i].mask);

        if (subnets[i].mask > MAX_SUBNET_MASK_VALUE) {
            printf("Error: Maximum subnet mask value is %d\n", MAX_SUBNET_MASK_VALUE);
            return 1;
        }

        subnets[i].value = (1 << subnets[i].mask) - 1;
    }

    printf("Subnets:\n");
    for (i = 0; i < num_subnets; i++) {
        print_subnet(subnets[i]);
    }

    return 0;
}