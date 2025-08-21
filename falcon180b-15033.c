//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: Ada Lovelace
// Ada Lovelace style Subnet Calculator

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 10
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_MASK_SIZE 4

typedef struct {
    char subnet[MAX_SUBNET_SIZE];
    char mask[MAX_SUBNET_MASK_SIZE];
    int num_hosts;
} Subnet;

int main() {
    int num_subnets, i;
    char ip_address[MAX_SUBNET_SIZE];
    Subnet subnets[MAX_SUBNETS];

    // Get the IP address from the user
    printf("Enter the IP address: ");
    scanf("%s", ip_address);

    // Get the number of subnets
    printf("Enter the number of subnets: ");
    scanf("%d", &num_subnets);

    // Calculate the subnet size
    int subnet_size = strlen(ip_address) - 1;

    // Calculate the subnet mask
    int subnet_mask = 0;
    for (i = 0; i < subnet_size; i++) {
        subnet_mask |= 1 << (8 - (i % 8));
    }

    // Calculate the number of hosts per subnet
    int num_hosts = (int)pow(2.0, (double)subnet_size - (double)num_subnets);

    // Calculate the subnet addresses and masks
    for (i = 0; i < num_subnets; i++) {
        strcpy(subnets[i].subnet, ip_address);
        sprintf(subnets[i].mask, "%d.%d.%d.%d", (int)((subnet_mask >> (i * 8)) & 0xFF), (int)((subnet_mask >> (i * 8 + 1)) & 0xFF), (int)((subnet_mask >> (i * 8 + 2)) & 0xFF), (int)((subnet_mask >> (i * 8 + 3)) & 0xFF));
        subnets[i].num_hosts = num_hosts;
    }

    // Print the subnet addresses and masks
    printf("\nSubnet Addresses and Masks:\n");
    for (i = 0; i < num_subnets; i++) {
        printf("%s\t%s\n", subnets[i].subnet, subnets[i].mask);
    }

    return 0;
}