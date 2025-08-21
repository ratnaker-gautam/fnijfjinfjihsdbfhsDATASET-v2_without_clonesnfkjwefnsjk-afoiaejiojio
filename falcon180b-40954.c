//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBNETS 10
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_MASK 32
#define MAX_SUBNET_VALUE 4294967295 // 2^32 - 1

typedef struct {
    char name[MAX_SUBNET_SIZE];
    int size;
    int mask;
    int value;
} Subnet;

int main() {
    int num_subnets;
    Subnet subnets[MAX_SUBNETS];
    int i, j;

    // Get number of subnets from user
    printf("Enter the number of subnets: ");
    scanf("%d", &num_subnets);

    // Get subnet information from user
    for (i = 0; i < num_subnets; i++) {
        printf("\nEnter subnet %d information:\n", i+1);
        printf("Subnet name: ");
        scanf("%s", subnets[i].name);
        printf("Subnet size: ");
        scanf("%d", &subnets[i].size);
        printf("Subnet mask: ");
        scanf("%d", &subnets[i].mask);
        printf("Subnet value: ");
        scanf("%d", &subnets[i].value);
    }

    // Calculate subnet information
    for (i = 0; i < num_subnets; i++) {
        int host_bits = 32 - subnets[i].size - subnets[i].mask;
        int host_count = (int)pow(2, host_bits);
        int subnet_count = (int)pow(2, subnets[i].size + subnets[i].mask);
        int subnet_value = subnets[i].value & (MAX_SUBNET_VALUE >> host_bits);
        int subnet_increment = (subnet_value + host_count - 1) / host_count;

        printf("\nSubnet %s information:\n", subnets[i].name);
        printf("Subnet mask: %d.%d.%d.%d\n", 
            (subnets[i].mask >> 24) & 0xFF, 
            (subnets[i].mask >> 16) & 0xFF, 
            (subnets[i].mask >> 8) & 0xFF, 
            subnets[i].mask & 0xFF);
        printf("Subnet size: %d\n", subnets[i].size);
        printf("Subnet value: %d\n", subnets[i].value);
        printf("Host bits: %d\n", host_bits);
        printf("Host count: %d\n", host_count);
        printf("Subnet count: %d\n", subnet_count);
        printf("Subnet value: %d\n", subnet_value);
        printf("Subnet increment: %d\n\n", subnet_increment);
    }

    return 0;
}