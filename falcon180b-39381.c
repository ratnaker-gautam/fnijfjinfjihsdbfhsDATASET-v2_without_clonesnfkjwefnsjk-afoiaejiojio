//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SUBNETS 10
#define MAX_BITS 8
#define MAX_HOSTS 254
#define MAX_SUBNET_ID_LEN 64
#define MAX_SUBNET_NAME_LEN 64

typedef struct {
    char id[MAX_SUBNET_ID_LEN];
    char name[MAX_SUBNET_NAME_LEN];
    int num_hosts;
    int subnet_mask;
} Subnet;

int main() {
    int num_subnets, bits, hosts;
    Subnet subnets[MAX_SUBNETS];
    char input[1024];
    int i, j;

    // Get user input for number of subnets, number of bits, and number of hosts
    printf("Enter the number of subnets: ");
    scanf("%d", &num_subnets);
    printf("Enter the number of bits: ");
    scanf("%d", &bits);
    printf("Enter the number of hosts per subnet: ");
    scanf("%d", &hosts);

    // Calculate the number of subnets
    int num_hosts_total = pow(2, bits) - 2; // -2 for network ID and broadcast ID
    int subnets_per_octet = num_hosts_total / hosts;
    num_subnets = (num_hosts_total % hosts)? (subnets_per_octet + 1) : subnets_per_octet;

    // Calculate the subnet mask
    int subnet_mask = (int)pow(2, bits) - 1;

    // Initialize subnet structures
    for (i = 0; i < num_subnets; i++) {
        sprintf(subnets[i].id, "Subnet %d", i + 1);
        sprintf(subnets[i].name, "Subnet %d", i + 1);
        subnets[i].num_hosts = hosts;
        subnets[i].subnet_mask = subnet_mask;
    }

    // Print subnet information
    printf("\nSubnet Information:\n");
    printf("---------------------\n");
    for (i = 0; i < num_subnets; i++) {
        printf("Subnet ID: %s\n", subnets[i].id);
        printf("Subnet Name: %s\n", subnets[i].name);
        printf("Number of Hosts: %d\n", subnets[i].num_hosts);
        printf("Subnet Mask: ");
        for (j = 0; j < MAX_BITS; j++) {
            if (subnet_mask & (1 << j)) {
                printf("1");
            } else {
                printf("0");
            }
        }
        printf("\n");
    }

    return 0;
}