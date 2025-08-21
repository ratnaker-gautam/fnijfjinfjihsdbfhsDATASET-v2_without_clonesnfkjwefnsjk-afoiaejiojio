//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 10
#define MAX_IP_LENGTH 16
#define MAX_MASK_LENGTH 16
#define MAX_SUBNET_LENGTH 16

typedef struct {
    char ip[MAX_IP_LENGTH];
    char mask[MAX_MASK_LENGTH];
    char subnet[MAX_SUBNET_LENGTH];
} subnet_t;

int num_subnets = 0;
subnet_t subnets[MAX_SUBNETS];

void add_subnet(char *ip, char *mask, char *subnet) {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return;
    }

    strncpy(subnets[num_subnets].ip, ip, MAX_IP_LENGTH);
    strncpy(subnets[num_subnets].mask, mask, MAX_MASK_LENGTH);
    strncpy(subnets[num_subnets].subnet, subnet, MAX_SUBNET_LENGTH);

    num_subnets++;
}

void print_subnets() {
    printf("Subnets:\n");

    for (int i = 0; i < num_subnets; i++) {
        printf("IP: %s\n", subnets[i].ip);
        printf("Mask: %s\n", subnets[i].mask);
        printf("Subnet: %s\n", subnets[i].subnet);
        printf("\n");
    }
}

int main() {
    char ip[MAX_IP_LENGTH] = "192.168.0.0";
    char mask[MAX_MASK_LENGTH] = "255.255.255.0";
    char subnet[MAX_SUBNET_LENGTH] = "192.168.0.0";

    add_subnet(ip, mask, subnet);

    print_subnets();

    return 0;
}