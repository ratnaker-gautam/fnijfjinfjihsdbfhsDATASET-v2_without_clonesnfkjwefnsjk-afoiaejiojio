//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 10
#define MAX_SUBNET_SIZE 32

typedef struct {
    char name[MAX_SUBNET_SIZE];
    char ip[MAX_SUBNET_SIZE];
    char mask[MAX_SUBNET_SIZE];
} subnet_t;

int num_subnets = 0;
subnet_t subnets[MAX_SUBNETS];

int add_subnet() {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Too many subnets.\n");
        return -1;
    }

    subnet_t *new_subnet = &subnets[num_subnets];
    strcpy(new_subnet->name, "Subnet ");
    sprintf(new_subnet->ip, "192.168.%d.0", num_subnets + 1);
    sprintf(new_subnet->mask, "255.255.255.0");

    num_subnets++;
    return 0;
}

int main() {
    add_subnet();
    add_subnet();
    add_subnet();

    printf("Subnet 1:\n");
    printf("Name: %s\n", subnets[0].name);
    printf("IP: %s\n", subnets[0].ip);
    printf("Mask: %s\n", subnets[0].mask);

    printf("\nSubnet 2:\n");
    printf("Name: %s\n", subnets[1].name);
    printf("IP: %s\n", subnets[1].ip);
    printf("Mask: %s\n", subnets[1].mask);

    printf("\nSubnet 3:\n");
    printf("Name: %s\n", subnets[2].name);
    printf("IP: %s\n", subnets[2].ip);
    printf("Mask: %s\n", subnets[2].mask);

    return 0;
}