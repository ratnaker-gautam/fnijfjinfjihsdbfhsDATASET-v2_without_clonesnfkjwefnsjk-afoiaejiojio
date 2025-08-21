//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 32
#define MAX_SUBNET_SIZE 32

typedef struct {
    char name[MAX_SUBNETS][MAX_SUBNET_SIZE];
    char ip[MAX_SUBNETS][16];
    char mask[MAX_SUBNETS][16];
    int num_subnets;
} SubnetCalculator;

void init_subnet_calculator(SubnetCalculator *sc) {
    sc->num_subnets = 0;
}

int add_subnet(SubnetCalculator *sc, char *name, char *ip, char *mask) {
    if (sc->num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return -1;
    }

    strcpy(sc->name[sc->num_subnets], name);
    strcpy(sc->ip[sc->num_subnets], ip);
    strcpy(sc->mask[sc->num_subnets], mask);

    sc->num_subnets++;

    return 0;
}

int main() {
    SubnetCalculator sc;
    init_subnet_calculator(&sc);

    add_subnet(&sc, "Subnet 1", "192.168.0.0", "255.255.255.0");
    add_subnet(&sc, "Subnet 2", "192.168.1.0", "255.255.255.0");
    add_subnet(&sc, "Subnet 3", "192.168.2.0", "255.255.255.0");

    printf("Subnet Calculator Results:\n");
    printf("-------------------------\n");

    for (int i = 0; i < sc.num_subnets; i++) {
        printf("Subnet %d:\n", i+1);
        printf("Name: %s\n", sc.name[i]);
        printf("IP Address: %s\n", sc.ip[i]);
        printf("Subnet Mask: %s\n", sc.mask[i]);
        printf("\n");
    }

    return 0;
}