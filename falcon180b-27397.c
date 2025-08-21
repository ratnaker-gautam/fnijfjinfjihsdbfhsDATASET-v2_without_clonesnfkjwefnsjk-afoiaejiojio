//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 100
#define MAX_SUBNET_SIZE 30
#define MAX_SUBNET_NAME 50

typedef struct {
    char name[MAX_SUBNET_NAME];
    int size;
    char ip[MAX_SUBNET_SIZE];
    char mask[MAX_SUBNET_SIZE];
} subnet_t;

void add_subnet(subnet_t *subnets, int count, char *name, int size, char *ip, char *mask) {
    if (count >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return;
    }

    strncpy(subnets[count].name, name, MAX_SUBNET_NAME);
    subnets[count].size = size;
    strncpy(subnets[count].ip, ip, MAX_SUBNET_SIZE);
    strncpy(subnets[count].mask, mask, MAX_SUBNET_SIZE);

    count++;
}

void print_subnets(subnet_t *subnets, int count) {
    printf("Subnets:\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s\n", subnets[i].name);
        printf("Size: %d\n", subnets[i].size);
        printf("IP: %s\n", subnets[i].ip);
        printf("Mask: %s\n\n", subnets[i].mask);
    }
}

int main() {
    subnet_t subnets[MAX_SUBNETS];
    int count = 0;

    add_subnet(subnets, count, "Subnet 1", 24, "192.168.1.0", "255.255.255.0");
    add_subnet(subnets, count, "Subnet 2", 26, "10.0.0.0", "255.255.255.192");

    print_subnets(subnets, count);

    return 0;
}