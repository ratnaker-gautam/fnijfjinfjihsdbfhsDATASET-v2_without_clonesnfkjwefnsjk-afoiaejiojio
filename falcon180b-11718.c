//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 10
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_MASK_SIZE 4

typedef struct {
    char name[MAX_SUBNET_SIZE];
    char ip[MAX_SUBNET_SIZE];
    char mask[MAX_SUBNET_MASK_SIZE];
    int num_hosts;
} subnet_t;

subnet_t subnets[MAX_SUBNETS];
int num_subnets = 0;

void add_subnet(char* name, char* ip, char* mask, int num_hosts) {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return;
    }

    strncpy(subnets[num_subnets].name, name, MAX_SUBNET_SIZE);
    strncpy(subnets[num_subnets].ip, ip, MAX_SUBNET_SIZE);
    strncpy(subnets[num_subnets].mask, mask, MAX_SUBNET_MASK_SIZE);
    subnets[num_subnets].num_hosts = num_hosts;

    num_subnets++;
}

void print_subnets() {
    printf("Subnets:\n");
    for (int i = 0; i < num_subnets; i++) {
        printf("Name: %s\n", subnets[i].name);
        printf("IP: %s\n", subnets[i].ip);
        printf("Mask: %s\n", subnets[i].mask);
        printf("Number of hosts: %d\n\n", subnets[i].num_hosts);
    }
}

int main() {
    add_subnet("Subnet 1", "192.168.1.0", "255.255.255.0", 254);
    add_subnet("Subnet 2", "192.168.2.0", "255.255.255.0", 254);

    print_subnets();

    return 0;
}