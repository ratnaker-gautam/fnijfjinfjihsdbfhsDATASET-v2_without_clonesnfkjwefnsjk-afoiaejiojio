//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 10
#define MAX_SUBNET_SIZE 32

struct subnet {
    char name[MAX_SUBNET_SIZE];
    int size;
    int num_hosts;
    int num_subnets;
};

void calculate_subnet(struct subnet *subnet, int num_hosts) {
    int i;
    int host_bits = 0;
    int subnet_bits = 0;
    int num_subnets = 1;

    for (i = 0; i < subnet->size; i++) {
        if (subnet->name[i] == '.') {
            host_bits++;
        }
    }

    while (num_hosts > num_subnets) {
        num_subnets *= 2;
        subnet_bits++;
    }

    subnet->num_hosts = num_hosts;
    subnet->num_subnets = num_subnets;
    subnet->size = host_bits + subnet_bits;
}

int main() {
    int i;
    int num_subnets = 0;
    struct subnet subnets[MAX_SUBNETS];

    for (i = 0; i < MAX_SUBNETS; i++) {
        printf("Enter subnet %d (or press enter to finish): ", i+1);
        fgets(subnets[i].name, MAX_SUBNET_SIZE, stdin);

        if (subnets[i].name[0] == '\0') {
            break;
        }

        num_subnets++;
    }

    for (i = 0; i < num_subnets; i++) {
        subnets[i].size = strlen(subnets[i].name);
        calculate_subnet(&subnets[i], 0);

        printf("Subnet %d: %s\n", i+1, subnets[i].name);
        printf("  Size: %d\n", subnets[i].size);
        printf("  Hosts: %d\n", subnets[i].num_hosts);
        printf("  Subnets: %d\n\n", subnets[i].num_subnets);
    }

    return 0;
}