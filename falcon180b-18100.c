//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 10

typedef struct {
    char name[20];
    int subnet_id;
    int mask;
    int broadcast_address;
    int first_address;
    int last_address;
} subnet_t;

int main() {
    int num_subnets;
    subnet_t subnets[MAX_SUBNETS];
    char input[100];
    int i, j;

    printf("Enter the number of subnets: ");
    scanf("%d", &num_subnets);

    for (i = 0; i < num_subnets; i++) {
        printf("\nEnter subnet %d details:\n", i+1);
        printf("Subnet name: ");
        scanf("%s", subnets[i].name);
        printf("Subnet ID: ");
        scanf("%d", &subnets[i].subnet_id);
        printf("Subnet mask: ");
        scanf("%d", &subnets[i].mask);
        subnets[i].broadcast_address = subnets[i].subnet_id + (int)pow(2, (int)log(subnets[i].mask)/log(2)) - 1;
        subnets[i].first_address = subnets[i].subnet_id + 1;
        subnets[i].last_address = subnets[i].broadcast_address;
    }

    printf("\nSubnet details:\n");
    for (i = 0; i < num_subnets; i++) {
        printf("\nSubnet %d:\n", i+1);
        printf("Name: %s\n", subnets[i].name);
        printf("Subnet ID: %d\n", subnets[i].subnet_id);
        printf("Subnet mask: %d\n", subnets[i].mask);
        printf("Broadcast address: %d\n", subnets[i].broadcast_address);
        printf("First address: %d\n", subnets[i].first_address);
        printf("Last address: %d\n", subnets[i].last_address);
        printf("\n");
    }

    return 0;
}